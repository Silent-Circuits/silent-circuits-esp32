# Project 05 · ESP32 Police Siren

Build a police-style siren with alternating red and blue LEDs and a passive buzzer. The buzzer repeatedly sweeps between 600 and 1400 Hz, while the LEDs switch every 150 ms.

## Video tutorial

Watch the published lesson on YouTube: [ESP32 Police Siren](https://youtu.be/R9AFJtqLzSs).

## Parts

- ESP32 HW-394 (30-pin, USB-C)
- 1 red LED and 1 blue LED
- 2 resistors (220–330 Ω), one for each LED
- 1 small **3.3 V-compatible, low-current passive piezo buzzer**
- Breadboard, jumper wires, and a USB-C data cable

**Buzzer safety:** Only connect a small passive piezo buzzer directly to a GPIO if its electrical specifications allow 3.3 V GPIO drive and low current. Use a suitable transistor driver and separate power supply for an electromagnetic or higher-current buzzer. Do not attach a 5 V or high-current buzzer directly to the ESP32 GPIO.

## Wiring

**Disconnect USB power before wiring.** View the ESP32 HW-394 component side with the USB-C port at the bottom. On the right-side header, D23 is the very top pin, D22 is immediately below it, followed by TX0, RX0, then D21 (the fifth pin from the top).

| ESP32 board label | Connection |
| --- | --- |
| D23 (GPIO23), right header 1st from top | 220–330 Ω resistor → red LED anode (+, usually longer leg) |
| D22 (GPIO22), right header 2nd from top | 220–330 Ω resistor → blue LED anode (+, usually longer leg) |
| D21 (GPIO21), right header 5th from top | Positive (+) terminal of a compatible passive piezo buzzer |
| GND, right header just above 3V3 near the bottom | Both LED cathodes (−) and buzzer negative (−) |

```text
D23 (GPIO23) ── [220–330 Ω] ── (+) RED LED  (−) ──┐
D22 (GPIO22) ── [220–330 Ω] ── (+) BLUE LED (−) ──┼── GND
D21 (GPIO21) ────────────────── (+) PIEZO    (−) ──┘
```

The LED resistors are required: **one resistor per LED**. Confirm LED polarity and the actual buzzer's markings before powering the circuit.

## How it works

- `ledcAttach(BUZZER, 1000, 8)` configures LEDC PWM for the passive piezo buzzer.
- `ledcWriteTone(BUZZER, freq)` changes the generated tone from 600 to 1400 Hz and back in 10 Hz steps.
- `flashLEDs()` alternates red and blue LEDs using `millis() / 150`, producing a light change approximately every 150 ms.
- The `loop()` repeats the two frequency sweeps continuously.

## Upload

1. Open `05-police-siren.ino` in Arduino IDE.
2. Install **esp32 by Espressif Systems**, version **3.x**, using Boards Manager (this sketch uses the 3.x pin-based LEDC API).
3. Select **ESP32 Dev Module** and the correct USB serial port.
4. Upload the sketch. Check that red and blue LEDs flash alternately while the passive buzzer's pitch rises and falls.

The sketch contains the code supplied for Lesson 05. Physical operation on the author's board has not yet been confirmed as part of this repository update.

LEDC API reference: [Espressif Arduino-ESP32 migration guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/2.x_to_3.0.html).

Part of [Silent Circuits ESP32](../README.md).
