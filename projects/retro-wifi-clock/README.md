# Retro Wi-Fi Clock

A small desktop clock by **Silent Circuits**, combining a white LED display with a rounded, two-colour enclosure inspired by vintage radios. An ESP32-S3 synchronises the time over Wi-Fi; the rear USB-C port handles both power and firmware uploads.

![Retro Wi-Fi Clock — the finished Silent Circuits build](images/retro-wifi-clock.jpg)

## Project video

[Watch the Retro Wi-Fi Clock build on YouTube](https://youtu.be/Iq2M0iQFwUo) — 3D printing, assembly, coding, and the finished clock in action.

## Features

- Four-digit, 24-hour display with leading zeroes and a blinking separator.
- Internet time synchronisation using NTP.
- UK time with automatic GMT/BST changes by default; configurable time zone.
- Beige enclosure, brown grooved front panel, removable rear cover, and printed feet.
- Separate PLA parts: no AMS or multicolour printer required.
- M3 screw assembly and an internal ESP32 holder.

## Project files

| File | Description |
| --- | --- |
| [firmware/clock/clock.ino](firmware/clock/clock.ino) | Retro Wi-Fi Clock V1.1 firmware |
| [3d-printing/body.stl](3d-printing/body.stl) | Main enclosure |
| [3d-printing/front.stl](3d-printing/front.stl) | Grooved display panel |
| [3d-printing/rear.stl](3d-printing/rear.stl) | Removable rear cover with USB-C opening |
| [3d-printing/esp_holder.stl](3d-printing/esp_holder.stl) | Internal ESP32 board holder |
| [3d-printing/foot.stl](3d-printing/foot.stl) | One foot; print four |
| [3d-printing/README.md](3d-printing/README.md) | Print notes and model dimensions |
| [SHA256SUMS.txt](SHA256SUMS.txt) | Checksums of the firmware and STL files |

The five STL files are supplied unchanged from the project's publication folder. The firmware's board identification has been corrected to ESP32-S3 SuperMini; its GPIO assignments and behaviour are unchanged. This release includes printable meshes; editable CAD/OpenSCAD sources are not included.

## Hardware

| Part | Quantity / notes |
| --- | --- |
| ESP32-S3 SuperMini | 1; check your board's dimensions and USB-C placement |
| TM1637 four-digit display | 1, white LEDs; dimensions below |
| Printed enclosure parts | Body, front, rear, ESP holder, and four feet |
| M3 screws | For the panels, display, holder, and feet; choose lengths to suit each joint |
| Short insulated wires | Four connections between the controller and display |
| USB-C cable and USB supply | Use a data-capable cable for programming |
| PLA | Beige for the body; brown for the front; other parts as preferred |

The enclosure was designed around a TM1637 PCB approximately **45 × 22 mm**, with **40 × 17 mm** mounting-hole spacing and **3 mm** holes. The indicator body measures **30 × 14 mm**, located **10 mm** from the PCB's left edge and **4 mm** from its top edge when viewed from the display side; module depth is **12 mm**.

The ESP holder is intended for a **23.5 × 18.5 mm** PCB. The measured USB-C projection is approximately **1.5 mm** beyond the 23.5 mm board length. Component heights, solder joints, and the cable plug envelope vary between boards and cables: check these against your actual hardware before committing to a full print. Screw lengths are not specified as confirmed measurements.

## Connections

Wire the display with USB power disconnected. The pin names below match the supplied sketch.

| TM1637 | ESP32-S3 SuperMini |
| --- | --- |
| CLK | GPIO4 |
| DIO | GPIO5 |
| VCC | 3V3 |
| GND | GND |

Use a TM1637 module that operates correctly at 3.3 V. This wiring follows the supplied firmware's hardware definition.

## Firmware

Open [clock.ino](firmware/clock/clock.ino) in Arduino IDE. Its parent folder is also named `clock`, so Arduino IDE recognises it as a sketch.

Install **esp32 by Espressif Systems** through Boards Manager and **TM1637 by Avishay Orpaz** through Library Manager ([library source](https://github.com/avishorp/TM1637)). `WiFi.h` and the time functions come with the ESP32 board package.

Set these values near the top of the sketch before uploading:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_HERE";
const char* WIFI_PASSWORD = "WIFI_PASSWORD_HERE";
```

The default time-zone string is:

```cpp
const char* TIME_ZONE = "GMT0BST,M3.5.0/1,M10.5.0/2";
```

Change `TIME_ZONE` for your location; the sketch also includes UTC and Latvia examples. `BRIGHTNESS` is adjustable from `0` to `7` and defaults to `4`.

Select **ESP32S3 Dev Module**, choose the board's serial port, and upload through USB-C. Use a 2.4 GHz Wi-Fi network. There is no browser-based Wi-Fi setup: credentials are configured in the sketch. Keep your edited credentials private when sharing code.

On startup the display shows `----` until valid time is available. The clock uses `pool.ntp.org`, `time.google.com`, and `time.cloudflare.com`, and retries a lost Wi-Fi connection every 15 seconds. After power loss it needs internet access to acquire the time again; no battery-backed RTC is included.

## Enclosure assembly

1. Print the parts using the [print notes](3d-printing/README.md). Test the holder and one foot first against your actual board and M3 hardware.
2. Fit the display behind the front panel and secure its PCB. Check the visible digits align with the opening before tightening.
3. Connect the four display wires to the ESP32. Keep solder joints and wire ends clear of the printed holder.
4. Seat the ESP32 in its holder and attach the holder to the rear cover. Align the USB-C connector with the rear opening and check that the actual cable fully seats. The board remains inside the enclosure; only the USB-C port is exposed at the rear.
5. Route the wires without pinching them, leaving space around the board's antenna end. Check operation before closing the enclosure.
6. Secure the front and rear panels. Attach four feet with the screws entering from below; the heads sit inside the recessed pockets. Tighten gently into the printed parts.

## Validation

The sketch compiles successfully for `esp32:esp32:esp32s3` using **ESP32 core 3.3.12** and **TM1637 1.2.0**. The build uses 888,017 bytes of program storage (67%) and 46,136 bytes of global RAM (14%). This compile check does not replace testing on the physical clock.

All five supplied meshes were checked for closed, consistently oriented edges and degenerate triangles at a 0.0001 mm vertex comparison tolerance. Each is a single connected component and fits inside a 180 × 180 × 180 mm build volume. See the [mesh report](3d-printing/mesh-validation.json) for dimensions and checksums. This is a geometry check, not a physical fit test of every board variant.

## License

Published in the Silent Circuits ESP32 repository under its [MIT License](../../LICENSE).
