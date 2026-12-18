#include "Game.h"
#include "utils/Utils.h"
#include "utils/Palettes.h"
#include "images/Images.h"

using namespace Layout;


// ----------------------------------------------------------------------------
//  The level, the scores and (in a timed game) the timer, either side of the
//  board. Greyed on the pause screen.
//
void Game::drawScore(bool renderHeadings, bool grey) {

    const uint8_t *remap = grey ? Images::Remap_Grey : nullptr;

    if (renderHeadings) {

        const uint8_t *label = Images::Level_Labels[static_cast<uint8_t>(this->level)];

        PD::drawBitmap((Left_W - gfx_sprite4W(label)) / 2, Level_Y, label, remap);
        PD::drawBitmap((Left_W - gfx_sprite4W(Images::Score)) / 2, Score_Y, Images::Score, remap);
        // Centred on its side, but kept on the screen when wider than it.
        const int16_t hiW = gfx_sprite4W(Images::HiScore);
        int16_t hiX = Right_X + (Right_W - hiW) / 2;
        if (hiX + hiW > 128) hiX = 128 - hiW;
        hiX--;                                              // in line with the timer's gauge
        PD::drawBitmap(hiX, Score_Y, Images::HiScore, remap);

    }

    constexpr int16_t DigitsW = 5 * 4 - 1;
    constexpr int16_t Score_X = (Left_W - DigitsW) / 2;
    constexpr int16_t HiScore_X = Right_X + (Right_W - DigitsW) / 2;

    if (highScore > currentScore) {

        const uint8_t colour = grey ? Colour::DarkGrey : Colour::White;

        PD::printNumber(HiScore_X, Digits_Y, highScore, 5, colour);
        PD::printNumber(Score_X, Digits_Y, currentScore, 5, colour);

    }
    else {

        // A new high score: both show it, flashing red.

        if (Utils::getFrameCountHalf(48)) {

            PD::printNumber(HiScore_X, Digits_Y, currentScore, 5, Colour::Red);
            PD::printNumber(Score_X, Digits_Y, currentScore, 5, Colour::Red);

        }

    }


    // The timer: the points towards the next 500, and the gauge running down.

    if (this->level == Level::Timer && this->gameState != GameState::End) {

        const uint16_t target = this->currentScore - this->lastScore;
        const uint8_t colour = grey ? Colour::DarkGrey : Colour::White;

        constexpr int16_t TimerText_X = Right_X + (Right_W - (7 * 4 - 1)) / 2;
        PD::printNumber(TimerText_X, Timer_Y, target, 3, colour);
        PD::print(TimerText_X + 12, Timer_Y, "/500", colour);

        // Gauge.png, its bar (1, 1 to its right edge, 2 high) blacked from the right
        // as the time runs out, then Gauge_End.png after it, which the black never touches.

        const uint8_t *gaugeRemap = grey ? Images::Remap_GaugeGrey : nullptr;
        const int16_t gaugeW = gfx_sprite4W(Images::Gauge);
        const int16_t bar = gaugeW - 1;
        const int16_t gaugeWidth = bar - (bar * this->timer) / 100;

        PD::drawBitmap(Gauge_X, Gauge_Y, Images::Gauge, gaugeRemap);

        if (gaugeWidth > 0) {
            PD::fillRect(Gauge_X + gaugeW, Gauge_Y + 1, -gaugeWidth, 2, Colour::Black);
        }

        PD::drawBitmap(Gauge_X + gaugeW, Gauge_Y, Images::Gauge_End, gaugeRemap);

    }

}


