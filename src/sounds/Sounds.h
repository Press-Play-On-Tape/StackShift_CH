#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed three music tracks (original/music/Stack_05.raw to
//  Stack_07.raw, the tapes of the pause screen) and seven sampled effects
//  from the SD card. CHGame plays one note at a time, so the tracks are
//  melodies written for it, and each effect is a step table shaped like the
//  sample it replaces.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // Stack_01, a column comes to rest: a low bloop.
    AUDIO_STEPS(BUBBLE_SHORT) = { AUDIO_STEP(380, 820, 34) };

    // Stack_02, a match: two bubbles rising.
    AUDIO_STEPS(BUBBLE_MED) = { AUDIO_STEP(520, 1300, 40), AUDIO_REST(12), AUDIO_STEP(760, 1800, 46) };

    // Stack_03, two matches at once: three, higher.
    AUDIO_STEPS(BUBBLE_MED2) = { AUDIO_STEP(620, 1500, 36), AUDIO_REST(10), AUDIO_STEP(880, 2000, 36),
                                 AUDIO_REST(10), AUDIO_STEP(1180, 2600, 50) };

    // Stack_04 (the original never played it): a long bubbling run.
    AUDIO_STEPS(BUBBLE_LONG) = { AUDIO_STEP(500, 1200, 40), AUDIO_REST(10), AUDIO_STEP(640, 1500, 40),
                                 AUDIO_REST(10), AUDIO_STEP(800, 1900, 40), AUDIO_REST(10), AUDIO_STEP(1000, 2400, 60) };

    // Stack_08, the pause: a two-note chime.
    AUDIO_STEPS(CHIME) = { AUDIO_STEP(2093, 0, 70), AUDIO_STEP(2637, 0, 150) };

    // Stack_09, the deck cleared ("awesome!"): a rising fanfare.
    AUDIO_STEPS(AWESOME) = { AUDIO_STEP(1047, 0, 60), AUDIO_STEP(1319, 0, 60), AUDIO_STEP(1568, 0, 60),
                             AUDIO_STEP(2093, 0, 120), AUDIO_REST(30), AUDIO_STEP(1568, 0, 60), AUDIO_STEP(2093, 0, 240) };

    // Stack_10, the timer filled again: a quick climb.
    AUDIO_STEPS(TIMER) = { AUDIO_STEP(1568, 0, 50), AUDIO_STEP(2093, 0, 50), AUDIO_STEP(2637, 0, 50),
                           AUDIO_STEP(3136, 0, 110) };

    // In the order of SoundTheme (src/utils/Consts.h).
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(BUBBLE_SHORT, 1),
        AUDIO_EFFECT(BUBBLE_MED, 2),
        AUDIO_EFFECT(BUBBLE_MED2, 2),
        AUDIO_EFFECT(BUBBLE_LONG, 2),
        AUDIO_EFFECT(CHIME, 3),
        AUDIO_EFFECT(AWESOME, 4),
        AUDIO_EFFECT(TIMER, 4),
    };


    // The three tapes: (MIDI note, length) pairs, 0 = a rest. Each repeats.

    // Track 1 (the green tape): a bouncing tune in C.
    static const uint8_t TRACK1_NOTES[] = {
        84,2, 88,2, 91,2, 88,2, 93,2, 91,2, 88,4,
        86,2, 89,2, 93,2, 89,2, 91,4, 0,4,
        84,2, 88,2, 91,2, 96,2, 95,2, 93,2, 91,4,
        89,2, 88,2, 86,2, 83,2, 84,4, 0,4,
    };

    // Track 2 (the red tape): a swing in A minor.
    static const uint8_t TRACK2_NOTES[] = {
        93,3, 96,1, 100,2, 98,2, 96,2, 93,2, 91,4,
        93,3, 96,1, 98,2, 100,2, 101,4, 100,4,
        98,2, 96,2, 95,2, 96,2, 98,4, 93,4,
        91,2, 93,2, 95,2, 91,2, 93,6, 0,2,
    };

    // Track 3 (the blue tape): a driving run in D.
    static const uint8_t TRACK3_NOTES[] = {
        86,1, 86,1, 93,2, 86,1, 86,1, 91,2, 86,1, 86,1, 90,2, 88,2, 86,2,
        90,1, 90,1, 97,2, 90,1, 90,1, 95,2, 93,2, 91,2, 90,4,
        86,1, 86,1, 93,2, 86,1, 86,1, 95,2, 97,2, 98,2, 97,2, 95,2,
        93,2, 91,2, 90,2, 88,2, 86,4, 0,4,
    };

    static const audio::Melody TRACKS[3] = {
        { TRACK1_NOTES, sizeof(TRACK1_NOTES) / 2, 110, 16 },
        { TRACK2_NOTES, sizeof(TRACK2_NOTES) / 2, 120, 18 },
        { TRACK3_NOTES, sizeof(TRACK3_NOTES) / 2, 95, 14 },
    };

}
