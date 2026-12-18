#include "Game.h"
#include "utils/Palettes.h"
#include "images/Images.h"

using namespace Layout;


// The menu, along the bottom: its words in the 3 x 5 font (the Pokitto's
// were pictures), and the sound setting's icon.
static const char * const MenuWords[4] = { "EASY", "HARD", "TIMER", "SCORES" };
static const int16_t MenuX[5] = { 4, 24, 44, 68, 99 };


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::doTitle() {

    if (this->splashScreenVariables.buttonCounter == 0 && PC::buttons.pressed(BTN_LEFT) && this->titleCursor > 0) {

        this->titleCursor--;

    }

    if (this->splashScreenVariables.buttonCounter == 0 && PC::buttons.pressed(BTN_RIGHT) && this->titleCursor < 4) {

        this->titleCursor++;

    }


    if (this->splashScreenVariables.buttonCounter > 0 ? false : (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B))) {

        switch (this->titleCursor) {

            case 0:
                this->level = Level::Easy;
                this->gameState = GameState::Play_Init;
                break;

            case 1:
                this->level = Level::Hard;
                this->gameState = GameState::Play_Init;
                break;

            case 2:
                this->level = Level::Timer;
                this->gameState = GameState::Play_Init;
                break;

            case 3:
                this->cookie->setScoreIndex(NO_SCORE);
                this->gameState = GameState::HighScore_Init;
                break;

            case 4:
                this->cookie->sfx++;
                this->cookie->saveCookie();
                break;

        }

    }


    draw_waves();

    PD::drawBitmap(0, Title_Y, Images::Title);
    PD::drawBitmap(TitleAnim_X, Title_Y, Images::Title_Anim[(PC::frameCount / 4) % 4]);

    for (uint8_t i = 0; i < 4; i++) {
        PD::print(MenuX[i], Menu_Y, MenuWords[i], this->titleCursor == i ? Colour::White : Colour::DarkGrey);
    }

    PD::drawBitmap(MenuX[4], Menu_Y - 1, Images::Sound_Icons[static_cast<uint8_t>(this->cookie->sfx)],
                   this->titleCursor == 4 ? Images::Remap_SoundOn : Images::Remap_SoundOff);


    // The cursor: a red block over the choice.

    const int16_t w = (this->titleCursor < 4 ? PD::width(MenuWords[this->titleCursor]) : gfx_sprite4W(Images::Sound_Both));
    PD::drawBitmap(MenuX[this->titleCursor] + (w - BlockSize) / 2, MenuCursor_Y, Images::Symbols[static_cast<uint8_t>(BoardType::Existing_Red)][0]);

}


// ----------------------------------------------------------------------------
//  The title's waves, top and bottom: the original's sums (in floats there),
//  in fx::isin()'s 1/256 turns and sixteenths of a pixel, scaled to the
//  screen (0.58 across, 0.73 down).
//
void Game::draw_waves() {

    constexpr int16_t TopOffset = -4 * 16 - 6;          // -6 there
    constexpr int16_t BotOffset = 4 * 16 + 6;           //  6 there
    constexpr int16_t Height = 14 * 16 + 9;             // 20 there

    const uint32_t f = PC::frameCount;

    // amp = 6 * sin(frame / 96 radians): 4.4 pixels here (half the original speed).
    const int16_t amp = (70 * fx::isin((int)((f * 109) / 256))) / 256;

    for (int16_t x = 0; x < 128; x = x + 2) {

        // tt = x / 32 + frame / 4 radians, x in the Pokitto's pixels (half speed).
        const int a = (x * 562) / 256 + (int)((f * 41) / 4);

        const int16_t largeColourHeight = (Height + (amp * fx::isin(a + 23)) / 256) / 16;
        const int16_t smallColourHeight = ((amp * fx::isin(a + 10)) / 256) / 16;

        const int16_t top = largeColourHeight + TopOffset / 16;
        const int16_t bot = 128 + BotOffset / 16 - largeColourHeight;

        PD::fillRect(x, 0, 2, top, Colour::Navy);
        PD::fillRect(126 - x, bot, 2, 128, Colour::Navy);

        PD::fillRect(x, top, 2, smallColourHeight, Colour::Blue);
        PD::fillRect(126 - x, bot - smallColourHeight, 2, smallColourHeight, Colour::Blue);

    }

}