// ----------------------------------------------------------------------------
//  The waves scrolling across the top and bottom, and the board's frame with
//  the next column's box. Their colour changes every 500 points.
//
void Game::drawFrame() {

    const uint8_t color = ((this->currentScore / 500) % 4) + 1;
    const uint8_t *remap = Images::WaveRemaps[color - 1];

    for (int16_t x = 0; x < 3; x++) {

        PD::drawBitmap(xPos_Top + (x * Wave_W), WaveTop_Y, Images::Wave_Top, remap);
        PD::drawBitmap(xPos_Bot - (x * Wave_W), WaveBot_Y, Images::Wave_Bot, remap);

    }

    xPos_Top = xPos_Top - 2;
    if (xPos_Top <= -Wave_W) xPos_Top = 0;
    xPos_Bot = xPos_Bot + 2;
    if (xPos_Bot >= 128) xPos_Bot = xPos_Bot - Wave_W;

    const int16_t xLeft = Board_X + this->shake.xOffset;
    const int16_t yTop = Board_Y + this->shake.yOffset;
    constexpr int16_t width = Board_W;
    constexpr int16_t height = Board_H;


    // The board's inside is black, over the waves ..

    PD::fillRect(xLeft - 1, yTop - 1, width + 3, height + 3, Colour::Black);
    PD::fillRect(xLeft + width, yTop - 1, Next_W + 2, Next_H + 3, Colour::Black);


    // Its frame, the corners left open ..

    PD::drawLine(xLeft + 1, yTop, xLeft + width - 1, yTop, color);                              // top
    PD::drawLine(xLeft + 1, yTop + height, xLeft + width - 1, yTop + height, color);            // bottom
    PD::drawLine(xLeft, yTop + 1, xLeft, yTop + height - 1, color);                             // left
    PD::drawLine(xLeft + width, yTop + 1, xLeft + width, yTop + Next_H - 1, color);             // right
    PD::drawLine(xLeft + width, yTop + Next_H + 1, xLeft + width, yTop + height - 1, color);


    // .. and the next column's box.

    PD::drawLine(xLeft + width + 1, yTop, xLeft + width + Next_W - 1, yTop, color);             // top
    PD::drawLine(xLeft + width + Next_W, yTop + 1, xLeft + width + Next_W, yTop + Next_H - 1, color);   // side
    PD::drawLine(xLeft + width + 1, yTop + Next_H, xLeft + width + Next_W - 1, yTop + Next_H, color);   // bottom

}


void Game::drawNextColumn() {

    for (uint8_t i = 4, y = Next_Y; i > 1; i--, y = y + PartSize) {

        const uint8_t frame = this->isRockPart(this->launchBlocks[i]) ? 2 : 0;

        PD::drawBitmap(Next_X + this->shake.xOffset, y + this->shake.yOffset, Images::Symbols[this->getFrameNumber(this->launchBlocks[i])][frame]);

    }

}


// ----------------------------------------------------------------------------
//  The tape playing, its reels turning: only while there is music.
//
void Game::drawTrack() {

    switch (this->cookie->sfx) {

        case SoundEffects::Both:
        case SoundEffects::Music:

            PD::drawBitmap(Tape_X, Tape_Y, Images::Tapes[this->cookie->track][(PC::frameCount % 48) / 16]);
            break;

        default: break;

    }

}


void Game::drawBoard() {

    for (uint8_t row = 0; row < BOARD_HEIGHT; row++) {

        for (uint8_t col = 0; col < BOARD_WIDTH; col++) {

            if (gameBoard[col][row] == BoardType::None) continue;

            const int16_t x = Cells_X + (col * PartSize) + this->shake.xOffset;
            const int16_t y = Cells_Y + (row * PartSize) + this->shake.yOffset;

            PD::drawBitmap(x, y, Images::Symbols[this->getFrameNumber(this->gameBoard[col][row])][this->gameBoard_Frames[col][row] & 3]);

        }

    }

}


// ----------------------------------------------------------------------------
//  The streak of a column dropped (UP), for a frame or two.
//
void Game::drawDropped() {

    if (dropCount > 0) {

        dropCount--;

        const int16_t x = Cells_X + (dropCol * PartSize) + BlockSize / 2;
        PD::drawLine(x, Cells_Y + (dropRow * PartSize), x, Cells_Y + ((dropRowSearch - 1) * PartSize), Colour::White);

    }

}
