#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images).

    python3 scripts/convert_pokitto_art.py [--force] [Name ...]

The Pokitto drew on 220 x 176; CHGame has 128 x 128. Each image is either
kept as it was (small icons), shrunk (pictures: each new pixel takes the
colour that covers most of the old pixels under it), or, for the 8 x 8
blocks, cut to 7 x 7 by taking out the row and the column that repeat their
neighbours most (the same ones in every frame of a block, so it does not
wobble as it turns).

It reads the Pokitto's .h files (exact palette indices; 15 is clear in both)
and writes indexed PNGs in the game's palette (scripts/make_art.py's PAL).

A PNG already in art/ is left alone, so your edits are safe, unless you
name it or pass --force. Then run python3 scripts/make_art.py.
"""
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

sys.path.insert(0, str(ROOT / "scripts"))
from make_art import PAL, CLEAR  # noqa: E402

KEEP, SCALE, SHRINK, HAND = "keep", "scale", "shrink", "hand"

# Colours that are thin in the pictures (outlines, the letters' shadows and
# strokes) count for more when shrinking, so they survive it.
INK = {0: 1.3, 1: 1.3, 2: 1.2, 7: 1.25, 13: 1.4}

BLOCKS = {
    "Green": [f"Green_{i:02d}" for i in range(4)],
    "Red": [f"Red_{i:02d}" for i in range(4)],
    "Yellow": [f"Yellow_{i:02d}" for i in range(4)],
    "Green_Clear": [f"Green_Clear_{i:02d}" for i in range(4)],
    "Red_Clear": [f"Red_Clear_{i:02d}" for i in range(4)],
    "Yellow_Clear": [f"Yellow_Clear_{i:02d}" for i in range(4)],
    "Rock": [f"Rock_{i:02d}" for i in range(3)],
}

# name: (how, ...). SCALE: new w, h[, the Pokitto image]. HAND: drawn here,
# for icons too small to shrink (rows of palette indices in hex, "." clear).
# A name maps to the Pokitto image of the same name unless given.
SPECS = {
    # The blocks: 8 x 8 on an 11-pixel grid there, 7 x 7 on an 8-pixel grid here.
    **{n: (SHRINK, set_) for set_, names in BLOCKS.items() for n in names},

    # Title screen: 0.58 of the Pokitto's.
    "Title":            (SCALE, 128, 53),
    **{f"Title_{i:02d}": (SCALE, 19, 53) for i in range(4)},
    **{f"Sound_{k}": (KEEP, f"Sound_{k}_White") for k in ("Both", "Music", "SFX", "None")},

    # Play screen: the labels (their grey copies are remaps, src/images/Images.cpp).
    "Easy":             (SCALE, 20, 20),
    "Hard":             (SCALE, 20, 20),
    "Timer":            (SCALE, 25, 20),
    "Score":            (SCALE, 24, 20),
    "HiScore":          (SCALE, 35, 20),
    "Gauge":            (HAND, [".6" + "7" * 30,
                                "7e" + "8" * 30,
                                "7" + "e" * 31,
                                "d6" + "7" * 30,
                                "." + "d" * 31]),
    "Gauge_End":        (HAND, ["6.", "77", "77", "6d", "d."]),       # drawn after the bar's black

    # The waves, top and bottom (their other colours are remaps).
    "Wave_Top":         (SCALE, 118, 19, "Wave_Top_00"),
    "Wave_Bot":         (SCALE, 118, 16, "Wave_Bot_00"),

    # The tapes: the one playing (top right) and the pause screen's carousel.
    **{f"{c}Tape_{i:02d}": (SCALE, 32, 21) for c in ("Green", "Red", "Blue") for i in range(3)},
    **{f"{c}Tape_Shadow": (SCALE, 34, 23) for c in ("Green", "Red", "Blue")},
    "ArrowLeft":        (HAND, ["...7", "..77", ".777", "7777", ".d77", "..d7", "...d"]),
    "ArrowRight":       (HAND, ["7...", "77..", "777.", "7777", "77d.", "7d..", "d..."]),

    # Score balloons (green: the others are remaps) and the stars of a cleared deck.
    "Balloon_Sml":      (SCALE, 11, 9, "Score_Balloon_Sml_Green"),
    "Balloon_Med":      (SCALE, 15, 9, "Score_Balloon_Med_Green"),
    "Balloon_Lrg":      (SCALE, 19, 9, "Score_Balloon_Lrg_Green"),
    "ClearStar":        (SCALE, 12, 11, "Score_Balloon_ClearStar"),

    # Game over and the high scores.
    "GameOver":         (SCALE, 102, 41),
    "HighScore":        (SCALE, 98, 40),
    "HS_Highlight":     (HAND, ["000", "070", "766", "060", "000"]),
}


def read_h(name):
    """A Pokitto image (w, h, then 4 bpp rows, high nibble first) as rows of palette indices."""
    hits = list(SRC.rglob(f"{name}.h"))
    if not hits:
        sys.exit(f"no {name}.h under {SRC.relative_to(ROOT)}")
    text = hits[0].read_text()
    body = text[text.index("{") + 1:text.rindex("}")]
    nums = [int(v, 0) for v in re.findall(r"0x[0-9a-fA-F]+|\d+", body)]
    w, h, data = nums[0], nums[1], nums[2:]
    stride = (w + 1) // 2
    return [[(data[y * stride + x // 2] >> 4) if x % 2 == 0 else data[y * stride + x // 2] & 15
             for x in range(w)] for y in range(h)]


def scale(px, nw, nh):
    """Each new pixel: the colour covering most of the source area under it."""
    h, w = len(px), len(px[0])
    sx, sy = w / nw, h / nh
    out = []
    for j in range(nh):
        y0, y1 = j * sy, (j + 1) * sy
        row = []
        for i in range(nw):
            x0, x1 = i * sx, (i + 1) * sx
            weight = {}
            for yy in range(int(y0), min(h, int(y1 + 0.999))):
                wy = min(y1, yy + 1) - max(y0, yy)
                if wy <= 0:
                    continue
                for xx in range(int(x0), min(w, int(x1 + 0.999))):
                    wx = min(x1, xx + 1) - max(x0, xx)
                    if wx <= 0:
                        continue
                    c = px[yy][xx]
                    weight[c] = weight.get(c, 0) + wx * wy * INK.get(c, 1.0)
            row.append(max(weight, key=lambda c: (weight[c], c != CLEAR)))
        out.append(row)
    return out


def shrink_choice(frames):
    """The row and the column to take out of a set of 8 x 8 frames: the ones most
    like their neighbours, over every frame, the middle first on a tie."""
    def cost_row(i):
        return sum(sum(a != b for a, b in zip(f[i], f[i - 1 if i > 3 else i + 1])) for f in frames)

    def cost_col(i):
        j = i - 1 if i > 3 else i + 1
        return sum(sum(r[i] != r[j] for r in f) for f in frames)

    order = (4, 3, 5, 2, 6, 1, 7, 0)
    return min(order, key=cost_row), min(order, key=cost_col)


_choices = {}


def shrink(name, set_):
    if set_ not in _choices:
        _choices[set_] = shrink_choice([read_h(n) for n in BLOCKS[set_]])
    r, c = _choices[set_]
    px = read_h(name)
    return [[v for x, v in enumerate(row) if x != c] for y, row in enumerate(px) if y != r]


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = [c for p in PAL for c in p]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.info["transparency"] = CLEAR
    im.save(ART / f"{name}.png", transparency=CLEAR)


def convert(name, spec):
    how = spec[0]
    if how == KEEP:
        return read_h(spec[1] if len(spec) > 1 else name)
    if how == HAND:
        return [[CLEAR if ch == "." else int(ch, 16) for ch in row] for row in spec[1]]
    if how == SHRINK:
        return shrink(name, spec[1])
    if how == SCALE:
        return scale(read_h(spec[3] if len(spec) > 3 else name), spec[1], spec[2])
    raise ValueError(how)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    force = "--force" in sys.argv
    names = args or list(SPECS)
    ART.mkdir(exist_ok=True)
    made = kept = 0
    for name in names:
        if name not in SPECS:
            sys.exit(f"{name}: not one of the converted images")
        if (ART / f"{name}.png").exists() and not (force or args):
            kept += 1
            continue
        save(name, convert(name, SPECS[name]))
        made += 1
    print(f"{made} written, {kept} already in art/ (kept)")


if __name__ == "__main__":
    main()
