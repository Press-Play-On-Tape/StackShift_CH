#pragma once

#include <stdint.h>

namespace Palettes {

    // The original's palettePico (PICO-8's colours) in RGB444. Its 15 (peach)
    // was the Pokitto's "invisible" colour, and is clear here too (span4
    // sprites never draw 15). PAL in scripts/make_art.py; the swatches in
    // art/palette/StackShift.clr.
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0x235,      //  1 navy
        0x725,      //  2 plum
        0x085,      //  3 dark green
        0xA53,      //  4 brown
        0x655,      //  5 dark grey
        0xBBC,      //  6 light grey
        0xFEE,      //  7 white
        0xF05,      //  8 red
        0xFA0,      //  9 orange
        0xFE2,      // 10 yellow
        0x0D3,      // 11 green
        0x2AF,      // 12 blue
        0x879,      // 13 lavender
        0xF7A,      // 14 pink
        0xF0F,      // 15 clear: never drawn
    };

    // The splash screen's own colours (Regicide_CH's, from Dark Trails).
    // SPLASH_PAL in scripts/make_art.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

// The game's colours by name (Palettes::Game).
namespace Colour {
    constexpr uint8_t Black = 0;
    constexpr uint8_t Navy = 1;
    constexpr uint8_t Plum = 2;
    constexpr uint8_t DarkGreen = 3;
    constexpr uint8_t Brown = 4;
    constexpr uint8_t DarkGrey = 5;
    constexpr uint8_t LightGrey = 6;
    constexpr uint8_t White = 7;
    constexpr uint8_t Red = 8;
    constexpr uint8_t Orange = 9;
    constexpr uint8_t Yellow = 10;
    constexpr uint8_t Green = 11;
    constexpr uint8_t Blue = 12;
    constexpr uint8_t Lavender = 13;
    constexpr uint8_t Pink = 14;
}
