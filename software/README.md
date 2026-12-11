# Firmware

Temporary firmware for the PY32F002A. **Untested**, it has never been on a real board. Register addresses and pin
mapping were written from the schematic and the datasheet and still need to be checked.

- 5x5 multiplexing, one arm per millisecond (200 Hz refresh) with 8 brightness steps per colour, driven from an 8 kHz SysTick on the 8 MHz HSI.
- The MODE button (PA0) steps through the patterns: spin, colours, wave, twinkle, all on, white, cold white, warm white and white wave. There is no real white-balance LED, so cold is white plus a little blue and warm is white plus yellow and a touch of red. White wave fades between the two, offset per arm.
- The CLOCK position of the slide switch (PA1 high) shows a placeholder second hand that counts from power-up.

## Build

```
make
```

Needs `arm-none-eabi-gcc`. The output is `ledstars.bin`.

## Flash

The chip is programmed through its ROM UART bootloader: BOOT0 high at reset, TX/RX on the arm 4/arm 5 pads of `J1`
(PA2 / PA3). Use a Puya-capable tool such as `puyaisp`.
