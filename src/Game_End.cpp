#include "Game.h"
#include "images/Images.h"

using namespace Layout;


void Game::resetGame() {

    if (this->currentScore > this->highScore) this->highScore = this->currentScore;
    this->currentScore = 0;
    this->lastScore = 0;
    this->timer = 99;
    this->timer_seq = 0;
    this->timer_counter = 16;
    this->clearDecks = 0;
    this->dropCount = 0;
    this->cycleCount = 0;

    for (uint8_t row = 0; row < BOARD_HEIGHT; row++) {
        for (uint8_t col = 0; col < BOARD_WIDTH; col++) {
            gameBoard[col][row] = BoardType::None;
            gameBoard_Frames[col][row] = 0;
        }
    }

    for (Particle &particle : this->particles) particle.setCounter(0);

    gameState = GameState::Play;

    this->launchBlocks[2] = this->getRandomBoardType(this->level, 0);
    this->launchBlocks[3] = this->getRandomBoardType(this->level, 0);
    this->launchBlocks[4] = this->getRandomBoardType(this->level, 0);

    this->launchBlocks_Frames[2] = rnd(4);
    this->launchBlocks_Frames[3] = rnd(4);
    this->launchBlocks_Frames[4] = rnd(4);

    launchNewColumn();

    this->gameSpeed = 28;
    this->scoringRowCount = 0;
    this->highScore = this->cookie->score[static_cast<uint8_t>(this->level)][0];

}


void Game::doGameEnd() {

    drawFrame();
    drawScore(false, false);
    drawBoard();

    PD::drawBitmap(GameOver_X, GameOver_Y, Images::GameOver);

    if (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B)) {
        this->gameState = GameState::HighScore_Init;
        cookie->setLastScore(this->level, this->currentScore);
    }

}
