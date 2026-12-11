// LEDStars firmware: PY32F002A, 5x5 multiplexed LED matrix.
// Bare-metal, no vendor library. Untested.
//
// Matrix: each LED has its anode on a colour column (via its resistor) and its
// cathode on an arm line. One arm at a time is pulled low, the other arms float.
//   columns: W=PB3 Y=PA14 R=PA13 G=PA5 B=PA6
//   arms:    1=PA4 2=PA7 3=PB0 4=PA2 5=PA3
//   MODE button: PA0 (to GND), CLOCK position of the slide switch: PA1 (high)
#include <stdint.h>

#define REG(a) (*(volatile uint32_t *)(a))

#define RCC_IOPENR REG(0x40021034)
#define GPIOA 0x50000000u
#define GPIOB 0x50000400u
#define MODER(p) REG((p) + 0x00)
#define PUPDR(p) REG((p) + 0x0C)
#define IDR(p)   REG((p) + 0x10)
#define ODR(p)   REG((p) + 0x14)
#define BSRR(p)  REG((p) + 0x18)

#define SYST_CSR REG(0xE000E010)
#define SYST_RVR REG(0xE000E014)
#define SYST_CVR REG(0xE000E018)

#define F_CPU 8000000u   // HSI after reset

enum { COL_W, COL_Y, COL_R, COL_G, COL_B, NCOL };
enum { NARM = 5 };

struct pin { uint32_t port; uint8_t n; };

static const struct pin cols[NCOL] = {
    [COL_W] = { GPIOB, 3 }, [COL_Y] = { GPIOA, 14 }, [COL_R] = { GPIOA, 13 },
    [COL_G] = { GPIOA, 5 }, [COL_B] = { GPIOA, 6 },
};
static const struct pin arms[NARM] = {
    { GPIOA, 4 }, { GPIOA, 7 }, { GPIOB, 0 }, { GPIOA, 2 }, { GPIOA, 3 },
};

#define LEVELS 8   // brightness steps, 8 = fully on

// duty[arm][colour] is 0..LEVELS
static volatile uint8_t duty[NARM][NCOL];
static volatile uint32_t ticks;   // ms

static void pin_mode(const struct pin *p, uint32_t mode)
{
    MODER(p->port) = (MODER(p->port) & ~(3u << (p->n * 2))) | (mode << (p->n * 2));
}

static void pin_set(const struct pin *p, int on)
{
    BSRR(p->port) = on ? (1u << p->n) : (1u << (p->n + 16));
}

// Runs at 8 kHz. An arm is on for 8 ticks (1 ms) and the colour columns are
// switched off after duty ticks, so the whole matrix refreshes at 200 Hz.
void SysTick_Handler(void)
{
    static uint8_t cur, sub;

    sub = (sub + 1) % LEVELS;
    if (sub == 0) {
        ticks++;
        for (int c = 0; c < NCOL; c++)
            pin_set(&cols[c], 0);
        pin_mode(&arms[cur], 0);          // old arm back to input
        cur = (cur + 1) % NARM;
        pin_mode(&arms[cur], 1);          // output, ODR is low -> sinks current
    }

    for (int c = 0; c < NCOL; c++)
        pin_set(&cols[c], duty[cur][c] > sub);
}

static void gpio_init(void)
{
    RCC_IOPENR |= (1 << 0) | (1 << 1);    // GPIOA, GPIOB

    for (int c = 0; c < NCOL; c++) {
        pin_set(&cols[c], 0);
        pin_mode(&cols[c], 1);
    }
    for (int a = 0; a < NARM; a++)
        pin_set(&arms[a], 0);             // stays low, only MODER changes

    PUPDR(GPIOA) |= 1u << (0 * 2);        // PA0 pull-up (button)
    PUPDR(GPIOA) |= 2u << (1 * 2);        // PA1 pull-down (clock switch)
}

