#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons

    Buttons Core::buttons;
    uint32_t &Core::frameCount = chgame.frameCount;

    void Buttons::pollButtons() {

        const uint8_t now = chgame.buttons();
        static const uint8_t masks[NUM_BTN] = {
            LEFT_BUTTON, UP_BUTTON, RIGHT_BUTTON, DOWN_BUTTON, A_BUTTON, B_BUTTON, START_BUTTON | SELECT_BUTTON
        };

        for (uint8_t i = 0; i < NUM_BTN; i++) {

            if (now & masks[i]) {
                states[i]++;                                // held a frame longer
                if (states[i] == 0xFF) states[i] = 2;       // no wrap-around, and no new press
            }
            else {
                states[i] = (states[i] != 0 && states[i] != 0xFF) ? 0xFF : 0;
            }

        }

    }


    // -------------------------------------------------------------------------
    //  Display

    void Display::printNumber(int16_t x, int16_t y, uint16_t value, uint8_t figures, uint8_t c) {

        char buffer[6];
        if (figures > 5) figures = 5;
        buffer[figures] = 0;

        for (int8_t i = figures - 1; i >= 0; i--) {
            buffer[i] = '0' + (value % 10);
            value /= 10;
        }

        text35(x, y, buffer, c);

    }

}


// -----------------------------------------------------------------------------
//  Random numbers

static uint32_t rndState = 0x9E3779B9;

void rndSeed(uint32_t seed) {

    rndState = seed != 0 ? seed : 0x9E3779B9;

}

int32_t rnd(int32_t lo, int32_t hi) {

    if (lo >= hi) return lo;

    uint32_t x = rndState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rndState = x;

    return lo + (int32_t)(x % (uint32_t)(hi - lo));

}
