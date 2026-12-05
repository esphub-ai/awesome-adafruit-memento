# awesome-adafruit-memento

EspHub projects and firmware examples for Adafruit MEMENTO (pyCamera S3).

## On EspHub

[EspHub](https://esphub.ai) gives coding agents such as Claude Code, Codex, and Cursor MCP tools to build, wirelessly OTA-flash, roll back, and remotely access ESP32 boards. The projects in this repository are published to the EspHub catalog and can be installed over the air.

- **Board pages:** [Adafruit MEMENTO Camera Board](https://esphub.ai/boards/adafruit/memento)
- **Project pages:** [MEMENTO HTTP MJPEG Stream](https://esphub.ai/projects/memento-http-mjpeg-stream)
- **Compare:** [ESP32-S3 boards with display](https://esphub.ai/boards/best/esp32-s3-display) · [ESP32 boards for voice & AI assistants](https://esphub.ai/boards/best/esp32-voice-ai) · [ESP32 camera boards](https://esphub.ai/boards/best/esp32-camera)
- **Browse:** [All Adafruit boards](https://esphub.ai/boards/adafruit) · [All ESP32 boards](https://esphub.ai/boards) · [All projects](https://esphub.ai/projects)

## Supported Boards

- `adafruit/memento`

## Projects

| Slug | Name | Boards |
| --- | --- | --- |
| [video-stream-server](projects/video-stream-server) | MEMENTO HTTP MJPEG Stream | `adafruit/memento` |

After the camera joins the saved Wi-Fi network, open `http://<device-ip>/stream` to view the QVGA MJPEG feed. The HTTP stream is unauthenticated and intended for a trusted local network. The project cover shows the stream endpoint running with simulated camera frames.

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `adafruit/memento` | OK |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
