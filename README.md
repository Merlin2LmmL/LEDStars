# LEDStars

A snowflake-shaped Christmas ornament that is its own circuit board. It hangs on a tree branch, has 25 LEDs and runs on a coin cell. I'm making about ten of them as Christmas presents for my family.

License: CERN-OHL-S-2.0, author: Merlin2LmmL

![The LEDStar hanging on a fir twig, seen from the back with the white and yellow LEDs on](render/gallery/yw_front.jpg)

A Blender render of the ornament hanging from a fir twig. You're looking at the back of the board, where the light comes out.

## What it is

Five arms with five LEDs each (red, yellow, white, blue and green), a PY32F002A microcontroller in the middle and a CR2032 holder. The LEDs are reverse-mount parts: they sit on the front of the board and shine through a small hole in the PCB, so from the back you only see glowing dots. The battery, chip and everything else stay on the side that faces the tree.

- **Microcontroller:** Puya PY32F002AF15P6TU, a Cortex-M0+ with 20 KB flash in a TSSOP-20.
- **LEDs:** 25 XL-3216 reverse-mount LEDs (1206). The chip lights one arm at a time and cycles through them quickly, so 25 LEDs don't need 25 pins. Each colour has its own resistor because the colours need different currents.
- **Power:** a CR2032 in an SMD holder, with a 100 nF capacitor next to the chip.
- **Controls:** a button to change the lighting mode and a three-position slide switch for on, off and clock.
- **Programming:** bare pads (`J1`) for the chip's UART bootloader. There is no header, I just hold jumper wires on the pads while flashing.
- **Size:** about 99 x 95 mm, just under JLCPCB's 100 x 100 mm limit, with a hang hole in the top arm.

## Files

- [`hardware/`](hardware/): the KiCad project ([schematic](hardware/LEDStars.kicad_sch), [PCB](hardware/LEDStars.kicad_pcb)), the custom library, PDFs and the files for JLCPCB
- [`hardware/LEDStar.step`](hardware/LEDStar.step): 3D model of the whole assembled board, exported from KiCad. There is no case or other mechanical part
- [`BOM.csv`](BOM.csv): the parts list, with prices and links in [`hardware/BOM.md`](hardware/BOM.md)
- [`software/`](software/): the firmware
- [`render/`](render/): the Blender scene and the renders
- [`JOURNAL.md`](JOURNAL.md): how the project went

It's still only a design. No board has been ordered yet, and the firmware in [`software/`](software/) has never run on a real board.

## Gallery

Click any picture for the full-size image (2400 x 1600). Every colour set has a front, a left and a right view.

<details open>
<summary><b>White + yellow</b></summary>

<p>
<a href="render/gallery/yw_front.jpg"><img src="render/gallery/thumbs/yw_front.jpg" width="32%" alt="White + yellow, front"></a>
<a href="render/gallery/yw_left.jpg"><img src="render/gallery/thumbs/yw_left.jpg" width="32%" alt="White + yellow, left"></a>
<a href="render/gallery/yw_right.jpg"><img src="render/gallery/thumbs/yw_right.jpg" width="32%" alt="White + yellow, right"></a>
</p>
<p><i>front, left, right</i></p>

</details>

<details>
<summary><b>White + blue</b></summary>

<p>
<a href="render/gallery/bw_front.jpg"><img src="render/gallery/thumbs/bw_front.jpg" width="32%" alt="White + blue, front"></a>
<a href="render/gallery/bw_left.jpg"><img src="render/gallery/thumbs/bw_left.jpg" width="32%" alt="White + blue, left"></a>
<a href="render/gallery/bw_right.jpg"><img src="render/gallery/thumbs/bw_right.jpg" width="32%" alt="White + blue, right"></a>
</p>
<p><i>front, left, right</i></p>

</details>

<details>
<summary><b>Red + green</b></summary>

<p>
<a href="render/gallery/rg_front.jpg"><img src="render/gallery/thumbs/rg_front.jpg" width="32%" alt="Red + green, front"></a>
<a href="render/gallery/rg_left.jpg"><img src="render/gallery/thumbs/rg_left.jpg" width="32%" alt="Red + green, left"></a>
<a href="render/gallery/rg_right.jpg"><img src="render/gallery/thumbs/rg_right.jpg" width="32%" alt="Red + green, right"></a>
</p>
<p><i>front, left, right</i></p>

</details>

### How the renders are made

The board comes straight from the KiCad file (`kicad-cli pcb export glb`). The tree is built from the CC0 *Fir Sapling* scans by [Poly Haven](https://polyhaven.com/a/fir_sapling). The ornament isn't posed by hand: it's a rigid body with gravity, hanging on a simulated string that runs through the hang hole and over a real twig. Each image is rendered in Blender 4.5 (Cycles, 512 samples, OpenImageDenoise) and takes about three minutes on my RX 9070 XT.

The scene is in [`render/LEDStar_hanging_physics.blend`](render/LEDStar_hanging_physics.blend) (78 MB). Open it in Blender 4.5 or newer and press Play to watch the ornament drop and settle.

## Build journal

I wrote down what I tried and what I changed my mind about in [`JOURNAL.md`](JOURNAL.md). The entries are in the order things happened, so if a later one contradicts an earlier one, the later one is right (I changed the chip, for example).

## License

[CERN-OHL-S-2.0](LICENSE). If you build on this design, share your changes under the same license.
