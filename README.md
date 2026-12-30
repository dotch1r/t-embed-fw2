# dotch1r

An original firmware project for the LILYGO T-Embed CC1101 Plus, built around a lightweight Liquid Glass-inspired interface.

> This is the dedicated dotch1r firmware workspace. The unrelated `t-embed-fw` repository is not part of this project.

## Current stage

**Stage 0 — project foundation**

- ESP-IDF project targeting ESP32-S3
- Centralized T-Embed Plus board pin reference
- Boot log with chip, flash, heap, and firmware information
- Initial menu model for the future interface
- GitHub Actions build pipeline

Display, encoder, radio, NFC, and storage drivers will be brought up in isolated stages after validating the exact board revision and pin overlaps.

## Hardware target

- ESP32-S3
- 320 × 170 ST7789 display
- CC1101 sub-GHz transceiver
- PN532 NFC
- microSD storage
- rotary encoder and buttons
- onboard IR and RGB LEDs

Pin references are collected in [main/board_pins.h](main/board_pins.h). Published pin tables contain potential overlaps on GPIO4 and GPIO40; these pins are deliberately not enabled in this first stage.

## Build with GitHub Actions

Pushes to the foundation branch or main, pull requests targeting main, and manual dispatches run the ESP-IDF build workflow.

Open the repository's **Actions** tab, select **Build dotch1r firmware**, and download the `dotch1r-esp32s3-build` artifact after a successful run.

## Planned feature set

- Liquid Glass-inspired launcher and navigation
- System diagnostics
- Wi-Fi connection and signal diagnostics
- BLE visibility for nearby devices
- Receive-only RF learning and signal visualization
- NFC tag metadata reader for tags you own
- Local SD file browser
- Offline mini-games
- Settings, brightness, and LED controls

The project will not include signal jamming, credential theft, unauthorized access, or tools for bypassing access controls.

## License

Original project files are initially released under the MIT License. Third-party components retain their own licenses and attribution.
