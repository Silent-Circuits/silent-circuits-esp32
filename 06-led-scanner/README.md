# ESP32 LED Scanner – Knight Rider Effect

Create a smooth red scanning-light effect inspired by the KITT-style scanner, using **eight individual 5 mm red LEDs** and PWM on an ESP32 HW-394. The brightest point sweeps back and forth while earlier LEDs fade gradually.

This is an independent Silent Circuits electronics project, not an officially licensed Knight Rider product.

## Video tutorial

[Watch the ESP32 LED Scanner – Knight Rider Effect tutorial on YouTube](https://youtu.be/qsw112ho4U8).

## Project files

| File | Purpose |
| --- | --- |
| [06-led-scanner.ino](06-led-scanner.ino) | Original Arduino IDE sketch (copied unchanged from the supplied Google Drive file) |
| [3d-printing/body_REVIEW.stl](3d-printing/body_REVIEW.stl) | 3D-printed main body |
| [3d-printing/bottom_REVIEW.stl](3d-printing/bottom_REVIEW.stl) | 3D-printed bottom piece |
| [3d-printing/diffuser_0.4mm_PRINT_REVIEW.stl](3d-printing/diffuser_0.4mm_PRINT_REVIEW.stl) | Thin white PLA diffuser: 0.4 mm variant |
| [3d-printing/diffuser_0.6mm_PRINT_REVIEW.stl](3d-printing/diffuser_0.6mm_PRINT_REVIEW.stl) | Thin white PLA diffuser: 0.6 mm variant |
| [3d-printing/diffuser_0.8mm_PRINT_REVIEW.stl](3d-printing/diffuser_0.8mm_PRINT_REVIEW.stl) | Thin white PLA diffuser: 0.8 mm variant |

The STL filenames contain **REVIEW** as supplied. They have been copied without modification; this upload does **not** establish that the parts have been test-printed or verified for fit. Editable CAD source files are not included.

## Components

- ESP32 HW-394 / ESP32-WROOM-32 development board
- 8 red 5 mm LEDs
- 8 individual current-limiting resistors (330 Ω recommended, one for each LED)
- Breadboard or compatible custom 8-LED module and jumper wires
- USB cable for programming
- Optional 3D-printed housing and removable white PLA diffuser

## Wiring

The sketch uses the exact output-pin order below. Identify the **printed pin labels** on your actual HW-394 board; do not follow a guessed pin position from a rendered illustration.

| LED | ESP32 GPIO / board label | Connect through resistor to |
| --- | --- | --- |
| 1 | GPIO32 / D32 | LED 1 anode (+) |
| 2 | GPIO33 / D33 | LED 2 anode (+) |
| 3 | GPIO25 / D25 | LED 3 anode (+) |
| 4 | GPIO26 / D26 | LED 4 anode (+) |
| 5 | GPIO27 / D27 | LED 5 anode (+) |
| 6 | GPIO14 / D14 | LED 6 anode (+) |
| 7 | GPIO12 / D12 | LED 7 anode (+) |
| 8 | GPIO13 / D13 | LED 8 anode (+) |

```text
D32 ── 330 Ω ── (+) LED 1 (−) ──┐
D33 ── 330 Ω ── (+) LED 2 (−) ──┤
D25 ── 330 Ω ── (+) LED 3 (−) ──┤
D26 ── 330 Ω ── (+) LED 4 (−) ──┤
D27 ── 330 Ω ── (+) LED 5 (−) ──┼── GND
D14 ── 330 Ω ── (+) LED 6 (−) ──┤
D12 ── 330 Ω ── (+) LED 7 (−) ──┤
D13 ── 330 Ω ── (+) LED 8 (−) ──┘
```

The longer LED leg is usually the anode (+), and the shorter leg is usually the cathode (−). **Disconnect USB power before wiring.** For the removable LED module, keep all eight cathodes connected to GND and provide separate anode connections through the eight resistors.

**Important: GPIO12 is a boot strapping pin on classic ESP32.** External circuitry that pulls it high during reset can interfere with booting or flash access. If the board fails to boot, remove the circuit from GPIO12 and investigate before modifying the sketch or wiring. GPIO34 and GPIO35 are input-only and cannot replace output pins.

## Upload and effect

1. Install Arduino IDE and **esp32 by Espressif Systems** version **3.x** in Boards Manager.
2. Open [06-knight-rider.ino](06-knight-rider.ino); the file is in a matching `06-knight-rider` folder.
3. Select **ESP32 Dev Module**, choose the serial port, and upload.
4. The eight LEDs should show a smooth scanning light with a fading trail, reversing at both ends.

The sketch configures 8-bit PWM at 5 kHz using `ledcAttach()` and `ledcWrite()`. `SPEED = 100` controls the movement time between LED positions (ms) and `FRAME_DELAY = 15` controls animation updates (ms). This upload preserves the author's latest sketch exactly; no compile or real-device test has been performed as part of this publishing step.

## 3D printing

Print the main body and bottom from the supplied STL files, and choose **one** of the 0.4 mm, 0.6 mm, or 0.8 mm diffuser versions. The diffuser was intended for white PLA to soften light from the LEDs; actual optical effect depends on the filament and printer. Inspect slicer previews, material settings, and fit before final assembly.

Part of the [Silent Circuits ESP32 tutorials](../README.md).
