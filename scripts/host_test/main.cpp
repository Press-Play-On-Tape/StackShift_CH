// Plays Stack Shift on this computer (not the board): an autopilot through
// the splash, the title, an Easy game (with a pause, turning the tapes and
// choosing one), its game over and high score entry, the scores table, a
// Hard game set up to break rocks and clear the deck, and a Timer game run
// out of time. It saves a frame of each screen and step to shots/*.ppm
// (run.sh), and stops on any undefined behaviour (UBSan), a sprite drawn
// wider than it is, or the clear colour drawn.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string>
#include <set>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#include "src/Game.h"
#undef private
#include "src/utils/Palettes.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0; bool audio::music_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }

Game game;
GameCookie cookie;

// --- the framebuffer --------------------------------------------------------------

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) {
    if (w <= 0 || h <= 0) return;
    gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c);
}
void gfx_line(int x0, int y0, int x1, int y1, uint8_t c) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
    for (;;) { gfx_pixel(x0, y0, c); if (x0 == x1 && y0 == y1) break; int e2 = 2 * err; if (e2 >= dy) { err += dy; x0 += sx; } if (e2 <= dx) { err += dx; y0 += sy; } }
}
void remapRect(int, int, int, int, const uint8_t *) {}
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flip) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int xx = (flip & SPR_FLIP_H) ? x + w - 1 - (col + i) : x + col + i;
                gfx_pixel(xx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}
int fx::isin(int a) { return (int)lround(sin(a * 2 * 3.14159265358979 / 256) * 256); }

// CHGame's 3 x 5 font (Draw.cpp).
static const uint8_t F35[][3] = {
    {0x00,0x17,0x00},{0x03,0x00,0x03},{0x1F,0x0A,0x1F},{0x12,0x1F,0x09},{0x19,0x04,0x13},{0x0A,0x15,0x1A},{0x00,0x03,0x00},{0x00,0x0E,0x11},
    {0x11,0x0E,0x00},{0x0A,0x04,0x0A},{0x04,0x0E,0x04},{0x20,0x10,0x00},{0x04,0x04,0x04},{0x00,0x10,0x00},{0x18,0x06,0x01},{0x1F,0x11,0x1F},
    {0x12,0x1F,0x10},{0x1D,0x15,0x17},{0x11,0x15,0x1F},{0x07,0x04,0x1F},{0x17,0x15,0x1D},{0x1F,0x15,0x1D},{0x01,0x01,0x1F},{0x1F,0x15,0x1F},
    {0x17,0x15,0x1F},{0x0A,0x00,0x00},{0x20,0x1A,0x00},{0x04,0x0A,0x11},{0x0A,0x0A,0x0A},{0x11,0x0A,0x04},{0x02,0x29,0x06},{0x00,0x00,0x00},
    {0x1F,0x05,0x1F},{0x1F,0x15,0x1B},{0x1F,0x11,0x11},{0x1F,0x11,0x0E},{0x1F,0x15,0x11},{0x1F,0x05,0x01},{0x1F,0x11,0x1D},{0x1F,0x04,0x1F},
    {0x00,0x1F,0x00},{0x10,0x10,0x1F},{0x1F,0x04,0x1B},{0x1F,0x10,0x10},{0x1F,0x06,0x1F},{0x1F,0x01,0x1F},{0x1F,0x11,0x1F},{0x1F,0x05,0x07},
    {0x1F,0x31,0x1F},{0x1F,0x05,0x1B},{0x17,0x15,0x1D},{0x01,0x1F,0x01},{0x1F,0x10,0x1F},{0x0F,0x10,0x0F},{0x1F,0x0C,0x1F},{0x1B,0x04,0x1B},
    {0x07,0x1C,0x07},{0x19,0x15,0x13},
};
int text35(int x, int y, const char *s, uint8_t c) {
    int x0 = x;
    for (; *s; s++) {
        char ch = *s;
        if (ch >= '!' && ch <= 'Z')
            for (int i = 0; i < 3; i++) for (int r = 0; r < 6; r++) if (F35[ch - '!'][i] >> r & 1) gfx_pixel(x + i, y + r, c);
        x += 4;
    }
    return x - x0;
}
const uint8_t *glyph35(char ch) { return ch >= '!' && ch <= 'Z' ? F35[ch - '!'] : nullptr; }
int text35Width(const char *s) { int w = 0; for (; *s; s++) w += 4; return w ? w - 1 : 0; }

