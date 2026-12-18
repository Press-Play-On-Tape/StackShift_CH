#include "Images.h"

namespace Images {

    // The blocks, by Game::getFrameNumber(): green, red, yellow, rock, then the
    // same marked for clearing. A rock's frame counts the hits it has left
    // (2, 1, 0), so its pictures run from whole to broken.
    const uint8_t * const Symbols[8][4] = {
        { Green_00, Green_01, Green_02, Green_03 },
        { Red_00, Red_01, Red_02, Red_03 },
        { Yellow_00, Yellow_01, Yellow_02, Yellow_03 },
        { Rock_02, Rock_01, Rock_00, Rock_02 },
        { Green_Clear_00, Green_Clear_01, Green_Clear_02, Green_Clear_03 },
        { Red_Clear_00, Red_Clear_01, Red_Clear_02, Red_Clear_03 },
        { Yellow_Clear_00, Yellow_Clear_01, Yellow_Clear_02, Yellow_Clear_03 },
        { Rock_02, Rock_02, Rock_02, Rock_02 },
    };

    // The high scores' falling blocks: the marked ones, greyed.
    const uint8_t * const GreySymbols[3][4] = {
        { Green_Clear_00, Green_Clear_01, Green_Clear_02, Green_Clear_03 },
        { Red_Clear_00, Red_Clear_01, Red_Clear_02, Red_Clear_03 },
        { Yellow_Clear_00, Yellow_Clear_01, Yellow_Clear_02, Yellow_Clear_03 },
    };

    //                                      0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15
    static const uint8_t Remap_GreyGreen[16]  = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10, 5,12,13,14,15 };
    static const uint8_t Remap_GreyRed[16]    = { 0, 1, 2, 3, 4, 5, 6, 7, 2, 9,10,11,12,13, 5,15 };
    static const uint8_t Remap_GreyYellow[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 4, 5,11,12,13,14,15 };

    const uint8_t * const GreyRemaps[3] = { Remap_GreyGreen, Remap_GreyRed, Remap_GreyYellow };

    const uint8_t * const Title_Anim[4] = { Title_00, Title_01, Title_02, Title_03 };

    const uint8_t * const Tapes[3][3] = {
        { GreenTape_00, GreenTape_01, GreenTape_02 },
        { RedTape_00, RedTape_01, RedTape_02 },
        { BlueTape_00, BlueTape_01, BlueTape_02 },
    };

    const uint8_t * const Tapes_Shadow[3] = { GreenTape_Shadow, RedTape_Shadow, BlueTape_Shadow };

    const uint8_t * const Sound_Icons[4] = { Sound_Both, Sound_Music, Sound_SFX, Sound_None };

    const uint8_t * const Level_Labels[3] = { Easy, Hard, Timer };

    // The balloons are drawn green: the other colours are remaps of it.
    const uint8_t * const ScoreBalloons[3] = { Balloon_Sml, Balloon_Med, Balloon_Lrg };

    static const uint8_t Remap_BalloonRed[16]    = { 0, 1, 2, 8, 4, 5, 6, 7, 8, 9,10,14,12,13,14,15 };
    static const uint8_t Remap_BalloonYellow[16] = { 0, 1, 2, 9, 4, 5, 6, 7, 8, 9,10,10,12,13,14,15 };
    static const uint8_t Remap_BalloonWhite[16]  = { 0, 1, 2, 6, 4, 5, 6, 7, 8, 9,10, 7,12,13,14,15 };

    const uint8_t * const BalloonRemaps[4] = { nullptr, Remap_BalloonRed, Remap_BalloonYellow, Remap_BalloonWhite };

    // The waves are drawn navy and blue (the first 500 points), then plum and
    // red, green and green, orange and yellow.
    static const uint8_t Remap_WavePlum[16]   = { 0, 2, 2, 3, 4, 5, 6, 7, 8, 9,10,11, 8,13,14,15 };
    static const uint8_t Remap_WaveGreen[16]  = { 0, 3, 2, 3, 4, 5, 6, 7, 8, 9,10,11,11,13,14,15 };
    static const uint8_t Remap_WaveOrange[16] = { 0, 9, 2, 3, 4, 5, 6, 7, 8, 9,10,11,10,13,14,15 };

    const uint8_t * const WaveRemaps[4] = { nullptr, Remap_WavePlum, Remap_WaveGreen, Remap_WaveOrange };

    // White lettering to dark grey, its lavender shadow to navy.
    // The sound icon (Scrambler's, light grey; 'none' dark grey): white when chosen, dark grey when not.
    const uint8_t Remap_SoundOn[16]   = { 0, 1, 2, 3, 4, 7, 7, 7, 8, 9,10,11,12,13,14,15 };
    const uint8_t Remap_SoundOff[16]  = { 0, 1, 2, 3, 4, 5, 5, 7, 8, 9,10,11,12,13,14,15 };
    const uint8_t Remap_Grey[16]      = { 0, 1, 2, 3, 4, 5, 6, 5, 8, 9,10,11,12, 1,14,15 };
    const uint8_t Remap_GaugeGrey[16] = { 0, 1, 2, 3, 4, 5, 0, 5, 2, 9,10,11,12, 1, 5,15 };

}
