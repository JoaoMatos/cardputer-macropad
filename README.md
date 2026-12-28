# cardputer-macropad

Minimal PlatformIO firmware for the M5Stack Cardputer ADV, used as a USB/BLE macropad. Task 1 is the keyboard + display base; HID sending lands in later tasks.

## Hardware

- M5Stack Cardputer ADV (ESP32-S3FN8, 8 MB flash, no PSRAM)
- 240×135 ST7789V2 LCD
- TCA8418 I2C keyboard

## Controls

- `Tab` cycles layers (`Apps`, `Dev`)
- `Fn+B` toggles USB / BLE mode (stub in this task)
- Mapped keys fire the stub transport and flash their cell

Layer 1 `Apps` sends Raycast Hyper (`Ctrl+Opt+Cmd+Shift`) + `1`..`6`. Layer 2 `Dev` is a small placeholder (`Cmd+Shift+P`, `Cmd+P`, `Cmd+Shift+F`). Edit `src/macros.h` to change bindings.

## Build and flash (macOS)

Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html), then from this directory:

```bash
pio run
pio run -t upload
```

If upload cannot connect, put the Cardputer ADV in download mode: set the power switch **OFF**, hold **G0**, plug in USB-C, then release **G0**. After flashing, turn the power switch **ON** to run from battery.

Serial monitor: `pio device monitor -b 115200`.
