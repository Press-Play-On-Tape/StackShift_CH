#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library Stack Shift used, rebuilt on CHGame's.
//
//  The Pokitto drew on 220 x 176; CHGame's screen is 128 x 128. The board
//  keeps its 6 x 15 cells on an 8-pixel grid (11 on the Pokitto), which just
//  fits the screen's height, and the panels either side are laid out again
//  around it: the places are in src/utils/Consts.h. Everything here draws
//  in the screen's own pixels. The Pokitto's C64 font is CHGame's 3 x 5.
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFF = came up this poll).
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFF; }

            // As the Pokitto's: held, and (period > 1) on every period-th frame of it.
            bool repeat(uint8_t b, uint8_t period) const {
                if (states[b] == 0xFF || states[b] == 0) return false;
                return period <= 1 || (states[b] % period) == 1;
            }

        private:

            uint8_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

    };

    class Display {

        public:

            static void clear(uint8_t c = 0)                { gfx_clear(c); }

            // A sprite (src/images/Sprites.h) at a place on the screen, its
            // colours changed by a remap (src/images/Images.h) if one is given.
            static void drawBitmap(int16_t x, int16_t y, const uint8_t *image, const uint8_t *remap = nullptr) {
                sprite4(image, x, y, remap);
            }

            // As the Pokitto's: a negative width or height fills left or up from x, y.
            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) {
                if (w < 0) { x += w; w = -w; }
                if (h < 0) { y += h; h = -h; }
                gfx_fillRect(x, y, w, h, c);
            }

            static void drawPixel(int16_t x, int16_t y, uint8_t c) { gfx_pixel(x, y, c); }
            static void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t c) { gfx_line(x0, y0, x1, y1, c); }

            // The outline of a square size + 1 across, as the Pokitto's drawRectangle(x, y, size, size).
            static void drawSquare(int16_t x, int16_t y, int16_t size, uint8_t c) { gfx_rect(x, y, size + 1, size + 1, c); }

            // Text in the 3 x 5 font.
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c) { return text35(x, y, s, c); }
            static int16_t width(const char *s)             { return text35Width(s); }
            static void printCentred(int16_t cx, int16_t y, const char *s, uint8_t c) { text35(cx - (text35Width(s) + 1) / 2, y, s, c); }

            // A number in the 3 x 5 font, with leading zeros to the given count of figures.
            static void printNumber(int16_t x, int16_t y, uint16_t value, uint8_t figures, uint8_t c);

    };

}

// The game's random numbers, as the Pokitto's random() gave them (an
// xorshift here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1
inline int32_t rnd(int32_t n) { return rnd(0, n); }

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
