#include "eh_agent.h"

void video_stream_server_main(void);

void app_main(void)
{
    ESP_ERROR_CHECK(eh_agent_start());
    ESP_ERROR_CHECK(eh_manage_wifi());
    video_stream_server_main();
}
