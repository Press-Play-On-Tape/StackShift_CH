#pragma once

#include <stdint.h>

#define ROCK_POINTS 25
#define NO_SCORE 255
#define BOARD_WIDTH 6
#define BOARD_HEIGHT 15
#define PARTICLE_MAX 100            // 200 on the Pokitto: CHGame has 18 KB of RAM

#define NO_BLOCK_FOUND 255
#define COOKIE_INITIALISED 15

#define ROCK_FREQ_LOW_EASY 20
#define ROCK_FREQ_MED_EASY 15
#define ROCK_FREQ_HIGH_EASY 10

#define ROCK_FREQ_LOW_HARD 10
#define ROCK_FREQ_MED_HARD 8
#define ROCK_FREQ_HIGH_HARD 6

#define SCORING_ROW_COUNT_PART_STOPPED 2
#define SCORING_ROW_COUNT_SCORING_COMBO 12

#define GAME_SPEED_INC_HARD 800
#define GAME_SPEED_INC_EASY 1600


// -----------------------------------------------------------------------------
//  Where things are on CHGame's 128 x 128 screen (the Pokitto's was 220 x 176).
//
//  The board keeps its 6 x 15 cells, on an 8-pixel grid (11 on the Pokitto)
//  with 7 x 7 blocks (8 x 8), so it fills the screen's height. The level and
//  your score are on its left; the next column, the tape playing, the timer
//  and the high score on its right.

namespace Layout {

    constexpr int16_t PartSize = 8;                 // a cell of the board
    constexpr int16_t BlockSize = 7;                // a block in it

    // The board's frame: its top left corner, and its size (lines included).
    constexpr int16_t Board_X = 31;
    constexpr int16_t Board_Y = 2;
    constexpr int16_t Board_W = BOARD_WIDTH * PartSize + 2;         // 50: the right line is at Board_X + Board_W
    constexpr int16_t Board_H = BOARD_HEIGHT * PartSize + 2;        // 122: the bottom line is at Board_Y + Board_H

    // The first block's place (the frame, then a pixel of space).
    constexpr int16_t Cells_X = Board_X + 2;
    constexpr int16_t Cells_Y = Board_Y + 2;

    // The box of the next column, joined to the board's right side.
    constexpr int16_t Next_W = 10;                  // its right line is at Board_X + Board_W + Next_W
    constexpr int16_t Next_H = 26;                  // its bottom line is at Board_Y + Next_H
    constexpr int16_t Next_X = Board_X + Board_W + 2;
    constexpr int16_t Next_Y = Board_Y + 2;

    // The panels either side of the board.
    constexpr int16_t Left_W = Board_X;                             // 0 .. 30
    constexpr int16_t Right_X = Board_X + Board_W + Next_W + 1;     // 92 .. 127
    constexpr int16_t Right_W = 128 - Right_X;

    constexpr int16_t Level_Y = 33;                 // EASY / HARD / TIMER
    constexpr int16_t Score_Y = 58;                 // SCORE and HI SCORE
    constexpr int16_t Digits_Y = 81;                // the scores

    constexpr int16_t Tape_X = Right_X + 2;         // the tape playing
    constexpr int16_t Tape_Y = 2;

    constexpr int16_t Gauge_X = Right_X;            // the timer's gauge (Gauge.png: its bar is 1, 1 to its right edge, 2 high; Gauge_End.png after it)
    constexpr int16_t Gauge_Y = 36;
    constexpr int16_t Timer_Y = 45;                 // "123/500"

    // The waves, scrolling across the top and the bottom of the play screen.
    constexpr int16_t Wave_W = 118;                 // Wave_Top.png's width: the pattern's repeat
    constexpr int16_t WaveTop_Y = 0;
    constexpr int16_t WaveBot_Y = 128 - 16;

    // The particles' floor: the board's bottom.
    constexpr int16_t Floor_Y = Cells_Y + BOARD_HEIGHT * PartSize - 2;

