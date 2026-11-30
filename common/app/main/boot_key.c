// SPDX-License-Identifier: MIT
#include <stdbool.h>
#include <stdint.h>
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"

#define KEY_MASK (1U << 3)

static bool update_register(i2c_master_dev_handle_t device, uint8_t reg, uint8_t mask, uint8_t value)
{
    uint8_t original;
    if (i2c_master_transmit_receive(device, &reg, 1, &original, 1, 10) != ESP_OK) return false;
    uint8_t updated = (original & ~mask) | value;
    if (updated == original) return true;
    const uint8_t command[] = {reg, updated};
    return i2c_master_transmit(device, command, sizeof(command), 10) == ESP_OK;
}

// OK is routed through AW9523. Read the physical input, including keys held before reset.
static bool boot_key_held(void)
{
    // Release the shared peripheral reset before accessing the AW9523.
    gpio_set_level(GPIO_NUM_38, 1);
    gpio_set_direction(GPIO_NUM_38, GPIO_MODE_OUTPUT);
    esp_rom_delay_us(1000);
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = GPIO_NUM_34, .scl_io_num = GPIO_NUM_33,
        .clk_source = I2C_CLK_SRC_DEFAULT, .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    if (i2c_new_master_bus(&bus_config, &bus) != ESP_OK) return false;
    const i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7, .device_address = 0x58, .scl_speed_hz = 100000,
    };
    i2c_master_dev_handle_t device;
    bool held = false;
    if (i2c_master_bus_add_device(bus, &config, &device) == ESP_OK) {
        const uint8_t input_register = 0x01;
        bool configured = update_register(device, 0x05, 0x08, 0x08);
        for (unsigned sample = 0; configured && sample <= 5; ++sample) {
            uint8_t bits;
            held = i2c_master_transmit_receive(device, &input_register, 1, &bits, 1, 10) == ESP_OK &&
                   (bits & KEY_MASK) == 0;
            if (!held || sample == 5) break;
            esp_rom_delay_us(10000);
        }
        i2c_master_bus_rm_device(device);
    }
    i2c_del_master_bus(bus);
    return held;
}

#include "eh_agent.h"
#include "esp_log.h"
#include "nvs_flash.h"

void __real_app_main(void);

// Run before the application starts its network, display, or peripheral drivers.
void __wrap_app_main(void)
{
    if (boot_key_held()) {
        esp_err_t err = nvs_flash_init();
        if (err == ESP_OK) err = eh_enter_bootloader();
        if (err != ESP_OK) ESP_LOGE("boot_key", "Recovery failed: %s", esp_err_to_name(err));
    }
    __real_app_main();
}
