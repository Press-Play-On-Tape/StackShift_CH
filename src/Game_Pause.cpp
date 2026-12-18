#include "Game.h"
#include "images/Images.h"
#include "utils/Utils.h"

using namespace Layout;


// The carousel the three tapes turn on: 84 places, 0.58 across and 0.73 down
// of the Pokitto's, and which of three layers each is drawn in (0, the back,
// first).

static const uint8_t xPath[84] = {  0,  1,  2,  3,  5,  6,  7,  8,  9, 10, 12, 13, 14, 15, 16, 17, 19, 20, 21, 22, 23, 24, 26, 27, 28, 29, 30, 31, 32, 34, 35, 36, 37, 38, 39, 41, 42, 43, 44, 45, 46, 48,
                                   48, 46, 45, 44, 43, 42, 41, 39, 38, 37, 36, 35, 34, 32, 31, 30, 29, 28, 27, 26, 24, 23, 22, 21, 20, 19, 17, 16, 15, 14, 13, 12, 10,  9,  8,  7,  6,  5,  3,  2,  1,  0 };

static const uint8_t yPath[84] = {  7,  9, 10, 10, 11, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 12, 12, 12, 12, 12, 11, 10, 10,  9,
                                    7,  6,  4,  4,  4,  3,  3,  2,  2,  2,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  3,  3,  4,  4,  4,  6 };

static const uint8_t zPath[84] = {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,  2,
                                    2,  2,  2,  2,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };

static constexpr uint8_t Front = 21;            // the place at the front: the tape chosen


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::doPause_Init() {

    this->gameState = GameState::Pause;
    this->cursor = this->cookie->track;
    this->uploading = false;
    this->pathCounter = 0;

    // The playing tape at the front, the others behind it either side.

    const uint8_t t = this->cookie->track;
    pathIdx[t] = Front;
    pathIdx[(t + 1) % 3] = Front + 56;
    pathIdx[(t + 2) % 3] = Front + 28;

}


// ----------------------------------------------------------------------------
//  Handle state updates: LEFT and RIGHT turn the carousel, A puts the tape
//  at the front in the player (it flies up to it), START plays on.
//
void Game::doPause() {

    if (!this->uploading && pathCounter == 0) {

        if (PC::buttons.pressed(BTN_LEFT)) {

            pathDir = -1;
            pathCounter = 28;

        }

        if (PC::buttons.pressed(BTN_RIGHT)) {

            pathDir = 1;
            pathCounter = 28;

        }

        if (PC::buttons.pressed(BTN_C) || PC::buttons.pressed(BTN_B)) {
            this->gameState = GameState::Play;
        }

        if (PC::buttons.pressed(BTN_A)) {

            bool play = false;

            if (this->cookie->sfx == SoundEffects::None) {

                this->cookie->sfx = SoundEffects::Music;
                play = true;

            }
            else if (this->cookie->sfx == SoundEffects::SFX) {

                this->cookie->sfx = SoundEffects::Both;
                play = true;

            }
            else if (this->cookie->track != this->cursor) {

                play = true;

            }

            if (play) {

                this->uploading = true;
                this->xCass = Carousel_X + xPath[Front];
                this->yCass = Carousel_Y + yPath[Front];

            }

        }

    }

    if (pathCounter > 0) {

        pathCounter--;

        for (uint8_t i = 0; i < 3; i++) {

            pathIdx[i] = pathIdx[i] + pathDir;

            if (pathIdx[i] < 0) {
                pathIdx[i] = pathIdx[i] + 84;
            }

            if (pathIdx[i] >= 84) {
                pathIdx[i] = pathIdx[i] - 84;
            }

        }

        if (pathCounter == 0) {

            // Turning right brings the next tape to the front.
            this->cursor = (this->cursor + 3 + pathDir) % 3;

        }

    }


    // The tape flies up to the player, top right ..

    if (this->uploading) {

        if (xCass < Tape_X) xCass = (xCass + 2 > Tape_X ? Tape_X : xCass + 2);
        if (yCass > Tape_Y) yCass = (yCass - 3 < Tape_Y ? Tape_Y : yCass - 3);

        if (yCass == Tape_Y && xCass == Tape_X) {

            this->uploading = false;

            this->cookie->track = this->cursor;
            this->cookie->saveCookie();
            this->playTheme(this->cookie->track);

        }

    }


    // ----------------------------------------------------------------------------
    //  Render the state ..

    this->drawFrame();
    this->drawScore(true, true);
    this->drawTrack();

    if (pathCounter == 0) {

        PD::drawBitmap(ArrowLeft_X, Arrow_Y, Images::ArrowLeft);
        PD::drawBitmap(ArrowRight_X, Arrow_Y, Images::ArrowRight);

    }

    for (uint8_t z = 0; z < 3; z++) {

        for (uint8_t i = 0; i < 3; i++) {

            if (zPath[pathIdx[i]] == z) {

                if (this->uploading && i == this->cursor) {

                    PD::drawBitmap(xCass, yCass, Images::Tapes_Shadow[this->cursor]);

                }
                else {

                    PD::drawBitmap(Carousel_X + xPath[pathIdx[i]], Carousel_Y + yPath[pathIdx[i]], Images::Tapes_Shadow[i]);

                }

            }

        }

    }

}