    // The title screen.
    constexpr int16_t Title_Y = 24;
    constexpr int16_t TitleAnim_X = 57;
    constexpr int16_t Menu_Y = 101;                 // the words; the sound icon is 2 higher
    constexpr int16_t MenuCursor_Y = 90;

    // Game over.
    constexpr int16_t GameOver_X = 13;
    constexpr int16_t GameOver_Y = 25;

    // The high scores.
    constexpr int16_t HS_Title_X = 15;
    constexpr int16_t HS_Title_Y = 6;
    constexpr int16_t HS_Level_Y = 66;
    constexpr int16_t HS_Rows_Y = 76;
    constexpr int16_t HS_Row_H = 9;
    constexpr int16_t HS_Initials_X = 40;
    constexpr int16_t HS_Initial_W = 6;
    constexpr int16_t HS_Digits_X = 70;
    constexpr int16_t HS_Highlight_L = 34;
    constexpr int16_t HS_Highlight_R = 92;
    constexpr uint8_t HS_Cols = 11;                 // the grey blocks falling behind: 11 columns of 12 pixels
    constexpr uint8_t HS_Rows = 16;                 // and 16 rows of 8
    constexpr int16_t HS_Col_W = 12;

    // The pause screen: the tapes' carousel.
    constexpr int16_t ArrowLeft_X = 22;
    constexpr int16_t ArrowRight_X = 102;
    constexpr int16_t Arrow_Y = 62;
    constexpr int16_t Carousel_X = 24;
    constexpr int16_t Carousel_Y = 51;

}


enum class SoundEffects : uint8_t {
    Both,
    Music,
    SFX,
    None
};

enum class Level : uint8_t {
    Easy,
    Hard,
    Timer
};

enum class SoundTheme : uint8_t {
    Bubble_Short,
    Bubble_Med,
    Bubble_Med2,
    Bubble_Long,
    Chime,
    Awesome,
    Timer,
    Unknown
};

enum class Color : uint8_t {
    Green,
    Red,
    Yellow,
    White,
    MauvePink,
    Max = MauvePink
};

enum class ExplosionSize : uint8_t {
    Small,
    Medium,
    Large,
    None
};

enum class ParticleType : uint8_t {
    Zero,
    One,
    Two,
    Score,
    Clear,
    ClearStar,
};

enum class GameState : uint8_t {
    SplashScreen,
    Title,
    Play_Init,
    Play,
    End,
    HighScore_Init,
    HighScore,
    Pause_Init,
    Pause
};

enum class BoardType : uint8_t {
    Existing_Green,
    Existing_Red,
    Existing_Yellow,
    Existing_Rock, //3
    Existing_First = Existing_Green,
    Existing_Last = Existing_Rock,
    New_Green,
    New_Red,
    New_Yellow,
    New_Rock, //7
    New_First = New_Green,
    New_Last = New_Rock,
    Marked_Green,
    Marked_Red,
    Marked_Yellow,
    Marked_Rock, //1
    Marked_First = Marked_Green,
    Marked_Last = Marked_Rock,
    None,
};

struct SplashScreenVariables {

    uint8_t counter = 0;
    uint8_t buttonCounter = 0;

};

struct Shake {
    ExplosionSize explosionSize = ExplosionSize::None;
    uint8_t count = 0;
    int16_t xOffset = 0;
    int16_t yOffset = 0;
};


inline SoundEffects &operator++(SoundEffects &c ) {
    c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) + 1) % 4 );
    return c;
}

inline SoundEffects operator++(SoundEffects &c, int ) {
    SoundEffects result = c;
    ++c;
    return result;
}

inline SoundEffects &operator--(SoundEffects &c ) {
    if (static_cast<uint8_t>(c) > 0) {
        c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) - 1) % 4 );
    }
    else {
        c = static_cast<SoundEffects>( 3 );
    }
    return c;
}

inline SoundEffects operator--(SoundEffects &c, int ) {
    SoundEffects result = c;
    --c;
    return result;
}
