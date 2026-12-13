# Silent Circuits ESP32

Free ESP32 and Arduino IDE projects from the Silent Circuits YouTube channel.

## Projects

| Project | Description | Files |
| --- | --- | --- |
| [Retro Wi-Fi Clock](projects/retro-wifi-clock/) | A retro desktop clock with an ESP32-S3, white TM1637 display, and a two-colour printed enclosure | Firmware, five STL models, wiring, and assembly notes |

## Lessons

| Folder | Project | Status |
| --- | --- | --- |
| [`01-blink-led`](01-blink-led/) | Blink an external LED | Published |
| [`02-traffic-light`](02-traffic-light/) | Build an LED traffic light | Published |
| [`03-push-button`](03-push-button/) | Control an LED with a push button | Published |
| [`04-pwm-led-dimmer`](04-pwm-led-dimmer/) | Fade an LED with PWM | Published |
| [`05-police-siren`](05-police-siren/) | Red and blue LED police siren with passive buzzer | Published |
| [`06-led-scanner`](06-led-scanner/) | 8-LED Scanner – Knight Rider Effect (PWM) with 3D-printable enclosure | Files available |

Each published lesson gets a numbered folder and an English README with a parts list, wiring instructions, and upload steps. The main `.ino` file uses the same name as its sketch folder so it opens directly in Arduino IDE. For example, the first sketch lives at `01-blink-led/01-blink-led.ino`.

## Getting started

1. Install Arduino IDE and add the **esp32 by Espressif Systems** package in Boards Manager.
2. Open the sketch from a published lesson and follow its wiring instructions.
3. Select your ESP32 board and serial port in Arduino IDE, then upload the sketch.

## License

Released under the [MIT License](LICENSE).
