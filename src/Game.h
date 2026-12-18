#pragma once

#include "platform/CHGamePlatform.h"
#include "utils/Consts.h"
#include "utils/GameCookie.h"
#include "entities/Particle.h"


class Game {

    private:

        BoardType gameBoard[BOARD_WIDTH][BOARD_HEIGHT];
        uint8_t scoreGameBoard[Layout::HS_Cols][Layout::HS_Rows];
        uint8_t gameBoard_Frames[BOARD_WIDTH][BOARD_HEIGHT];
        BoardType launchBlocks[5];
        uint8_t launchBlocks_Frames[5];
        Shake shake;
        SplashScreenVariables splashScreenVariables;
        GameState gameState = GameState::SplashScreen;
        Level level = Level::Hard;

        uint8_t gameSpeed = 28;
        uint8_t cycleCount;

        uint8_t dropCol;
        uint8_t dropRow;
        uint8_t dropRowSearch;
        uint8_t dropCount;
        uint8_t cursor;
        uint8_t titleCursor;

        uint16_t currentScore = 0;
        uint16_t highScore = 0;
        uint16_t lastScore = 0;

        uint8_t scoringRowCount;

        Particle particles[PARTICLE_MAX];
        GameCookie *cookie;

        uint8_t timer = 99;
        uint8_t timer_seq = 0;
        uint8_t timer_counter = 16;
        uint8_t clearDecks = 0;

        // The waves' scroll on the play screen.
        int16_t xPos_Top = 0;
        int16_t xPos_Bot = 0;

        // The pause screen's carousel of tapes, and the tape flying to the player.
        int16_t xCass = 0;
        int16_t yCass = 0;
        bool uploading = false;
        int8_t pathIdx[3];
        int8_t pathDir = 0;
        uint8_t pathCounter = 0;


    public:

        void setup(GameCookie *cookie);
        void loop();

    private:


        // Game state handlers ..

        void doSplashScreen();
        void doTitle();
        void doGameEnd();
        void doHighScore_Init();
        void doHighScore();
        void doPause_Init();
        void doPause();


        // Game play ..

        uint8_t launchNewColumn(); // Returns col number
        void resetGame();
        void renderParticles();
        void partStopped(uint8_t col, uint8_t row);
        void boardCycle();
        void partLanded(uint8_t col);
        void launchParticles(uint8_t col, uint8_t row, ExplosionSize explosionSize);
        void launchPointsParticles(uint16_t points, Color color, uint8_t delay);
        void launchHighScoreParticles();
        void launchClearParticles(uint16_t points, Color color, uint8_t delay);
        void moveDown();
        bool moveCycle(); // Skip boardCycle
        bool markScoringRows();
        uint8_t getFrameNumber(BoardType boardType);
        void moveBoardDown(uint8_t col, uint8_t row, bool convertToExisting);
        void rotateColumnDown();
        void rotateColumnUp();
        void clearMarkedBlocks();
        void damageRock(uint8_t col, uint8_t row, Color color, uint8_t &scoreCount);


        // Render game, etc ..

        void drawScore(bool renderHeadings, bool grey);
        void drawFrame();
        void drawBoard();
        void drawNextColumn();
        void drawDropped();
        void drawTrack();
        void draw_waves();


        // Sound ..

        void initSound();
        void playTheme(uint8_t trackNumber);
        void playSoundEffect(SoundTheme theme);


        // Utilities ..

        void findMovingPart(uint8_t &col, uint8_t &row);
        bool isExistingPart(uint8_t col, uint8_t row);
        bool isExistingPart(BoardType boardType);
        bool isNewPart(uint8_t col, uint8_t row);
        bool isNewPart(BoardType boardType);
        bool isMarkedPart(uint8_t col, uint8_t row);
        bool isMarkedPart(BoardType boardType);
        bool isRockPart(uint8_t col, uint8_t row);
        bool isRockPart(BoardType boardType);
        BoardType convertNewToExisting(BoardType boardType);
        BoardType convertToMarkedBlock(BoardType boardType);
        BoardType convertAnyToExisting(BoardType boardType);
        Color getColor(BoardType boardType);
        BoardType getRandomBoardType(Level level, uint8_t rock);

};