static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

// --- the autopilot ------------------------------------------------------------------

// A Hard board with rocks beside a row two blocks short, a green column
// about to drop into it, and the rest empty: the match breaks rocks, and
// clearing it leaves the bottom row empty (the deck cleared).
static void setUpRocks(Game &g) {
    for (int c = 0; c < BOARD_WIDTH; c++) for (int r = 0; r < BOARD_HEIGHT; r++) { g.gameBoard[c][r] = BoardType::None; g.gameBoard_Frames[c][r] = 0; }
    // Bottom row: green except column 5, with rocks above columns 0 and 1 (1 hit left).
    for (int c = 0; c < 5; c++) g.gameBoard[c][14] = BoardType::Existing_Green;
    g.gameBoard[0][13] = BoardType::Existing_Rock; g.gameBoard_Frames[0][13] = 1;
    g.gameBoard[1][13] = BoardType::Existing_Rock; g.gameBoard_Frames[1][13] = 1;
    g.gameBoard[4][12] = BoardType::Existing_Rock; g.gameBoard_Frames[4][12] = 2;     // hit, not broken
    // The falling column: all green, in column 5.
    g.gameBoard[5][2] = BoardType::New_Green; g.gameBoard[5][1] = BoardType::New_Green; g.gameBoard[5][0] = BoardType::New_Green;
    g.launchBlocks[0] = g.launchBlocks[1] = BoardType::None;
    g.currentScore = 480;
}

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 60000;

    pal::init(Palettes::Splash);
    cookie.load();
    game.setup(&cookie);

    int stage = 0;           // 0 Easy, 1 Hard (rocks), 2 Timer, 3 done
    long since = 0, lastTap = -10; GameState last = GameState::SplashScreen;
    int landed = 0, paused = 0, maxScore = 0, decks = 0, games = 0;
    bool sawTable = false, enteredScore = false;
    uint8_t target = 0;

    for (long f = 0; f < frames && stage < 3; f++) {
        GameState s = game.gameState;
        if (s != last) { since = 0; last = s; } else since++;
        uint8_t tap = 0;
        auto press = [&](uint8_t b) { if (f - lastTap >= 2) { tap = b; lastTap = f; } };

        switch (s) {
            case GameState::SplashScreen:
                if (since == 30) shot("01_Splash");
                if (since >= 45) press(A_BUTTON);
                break;

            case GameState::Title: {
                uint8_t want = sawTable ? (uint8_t)stage : 3;
                if (since == 60) shot("02_Title");
                if (since == 61) shot("02_Title_b");
                if (since > 70 && since < 120 && game.titleCursor < 4) press(RIGHT_BUTTON);
                if (since == 125) shot("03_Title_Sound");
                if (since > 130 && game.titleCursor > want) press(LEFT_BUTTON);
                if (since > 130 && game.titleCursor == want && since > 140) press(A_BUTTON);
                break;
            }

            case GameState::Play: {
                if (game.level == Level::Hard && since == 1) { setUpRocks(game); }
                char n[48];
                if (since == 40) { snprintf(n, sizeof n, "1%d_Play_%d", stage, stage); shot(n); }
                if (stage == 1) {
                    if (since == 3) shot("11_Hard_Rocks_SetUp");
                    if (since == 8) press(UP_BUTTON);                       // drop into the gap: match
                    if (since == 12) shot("11_Hard_Rocks_Match");
                    if (since == 22) shot("11_Hard_Rocks_Cleared");
                    if (since == 40) shot("11_Hard_Deck_Stars");
                    if (since == 60) shot("11_Hard_Deck_Stars_2");
                }
                if (stage == 0 && since == 300 && paused == 0) { press(START_BUTTON); paused++; break; }
                if (stage == 0 && since == 900 && paused == 1) { press(START_BUTTON); paused++; break; }

                // Find the falling column, and take it to a target column.
                uint8_t col = NO_BLOCK_FOUND, row = NO_BLOCK_FOUND;
                game.findMovingPart(col, row);
                if (col == NO_BLOCK_FOUND) break;
                if (row == 0) target = (uint8_t)((f * 7 + landed * 3) % BOARD_WIDTH);
                if (stage == 1 && since < 80) break;
                if (col < target) press(RIGHT_BUTTON);
                else if (col > target) press(LEFT_BUTTON);
                else if (f % 23 == 0) press(A_BUTTON);
                else if (f % 31 == 0) press(B_BUTTON);
                else if (stage == 2) tap = DOWN_BUTTON;                    // timer: soft drop, held
                else if (row > 4 && f % 5 == 0) press(UP_BUTTON);
                break;
            }

            case GameState::Pause:
                if (paused == 1) {
                    if (since == 10) shot("20_Pause");
                    if (since == 14) press(RIGHT_BUTTON);
                    if (since == 26) shot("21_Pause_Turning");
                    if (since == 50) shot("22_Pause_Turned");
                    if (since == 56) press(A_BUTTON);
                    if (since == 66) shot("23_Pause_Upload");
                    if (since > 100) press(START_BUTTON);
                }
                else {
                    if (since == 10) shot("24_Pause_2");
                    if (since > 20) press(START_BUTTON);
                }
                break;

            case GameState::End: {
                char n[48]; snprintf(n, sizeof n, "3%d_Game_Over_%d", stage, stage);
                if (since == 10) shot(n);
                if (game.currentScore > maxScore) maxScore = game.currentScore;
                if (since > 20) press(A_BUTTON);
                break;
            }

            case GameState::HighScore: {
                uint8_t idx = cookie.getScoreIndex();
                if (idx != NO_SCORE) {
                    if (since == 4) shot("40_HighScore_Entry");
                    char &c = cookie.initials[(int)game.level][idx][game.cursor];
                    if (since > 6) {
                        uint8_t want = "SJH"[game.cursor] - 64;
                        if (c != want) press(UP_BUTTON);
                        else { if (game.cursor == 2 && since > 20) shot("41_HighScore_Typed"); press(A_BUTTON); }
                        enteredScore = true;
                    }
                }
                else {
                    if (since == 30) shot(sawTable ? "43_HighScore_Table_After" : "42_HighScore_Table");
                    if (since > 40) {
                        press(A_BUTTON);
                        if (!sawTable) sawTable = true; else { }
                        if (enteredScore || sawTable) { }
                    }
                }
                break;
            }
            default: break;
        }

        if (game.gameState == GameState::Play && game.clearDecks > (unsigned)decks) decks = game.clearDecks;

        chgame.now = tap;
        chgame.frameCount++;
        game.loop();
        cookie.flush();

        // The next stage starts once a game has ended and the table is left.
        if (s == GameState::End && game.gameState != GameState::End) games++;
        if (s == GameState::HighScore && game.gameState == GameState::Title) stage = games;
        if (game.gameState != s) since = -1, last = game.gameState;
    }

    printf("frame %u, state %d, stage %d. best score %d, %d decks cleared; %d effects, %d melodies, %d saves; music %s\n",
           chgame.frameCount, (int)game.gameState, stage, maxScore, decks, audio::sfxCount, audio::melodies, save::stores,
           audio::music_ ? "on" : "off");
    return stage < 3 ? 2 : 0;
}
