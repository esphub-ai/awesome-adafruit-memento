# awesome-adafruit-memento

EspHub projects and firmware examples for Adafruit MEMENTO (pyCamera S3).

## Supported Boards

- `adafruit/memento`

## Projects

| Slug | Name | Boards |
| --- | --- | --- |
| [rgb-blink](projects/rgb-blink) | MEMENTO RGB Blink | `adafruit/memento` |
| [video-stream-server](projects/video-stream-server) | MEMENTO HTTP MJPEG Stream | `adafruit/memento` |

After the camera joins the saved Wi-Fi network, open `http://<device-ip>/stream` to view the QVGA MJPEG feed. The HTTP stream is unauthenticated and intended for a trusted local network. The project cover shows the stream endpoint running with simulated camera frames.

## Return to EspHub Bootloader

Hold the listed button while powering on the board. Keep it pressed until the application samples it at startup.

| Board | Button |
|---|---|
| `adafruit/memento` | OK |

For an in-app **Return to EspHub Bootloader** action, include `eh_agent.h` and call `eh_enter_bootloader()` after `eh_agent_start()` succeeds. The device restarts on success. If the call returns an error, report it in the application.
