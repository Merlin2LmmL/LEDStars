# Renders of the LEDStar

Blender (Cycles) renders of the snowflake PCB hanging on a fir tree, seen from its back. There are three LED colour sets, each from three camera angles (front, left and right):

| Set | LEDs lit |
|---|---|
| `yw` | warm white + yellow |
| `bw` | white + blue |
| `rg` | red + green |

- `gallery/<set>_<camera>.jpg`: the final images, 2400 x 1600, 512 samples, denoised with OpenImageDenoise
- `gallery/thumbs/`: small previews used in the main README
- `LEDStar_hanging_physics.blend`: the scene with all textures packed. Open it in Blender 4.5 or newer and press Play: the board drops, the string tightens over the twig and the ornament swings until it hangs still (about 10 s). The renders use frame 229.

## Physics

The ornament is not posed by hand.

- **Board:** a 6 g rigid body with real gravity.
- **String:** a loop of 18 small rigid links joined by point constraints. It runs through the hang hole and over a real woody twig of the tree, which is an invisible cylinder fitted to the twig in the tree mesh.
- **Start:** the board begins 8 mm too high and tilted 20 degrees, with slack string.
- **Settling:** Bullet does the rest, and the board settles plumb with the back side facing the camera.

## Credits

The tree is built from 33 copies of the *Fir Sapling* model by Poly Haven (https://polyhaven.com/a/fir_sapling), licensed CC0.
