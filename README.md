# Stack Shift for CHGame

Columns of three blocks fall into the well. Shift them left and right, turn their blocks round, and line up colours across a row or down a column to clear them. Rocks break when matches are made beside them, and clearing the whole bottom row clears the deck for 500 points. Easy, Hard (with rocks, and no column of one colour) and Timer (score 500 before the gauge runs out) modes.

This is Press Play On Tape's Pokitto game (on an original concept by Bateske), ported to CHGame. The Pokitto project is kept unchanged in [original/](original/).

## Controls

| Button | Menus | Playing |
|---|---|---|
| LEFT / RIGHT | Choose: Easy, Hard, Timer, Scores, sound. On the scores: change the level | Shift the column (hold to repeat) |
| A | Choose | Turn the column's blocks down |
| B | Back to the title from the scores | Turn the column's blocks up |
| UP | High score entry: the next letter | Drop the column |
| DOWN | High score entry: the letter before | Speed the column's fall (hold) |
| START | Skips the splash. Hold for 3 s to go back to the CHGame menu | Pause, and choose the music |

On the pause screen, LEFT and RIGHT turn the carousel of tapes, A puts the tape at the front in the player (and turns the music on if it was off), START or B plays on. On the title, choosing the sound icon steps through music and effects, music, effects, and none.

## Screen layout

The Pokitto's screen is 220 × 176 and CHGame's is 128 × 128. The board keeps its 6 × 15 cells, on an 8-pixel grid (11 on the Pokitto) with 7 × 7 blocks (8 × 8), so it fills the screen's height. The level and your score are on its left; the next column, the tape playing, the timer and the high score on its right. The pictures (the title, the labels, GAME OVER, HIGH SCORE, the tapes) are about 0.58 of their size. The menus' words and all the numbers are written in CHGame's 3 × 5 font (the Pokitto's were pictures and the C64 font). Every place is in [src/utils/Consts.h](src/utils/Consts.h), under `Layout`.

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes [src/images/Sprites.h](src/images/Sprites.h) and [Sprites.cpp](src/images/Sprites.cpp), plus `art/sheet.png` (every sprite, 4×) so you can check the result.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** the PNGs are indexed in the game's 15 colours, the Pokitto's `palettePico` (PICO-8's), with its 15 (peach, the Pokitto's "invisible" colour) as clear. Any other colour becomes the nearest of those. To pick them in an editor, use **`art/palette/StackShift.clr`** (the Mac colour picker: Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`) or `StackShift.ase` (Photoshop, Aseprite, Affinity, Pixelmator). `StackShift_Splash.*` hold the splash's colours. If you change `PAL` in `scripts/make_art.py`, run `python3 scripts/make_swatches.py` to remake them, and change `Palettes::Game` in [src/utils/Palettes.h](src/utils/Palettes.h) to match.
- **Splash screen:** the `Splash_*` images and the splash's animation are Regicide_CH's. They have their own palette, `SPLASH_PAL`.
- **Blocks:** `Green_*`, `Red_*` and `Yellow_*` are the four frames of each turning block, `*_Clear_*` the same marked for clearing, and `Rock_00` to `Rock_02` a rock from whole to broken.
- **One picture, several colours:** the game draws some pictures with their colours swapped, by the tables in [src/images/Images.cpp](src/images/Images.cpp):
  - the labels (`Easy`, `Hard`, `Timer`, `Score`, `HiScore`), the `Gauge` and the sound icons are greyed on the pause screen and in the menu;
  - `Wave_Top` and `Wave_Bot` are drawn navy and blue, then plum and red, green, and orange and yellow, every 500 points;
  - `Balloon_Sml`, `Balloon_Med` and `Balloon_Lrg` (the points floating up) are drawn green, and turned red, yellow or white;
  - the high scores' falling blocks are the `*_Clear_*` blocks greyed.

  Draw these in their first colours (the ones in the PNG); the others follow.
- **Sets:** the images the game picks by number, such as `Images::Symbols[][]` and `Images::Tapes[][]`, are listed in [src/images/Images.cpp](src/images/Images.cpp).

`scripts/convert_pokitto_art.py` made the first PNGs from the Pokitto originals. Pictures are shrunk: each new pixel takes the colour covering most of the old pixels under it. The 8 × 8 blocks lose the row and the column most like their neighbours (the same in every frame). The smallest icons (the gauge, the pause and play buttons, the arrows, the score highlight) are drawn in the script by hand. It never overwrites a PNG already in `art/` unless you name it or pass `--force`, so your edits are safe.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto streamed three music tracks and seven sampled effects from the SD card, so here:

- the three tapes are three melodies written for the buzzer (each repeats, as the originals did);
- the effects (the bloop of a column landing, the bubbles of a match, the pause chime, the fanfare of a cleared deck, the timer's climb) are short step tables shaped like the samples they replace.

They are all in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Changes from the Pokitto version

- **Rocks beside a row:** the checks for a rock to the left and to the right of a matched row had their columns swapped, so they looked one cell outside the board at either edge (and could change memory there), and missed rocks at the edges. They now look at the cells beside each marked block.
- **Clearing a column:** dropping the blocks above a cleared one read a cell above the board's top into the top row. The top row now becomes empty.
- **A column at row 13** read two cells below it, one past the board's bottom, before checking for the floor. It no longer does.
- **A hard drop onto a block right below** (UP, the column's foot at row 1) wrote above the board's top. The column now stops where it is.
- **A long column match** (ten or more of one colour) read past the end of the points table. It scores as nine.
- **Initials:** DOWN from a blank went to Y. It now goes to Z, as DOWN from A does.
- **The high scores** no longer show the game's last balloons floating over them, and B leaves them, as A does.
- **The particles** are fixed point (CHGame has no floating point unit) and at most 100 (200 there): the screen is about 0.6 of the Pokitto's, and so are their numbers, speeds and gravity.

## Building

Open `StackShift_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
```

This uses the board package's own compiler and settings. It writes `build/rev0/StackShift_CH.bin` and `build/rev1/StackShift_CH.bin`. A build uses about 38.7 KB of the 50.9 KB of flash (the art is 11.6 KB of it), and 14.2 KB of the 18.4 KB of RAM.

To pack both into `build/StackShift_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

The menu picture is [docs/cart.png](docs/cart.png). The package carries [LICENSE](LICENSE), the original's GPL-3.0.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library. An autopilot goes through the splash, the title, the scores, an Easy game (pausing, turning the tapes and choosing one) to its game over and a high score entry, a Hard game set up to break rocks and clear the deck, and a Timer game. It saves a frame of each screen and step to `scripts/host_test/shots/`, and stops on any undefined behaviour. `python3 scripts/make_cart.py` remakes `docs/cart.png` from those frames.
