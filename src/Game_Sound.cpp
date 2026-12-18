#include "Game.h"
#include "sounds/Sounds.h"

// ----------------------------------------------------------------------------
//  Sound: the original streamed its samples and music from the SD card;
//  here they are the buzzer's effects and melodies (src/sounds/Sounds.h).
//  The title's setting decides which play: music, effects, both or none.
//

void Game::initSound() {

    audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]));

}


void Game::playSoundEffect(SoundTheme theme) {

    switch (this->cookie->sfx) {

        case SoundEffects::SFX:
        case SoundEffects::Both:
            audio::sfx(theme);
            break;

        default: break;

    }

}


void Game::playTheme(uint8_t trackNumber) {

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
        case SoundEffects::Both:
            audio::melody(Sounds::TRACKS[trackNumber % 3]);
            break;

        default:
            audio::stopMusic();
            break;

    }

}
