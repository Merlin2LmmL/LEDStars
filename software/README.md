# Firmware

This is a quick firmware for the PY32F002A that I wrote to have something to flash. I haven't tried it on a real board yet, so expect bugs.

The mode button cycles through the patterns: spin, colours, wave, twinkle, all on, white, cold white, warm white and white wave. With the slide switch in the CLOCK position it shows a simple second hand instead.

To build it you need `arm-none-eabi-gcc`, then run `make`. I flash `ledstars.bin` over the UART bootloader: pull BOOT0 high at reset and connect TX/RX to the arm 4 and arm 5 pads of J1 (PA2/PA3). A tool like `puyaisp` should work for that.
