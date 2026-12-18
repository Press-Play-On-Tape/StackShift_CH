#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/StackShift_CH/StackShift_CH.ino"
// Stack Shift, for CHGame.
//
// Columns of three blocks fall into the well: shift them left and right,
// turn their blocks round (A and B), and line up colours across a row or
// down a column to clear them. Rocks break when matches are made beside
// them. Based on an original concept by Bateske; the Pokitto game is Press
// Play On Tape's (its files are kept in original/).
//
// The screens are laid out again for CHGame's 128 x 128 (the Pokitto's was
// 220 x 176): see Layout in src/utils/Consts.h.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Game.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("STSH 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(40);            // the Pokitto's rate: the game counts frames

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    gfx_flushAsync();

}
