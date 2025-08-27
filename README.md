# reTerminal E1002 lvgl Arduino Demo

## Structure
```
.
├── E1002_Arduino_example.ino  - main sketch file
├── dashboard_ui.cpp           - an lvgl example
├── dashboard_ui.h             - an lvgl example
├── driver.h                   - for Seeed_GFX library, define the ePaper driver type
├── e1002_display.cpp          - E1002 display driver for lvgl
└── e1002_display.h            - E1002 display driver for lvgl
└── lv_conf.h                  - lvgl configuration file
```

## How to use

### 1. Download Arduino library

- Download lvgl v9.3, and put into the `libraries` directory of Arduino
- Download [Seeed_GFX](https://github.com/Seeed-Studio/Seeed_GFX), and put into the `libraries` directory of Arduino

If you ever installed the lvgl library with the lvgl official instructions, and you've created the `lv_conf.h` file in the root of the `libraries` directory, you need to remove it and keep only this `lv_conf.h` file.

### 2. Compile this project with Arduino IDE

Open this project with Arduino IDE, add ESP32 toolchain and Seeed board defines by following [this guide](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/#software-preparation). Choose the `XIAO_ESP32S3` board. Change the following board configuration since the E1002 doesn't print logs on ESP32's USB serial.

<img src="img/img1.png" width="400"/>

Now you can compile the project and flash it.

## lvgl usage notes

### The refresh

The ePaper used by E1002 is a 6-color display, its refresh is very slow. So it's not suitable to run highly interactive and dynamic UIs. Under the neath the driver for this display to lvgl hacks the `flush` into an event driven one. That is, although the `flush_callback` is called quickly by lvgl, but the actual frame buffer isn't written into the driver of the display that quickly. The frame buffer is filled by Seeed_GFX's `ePaper.drawPixel()` method, but will be written into the display with `ePaper.update()` method.

There're two types of events that can trigger the refresh,
1. The last partial render of the initial UI is finished, this is implemented in the `flush_callback` already.
2. The UI change, e.g. switch to another page after a physical button is pressed on the device. In this case, the code should schedule an actual refresh with `e1002_display_schedule_refresh`.

### The colors

It's better to use the 6 native colors of this display. They're white, black, yellow, blue, green and red. When you always assign one of these 6 colors to your UI components, you will always receive expected effects of your UI.

There're kinds of dithering algorithms for epaper, but not the case for lvgl, because many lvgl widgets are very small and thin. This probably is feasible but needs huge refactor works on lvgl.

<img src="img/img2.png" width="800"/>