static uint32_t rng_state = 0x1234abcd;
static uint32_t rnd(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

// colours of one arm fully on (bit per colour, 1 << COL_x) or off
static void put(int arm, uint8_t mask)
{
    for (int c = 0; c < NCOL; c++)
        duty[arm][c] = (mask & (1 << c)) ? LEVELS : 0;
}

static void clear(void)
{
    for (int a = 0; a < NARM; a++)
        put(a, 0);
}

#define ALL_COLS 0x1F

// 0: one arm after the other, all colours
static void mode_spin(uint32_t t)
{
    clear();
    put((t / 150) % NARM, ALL_COLS);
}

// 1: one colour at a time on every arm
static void mode_colours(uint32_t t)
{
    uint8_t m = 1 << ((t / 400) % NCOL);
    for (int a = 0; a < NARM; a++)
        put(a, m);
}

// 2: colour wave around the star
static void mode_wave(uint32_t t)
{
    for (int a = 0; a < NARM; a++)
        put(a, 1 << (((t / 200) + a) % NCOL));
}

// 3: random twinkle
static void mode_twinkle(uint32_t t)
{
    static uint32_t last;
    if (t - last < 120)
        return;
    last = t;
    for (int a = 0; a < NARM; a++)
        put(a, rnd() & rnd() & ALL_COLS);
}

// 4: everything on
static void mode_all(uint32_t t)
{
    (void)t;
    for (int a = 0; a < NARM; a++)
        put(a, ALL_COLS);
}

// CLOCK position: a placeholder "second hand", the arm is the second in
// groups of 5 and the colour is the group. No real time keeping yet, it just
// counts from power-up.
static void mode_clock(uint32_t t)
{
    uint32_t s = t / 1000;
    clear();
    put(s % NARM, 1 << ((s / NARM) % NCOL));
}

// 5: only the white LEDs
static void mode_white(uint32_t t)
{
    (void)t;
    clear();
    for (int a = 0; a < NARM; a++)
        duty[a][COL_W] = LEVELS;
}

// 6: cold white, white with a bit of blue
static void mode_cold(uint32_t t)
{
    (void)t;
    clear();
    for (int a = 0; a < NARM; a++) {
        duty[a][COL_W] = LEVELS;
        duty[a][COL_B] = 3;
    }
}

// 7: warm white, white with yellow and a touch of red
static void mode_warm(uint32_t t)
{
    (void)t;
    clear();
    for (int a = 0; a < NARM; a++) {
        duty[a][COL_W] = 5;
        duty[a][COL_Y] = LEVELS;
        duty[a][COL_R] = 1;
    }
}

// 8: white temperature fades between warm and cold, every arm a bit later
// than the previous one so it runs around the star
static void mode_white_wave(uint32_t t)
{
    for (int a = 0; a < NARM; a++) {
        uint32_t ph = (t / 100 + a * 8) % 64;       // 6.4 s per cycle
        uint32_t x = ph < 32 ? ph : 63 - ph;       // triangle 0..31
        uint32_t cold = x * LEVELS / 31;
        put(a, 0);
        duty[a][COL_W] = 6;
        duty[a][COL_Y] = LEVELS - cold;
        duty[a][COL_B] = cold * 3 / LEVELS;
    }
}

static void (*const modes[])(uint32_t) = {
    mode_spin, mode_colours, mode_wave, mode_twinkle, mode_all,
    mode_white, mode_cold, mode_warm, mode_white_wave,
};
#define NMODES (sizeof modes / sizeof modes[0])

int main(void)
{
    uint8_t mode = 0;
    uint8_t was_down = 0;
    uint32_t down_since = 0;

    gpio_init();
    SYST_RVR = F_CPU / 8000 - 1;
    SYST_CVR = 0;
    SYST_CSR = 7;                         // core clock, interrupt, enable

    for (;;) {
        uint32_t t = ticks;
        int down = !(IDR(GPIOA) & 1);     // button pulls PA0 low

        // debounce: has to be held for 30 ms, then counts once
        if (down && !was_down) {
            down_since = t;
            was_down = 1;
        } else if (down && was_down == 1 && t - down_since > 30) {
            mode = (mode + 1) % NMODES;
            was_down = 2;
        } else if (!down) {
            was_down = 0;
        }

        if (IDR(GPIOA) & 2)
            mode_clock(t);
        else
            modes[mode](t);

        __asm volatile ("wfi");
    }
}

// minimal startup

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata; )
        *dst++ = *src++;
    for (uint32_t *dst = &_sbss; dst < &_ebss; )
        *dst++ = 0;
    main();
    for (;;) ;
}

static void Default_Handler(void) { for (;;) ; }

__attribute__((section(".isr_vector"), used))
static void (*const vectors[])(void) = {
    (void (*)(void))&_estack,
    Reset_Handler,
    Default_Handler,   // NMI
    Default_Handler,   // HardFault
    0, 0, 0, 0, 0, 0, 0,
    Default_Handler,   // SVC
    0, 0,
    Default_Handler,   // PendSV
    SysTick_Handler,
};
