#pragma once

// The art: every sprite is a PNG in art/, built into Sprites.h / Sprites.cpp
// by scripts/make_art.py. The sets the game picks from by number, and the
// colour remaps that make one picture serve as several (the grey labels of
// the pause screen, the waves' four colours, the balloons'), are here
// (Images.cpp), in the original's order.

#include "Sprites.h"

namespace Images {

    extern const uint8_t * const Symbols[8][4];             // by frame number (Game::getFrameNumber), then frame
    extern const uint8_t * const GreySymbols[3][4];         // green, red, yellow: drawn with GreyRemaps[]
    extern const uint8_t * const GreyRemaps[3];
    extern const uint8_t * const Title_Anim[4];
    extern const uint8_t * const Tapes[3][3];               // by track, then frame
    extern const uint8_t * const Tapes_Shadow[3];
    extern const uint8_t * const Sound_Icons[4];            // by SoundEffects: Both, Music, SFX, None
    extern const uint8_t * const Level_Labels[3];           // by Level: Easy, Hard, Timer
    extern const uint8_t * const ScoreBalloons[3];          // small, medium, large: drawn with BalloonRemaps[]
    extern const uint8_t * const BalloonRemaps[4];          // by Color: Green, Red, Yellow, White

    extern const uint8_t * const WaveRemaps[4];             // the waves' colours, as the score climbs

    extern const uint8_t Remap_SoundOn[16];                 // the sound icon, chosen
    extern const uint8_t Remap_SoundOff[16];                // the sound icon, not chosen
    extern const uint8_t Remap_Grey[16];                    // the labels and the menu, greyed
    extern const uint8_t Remap_GaugeGrey[16];               // the timer's gauge, greyed

}
