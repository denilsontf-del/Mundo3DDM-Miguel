# Mundo3DDM Miguel — board prototype

Experimental ESP32-S3 N16R8 target. Based on existing Xiaozhi SPI LCD and simplex I2S board patterns (MIT license). **Initial board build succeeded (run 2); new visual revision not yet validated or hardware-tested. Do not flash or wire without verifying the exact development board and modules.**

- GC9A01 240 × 240: SPI driver and experimental Miguel vector face, with native UI fallback for onboarding, alerts and previews. The final personal portrait is intentionally not in the public repository.
- MPU6050: I2C address probe only (0x68/0x69); no identity check, sampling, calibration or gestures yet.
- I2S: separate 16 kHz microphone and 24 kHz speaker interface using existing codec driver. Proposed INMP441/MAX98357A modules pending purchase; no tested audio, echo cancellation or voice integration.
- Backlight: no GPIO control in this revision. Verify module BL requirements before powering.
- GPIO map in config.h is provisional. Avoid reserved flash/PSRAM, USB and strapping pins; BOOT uses the board's existing GPIO0 button if present. Verify supply, common ground, logic levels, pin availability and speaker wiring before connection.
- Build setup: ESP-IDF per repository README. Run idf.py set-target esp32s3, then idf.py menuconfig; select Mundo3DDM Miguel (ESP32-S3) and Portuguese (Brazil), verify 16 MB flash, octal PSRAM and 16 MB partition table, then idf.py build. Initial board build validated in GitHub Actions run 2. This visual revision requires a fresh build.
- Do not distribute stock OTA firmware to this custom board. Confirm backend and OTA compatibility before connecting a prototype.
- Visual prototype: stable expression, 3–6 second blink intervals, mapped conversation emotions, listening/speaking indicators and approximate mouth animation based on conversation state. Future: final portrait, clocks, gestures, local configuration, audio-driven lip sync, privacy controls and offline behavior.
