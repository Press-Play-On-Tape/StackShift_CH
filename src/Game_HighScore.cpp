#include "Game.h"
#include "utils/Utils.h"
#include "utils/Palettes.h"
#include "images/Images.h"

using namespace Layout;


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::doHighScore_Init() {

    this->cursor = 0;
    this->gameState = GameState::HighScore;

    for (Particle &particle : this->particles) particle.setCounter(0);     // no balloons left over from the game

    for (uint8_t x = 0; x < HS_Cols; x++) {

        uint8_t start = rnd(0, 13);

        for (uint8_t y = 0; y < HS_Rows; y++) {

            if (y >= start && y <= start + 2) {
                this->scoreGameBoard[x][y] = static_cast<uint8_t>(static_cast<uint8_t>(this->getRandomBoardType(this->level, 0)) << 4) + rnd(4);
            }
            else {
                this->scoreGameBoard[x][y] = static_cast<uint8_t>(BoardType::None) << 4;
            }

        }

    }

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::doHighScore() {

    bool flash = Utils::getFrameCountHalf(48);
    uint8_t index = cookie->getScoreIndex();
    const uint8_t l = static_cast<uint8_t>(this->level);

    static const uint8_t frameCount[16] = { 4, 5, 7, 4, 6,   5, 7, 6, 5, 6,   4, 5, 6, 4, 5,   6 };

    for (uint8_t x = 0; x < HS_Cols; x++) {

        BoardType bt = static_cast<BoardType>(this->scoreGameBoard[x][HS_Rows - 1] >> 4);
        uint8_t temp = this->scoreGameBoard[x][HS_Rows - 1];

        if (Utils::isFrameCount(frameCount[x])) {

            for (uint8_t y = HS_Rows - 1; y > 0; y--) {

                this->scoreGameBoard[x][y] = (this->scoreGameBoard[x][y - 1] & 0xf0) + (((this->scoreGameBoard[x][y - 1] & 0x0f) + 1) % 4);

            }

            if (bt != BoardType::None) {
                this->scoreGameBoard[x][0] = (static_cast<uint8_t>(this->getRandomBoardType(this->level, 0)) << 4) + rnd(4);
            }
            else {
                this->scoreGameBoard[x][0] = temp;
            }

        }

    }



	// Handle other input ..

    if (index != NO_SCORE) {

        if (PC::buttons.pressed(BTN_LEFT) && this->cursor > 0) {
            this->cursor--;
        }

        if (PC::buttons.pressed(BTN_RIGHT) && this->cursor < 2) {
            this->cursor++;
        }

        char &initial = cookie->initials[l][index][this->cursor];

        if (PC::buttons.pressed(BTN_UP) || PC::buttons.repeat(BTN_UP, 16)) {

            initial = (initial >= 26 ? 1 : initial + 1);

        }

        if (PC::buttons.pressed(BTN_DOWN) || PC::buttons.repeat(BTN_DOWN, 16)) {

            // From A, or a blank, round to Z (the Pokitto's went from a blank to Y).
            initial = (initial <= 1 ? 26 : initial - 1);

        }

        if (PC::buttons.pressed(BTN_A)) {

            if (cookie->initials[l][index][0] != 0 && cookie->initials[l][index][1] != 0 && cookie->initials[l][index][2] != 0) {

                cookie->saveCookie();
                cookie->setScoreIndex(NO_SCORE);        // the Pokitto's setLastScore(level, 0) did this

            }
            else if (this->cursor < 2 && cookie->initials[l][index][this->cursor] != 0) {
                this->cursor++;
            }

        }

    }
    else {

        if (PC::buttons.pressed(BTN_LEFT)) {

            if (this->level == Level::Timer) {
                this->level = Level::Hard;
            }
            else {
                this->level = Level::Easy;
            }
        }

        if (PC::buttons.pressed(BTN_RIGHT)) {

            if (this->level == Level::Easy) {
                this->level = Level::Hard;
            }
            else {
                this->level = Level::Timer;
            }

        }

        if (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B)) {
        	gameState = GameState::Title;
        }

    }


    // ----------------------------------------------------------------------------
    //  Render the state ..

    for (uint8_t x = 0; x < HS_Cols; x++) {

        for (uint8_t y = 0; y < HS_Rows; y++) {

            BoardType bt = static_cast<BoardType>(this->scoreGameBoard[x][y] >> 4);

            if (bt != BoardType::None) {

                const uint8_t n = this->getFrameNumber(bt);
                const uint8_t frame = this->scoreGameBoard[x][y] & 0x03;

                PD::drawBitmap(x * HS_Col_W, y * PartSize, Images::GreySymbols[n][frame], Images::GreyRemaps[n]);

            }

        }

    }

    PD::drawBitmap(HS_Title_X, HS_Title_Y, Images::HighScore);


    // The level, between two lines (LEFT and RIGHT change it) ..

    static const char * const Levels[3] = { "EASY", "HARD", "TIMER" };

    PD::drawLine(22, HS_Level_Y + 2, 51, HS_Level_Y + 2, Colour::LightGrey);
    PD::drawLine(77, HS_Level_Y + 2, 106, HS_Level_Y + 2, Colour::LightGrey);
    PD::printCentred(65, HS_Level_Y, Levels[l], Colour::LightGrey);


    // Has a new High Score been set ?

    if (index != NO_SCORE) {

        const int16_t y = HS_Rows_Y + (index * HS_Row_H);


        // Render Highlights on either side of the entry ..

        PD::drawBitmap(HS_Highlight_L, y, Images::HS_Highlight);
        PD::drawBitmap(HS_Highlight_R, y, Images::HS_Highlight);


        // Render score and name entry ..

        for (uint8_t x = 0; x < 3; x++) {

            if ((this->cursor == x && flash) || this->cursor != x) {

                const int16_t xx = HS_Initials_X + (x * HS_Initial_W);
                const char c = this->cookie->initials[l][index][x];

                if (c > 0) {
                    const char s[2] = { static_cast<char>(c + 64), 0 };
                    PD::print(xx, y, s, Colour::White);
                }
                else {
                    PD::fillRect(xx, y, 3, 5, Colour::White);
                }

            }

        }

        PD::printNumber(HS_Digits_X, y, cookie->lastScore, 5, Colour::White);

    }
    else {

        if (Utils::isFrameCount(24)) this->launchHighScoreParticles();
        this->renderParticles();

    }


    // Render remaining scores ..

    for (uint8_t y = 0; y < 5; y++) {

        if (index == y) continue;

        const int16_t yy = HS_Rows_Y + (y * HS_Row_H);

        for (uint8_t x = 0; x < 3; x++) {

            const char s[2] = { static_cast<char>(cookie->initials[l][y][x] + 64), 0 };
            PD::print(HS_Initials_X + (x * HS_Initial_W), yy, s, Colour::LightGrey);

        }

        PD::printNumber(HS_Digits_X, yy, cookie->score[l][y], 5, Colour::LightGrey);

    }

}
