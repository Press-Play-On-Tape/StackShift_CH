#include "Game.h"
#include "images/Images.h"
#include "utils/Utils.h"

const uint16_t boardRowWins[10][7] = {
1, 1, 1, 1, 1, 1, 250,      // 0

1, 1, 1, 1, 1, 0, 100,      // 1
0, 1, 1, 1, 1, 1, 100,      // 2

1, 1, 1, 1, 0, 0, 50,       // 3
0, 1, 1, 1, 1, 0, 50,       // 4
0, 0, 1, 1, 1, 1, 50,       // 5

1, 1, 1, 0, 0, 0, 25,       // 6
0, 1, 1, 1, 0, 0, 25,       // 7
0, 0, 1, 1, 1, 0, 25,       // 8
0, 0, 0, 1, 1, 1, 25,       // 9

};

const uint16_t boardColWins[10] = {
    0,
    0,
    25,
    50,
    100,
    250,
    500,
    1000,
    2000,
    4000,
};

uint8_t Game::launchNewColumn() {

    this->launchBlocks[1] = this->launchBlocks[4];
    this->launchBlocks[0] = this->launchBlocks[3];

    this->launchBlocks_Frames[1] = this->launchBlocks_Frames[4];
    this->launchBlocks_Frames[0] = this->launchBlocks_Frames[3];

    uint8_t launchCol = rnd(2, 4);
    gameBoard[launchCol][0] = this->launchBlocks[2];
    gameBoard_Frames[launchCol][0] = this->launchBlocks_Frames[2];

    while (true) {

        switch (currentScore) {

            case 0 ... 100:
                this->launchBlocks[2] = this->getRandomBoardType(this->level, 0);
                this->launchBlocks[3] = this->getRandomBoardType(this->level, 0);
                this->launchBlocks[4] = this->getRandomBoardType(this->level, 0);
                break;

            case 101 ... 800:
                this->launchBlocks[2] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_LOW_EASY : ROCK_FREQ_LOW_HARD);
                this->launchBlocks[3] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_LOW_EASY : ROCK_FREQ_LOW_HARD);
                this->launchBlocks[4] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_LOW_EASY : ROCK_FREQ_LOW_HARD);
                break;

            case 801 ... 1600:
                this->launchBlocks[2] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_MED_EASY : ROCK_FREQ_MED_HARD);
                this->launchBlocks[3] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_MED_EASY : ROCK_FREQ_MED_HARD);
                this->launchBlocks[4] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_MED_EASY : ROCK_FREQ_MED_HARD);
                break;

            default:
                this->launchBlocks[2] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_HIGH_EASY : ROCK_FREQ_HIGH_HARD);
                this->launchBlocks[3] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_HIGH_EASY : ROCK_FREQ_HIGH_HARD);
                this->launchBlocks[4] = this->getRandomBoardType(this->level, this->level == Level::Easy ? ROCK_FREQ_HIGH_EASY : ROCK_FREQ_HIGH_HARD);
                break;

        }

        if (this->level == Level::Easy ||
           (this->launchBlocks[2] != this->launchBlocks[3] || this->launchBlocks[2] != this->launchBlocks[4] || this->launchBlocks[3] != launchBlocks[4])) {

            break;

        }

    }

    this->launchBlocks_Frames[2] = (this->launchBlocks[2] == BoardType::New_Rock ? 2 : rnd(4));
    this->launchBlocks_Frames[3] = (this->launchBlocks[3] == BoardType::New_Rock ? 2 : rnd(4));
    this->launchBlocks_Frames[4] = (this->launchBlocks[4] == BoardType::New_Rock ? 2 : rnd(4));

    return launchCol;

}

void Game::boardCycle() {

    uint8_t col = NO_BLOCK_FOUND;
    uint8_t row = NO_BLOCK_FOUND;
    
    findMovingPart(col, row);

    if (col != NO_BLOCK_FOUND && row != NO_BLOCK_FOUND) {        

        // About to land on something? (Not at row 13: the Pokitto read below the board there.)

        if (row + 2 < BOARD_HEIGHT && this->isExistingPart(col, row + 2)) {

            if (this->isExistingPart(col, row + 1)) {                  // it's extra on top of something ... it got snuck in at the last minute

                this->gameBoard[col][row] = this->convertNewToExisting(gameBoard[col][row]);
                this->moveBoardDown(col, row, true);
                this->partStopped(col, row);
            } 
            else {

                this->gameBoard[col][row + 1] = this->convertNewToExisting(gameBoard[col][row]);
                this->gameBoard_Frames[col][row + 1] = gameBoard_Frames[col][row];
                this->moveBoardDown(col, row, true);
                this->partStopped(col, row + 1);

            }
            return;

        }
        else { // not on top of something

            if (row == BOARD_HEIGHT - 2) {                       // about to be on the ground

                if (this->isExistingPart(col, row + 1)) {                // it's extra on top of something ... it got snuck in at the last minute

                    this->gameBoard[col][row] = this->convertNewToExisting(gameBoard[col][row]);
                    this->partStopped(col, row);
                } 
                else {

                    this->gameBoard[col][row + 1] = this->convertNewToExisting(gameBoard[col][row]);
                    this->gameBoard_Frames[col][row + 1] = gameBoard_Frames[col][row];
                    this->moveBoardDown(col, row, true);
                    this->partLanded(col);
                }
                
                return;
            
            } 
            else {

                this->gameBoard[col][row + 1] = gameBoard[col][row];
                this->gameBoard_Frames[col][row + 1] = gameBoard_Frames[col][row];
                this->moveBoardDown(col, row, false);

            }

            return;

        }

    }

}

void Game::moveBoardDown(uint8_t col, uint8_t row, bool convertToExisting) {

    if (!convertToExisting) {

        switch (row) {

            case 0:
                this->gameBoard[col][row] = this->launchBlocks[0];
                this->gameBoard_Frames[col][row] = this->launchBlocks_Frames[0];
                this->launchBlocks[0] = this->launchBlocks[1];
                this->launchBlocks_Frames[0] = this->launchBlocks_Frames[1];
                this->launchBlocks[1] = BoardType::None;
                this->launchBlocks_Frames[1] = 0;
                break;

            case 1:
                this->gameBoard[col][row] = this->gameBoard[col][row - 1];
                this->gameBoard_Frames[col][row] = this->gameBoard_Frames[col][row - 1];
                this->gameBoard[col][row - 1] = this->launchBlocks[0];
                this->gameBoard_Frames[col][row - 1] = this->launchBlocks_Frames[0];
                this->launchBlocks[0] = BoardType::None;
                this->launchBlocks_Frames[0] = 0;
                break;

            default:
                this->gameBoard[col][row] = this->gameBoard[col][row - 1];
                this->gameBoard_Frames[col][row] = this->gameBoard_Frames[col][row - 1];
                this->gameBoard[col][row - 1] = this->gameBoard[col][row - 2];
                this->gameBoard_Frames[col][row - 1] = this->gameBoard_Frames[col][row - 2];
                this->gameBoard[col][row - 2] = BoardType::None;
                this->gameBoard_Frames[col][row - 2] = 0;
                break;

        }

    }
    else {

        switch (row) {

            case 0:
                this->gameBoard[col][row] = this->convertNewToExisting(launchBlocks[0]);
                this->gameBoard_Frames[col][row] = this->launchBlocks_Frames[0];
                this->launchBlocks[0] = this->convertNewToExisting(this->launchBlocks[1]);
                this->launchBlocks_Frames[0] = this->launchBlocks_Frames[1];
                this->launchBlocks[1] = BoardType::None;
                this->launchBlocks_Frames[1] = 0;
                break;

            case 1:
                this->gameBoard[col][row] = this->convertNewToExisting(gameBoard[col][row - 1]);
                this->gameBoard_Frames[col][row] = this->gameBoard_Frames[col][row - 1];
                this->gameBoard[col][row - 1] = this->convertNewToExisting(launchBlocks[0]);
                this->gameBoard_Frames[col][row - 1] = this->launchBlocks_Frames[0];
                this->launchBlocks[0] = BoardType::None;
                this->launchBlocks_Frames[0] = 0;
                break;

            default:
                this->gameBoard[col][row] = this->convertNewToExisting(gameBoard[col][row - 1]);
                this->gameBoard_Frames[col][row] = this->gameBoard_Frames[col][row - 1];
                this->gameBoard[col][row - 1] = this->convertNewToExisting(gameBoard[col][row - 2]);
                this->gameBoard_Frames[col][row - 1] = this->gameBoard_Frames[col][row - 2];
                this->gameBoard[col][row - 2] = BoardType::None;
                this->gameBoard_Frames[col][row - 2] = 0;
                break;

        }

    }

}

void Game::partStopped(uint8_t col, uint8_t row) {

    bool scoringRowFound = markScoringRows();
    
    if (!scoringRowFound) {

        launchParticles(col, row, ExplosionSize::Small);
        launchPointsParticles(BOARD_HEIGHT - row, this->getColor(this->gameBoard[col][row]), 0);

        this->scoringRowCount = SCORING_ROW_COUNT_PART_STOPPED;

        this->playSoundEffect(SoundTheme::Bubble_Short);

    }
    else {

        this->scoringRowCount = SCORING_ROW_COUNT_SCORING_COMBO;

    }

}

void Game::partLanded(uint8_t col) {

    bool scoringRowFound = markScoringRows();
    
    if (!scoringRowFound) {

        launchParticles(col, BOARD_HEIGHT - 1, ExplosionSize::Medium);
        launchPointsParticles(1, this->getColor(this->gameBoard[col][BOARD_HEIGHT - 1]), 0);
        this->scoringRowCount = SCORING_ROW_COUNT_PART_STOPPED;

        this->playSoundEffect(SoundTheme::Bubble_Short);

    }
    else {

        this->scoringRowCount = SCORING_ROW_COUNT_SCORING_COMBO;

    }

}

bool Game::markScoringRows() {

    bool scoringRowFound = false;

    uint8_t scoreCount = 0;

    for (uint8_t row = BOARD_HEIGHT - 1; row > 0; row--) {
        
        if (gameBoard[0][row] == BoardType::None && gameBoard[1][row] == BoardType::None && gameBoard[2][row] == BoardType::None && gameBoard[3][row] == BoardType::None && gameBoard[4][row] == BoardType::None && gameBoard[5][row] == BoardType::None) {
        
        // Skip
        
        }
        else {
            
            for (uint8_t bw = 0; bw < 10; bw ++) {
            
                uint8_t matchCount = 0;
                uint8_t firstMatchCol = NO_BLOCK_FOUND;
                bool match = true;
                BoardType matches[4] = { BoardType::None, BoardType::None, BoardType::None, BoardType::None };
                
                for (uint8_t col = 0; col < BOARD_WIDTH; col++) {
                
                    switch (boardRowWins[bw][col]) {
                    
                        case 0:
                            break;
                        
                        default:
                        
                            if (matches[boardRowWins[bw][col]] == BoardType::None) {

                                if (gameBoard[col][row] != BoardType::None && (this->level == Level::Easy || !this->isRockPart(gameBoard[col][row]))) {

                                    if (firstMatchCol == NO_BLOCK_FOUND) {
                                        firstMatchCol = col;
                                    }

                                    matches[boardRowWins[bw][col]] = gameBoard[col][row];
                                    matchCount++;

                                }
                                else {
                                    match = false;
                                }

                            }
                            else if (matches[boardRowWins[bw][col]] != gameBoard[col][row]) {

                                match = false;

                            }
                            break;

                    }
                    
                    if (!match) break;
                
                }
                
                uint8_t matchesFound = 0;
                for (uint8_t y = 1; y < 4; y++) {
                    if (matches[y] != BoardType::None) matchesFound++;
                }
            
                if (match && matchCount > 0 && matchesFound == matchCount) {

                    // Mark row for clearing ..

                    for (uint8_t col = 0; col < BOARD_WIDTH; col++) {

                        if (boardRowWins[bw][col] != 0 && this->isExistingPart(gameBoard[col][row])) {

                            gameBoard[col][row] = convertToMarkedBlock(gameBoard[col][row]);
                            
                        }

                    }

                    // Are any of the surrounding cells, rocks? Each is hit once for
                    // each marked block beside it. (The Pokitto's checks to the
                    // left and right had their columns swapped round, and so looked
                    // outside the board at either edge.)

                    for (uint8_t col = 0; col < BOARD_WIDTH; col++) {

                        if (!this->isMarkedPart(gameBoard[col][row])) continue;

                        if (row > 0)                    this->damageRock(col, row - 1, Color::White, scoreCount);   // above
                        if (row < BOARD_HEIGHT - 1)     this->damageRock(col, row + 1, Color::White, scoreCount);   // below

                    }

                    for (uint8_t col = 1; col < BOARD_WIDTH; col++) {

                        if (this->isMarkedPart(gameBoard[col][row])) this->damageRock(col - 1, row, Color::White, scoreCount);   // left

                    }

                    for (uint8_t col = 0; col < BOARD_WIDTH - 1; col++) {

                        if (this->isMarkedPart(gameBoard[col][row])) this->damageRock(col + 1, row, Color::White, scoreCount);   // right

                    }


                    launchPointsParticles(boardRowWins[bw][6], this->getColor(this->gameBoard[firstMatchCol][row]), scoreCount++);
                    launchParticles(firstMatchCol, row, ExplosionSize::Large);

                    scoringRowFound = true;

                    break;
                }
            
            }
        
        }
    
    }

    // Look for columns ..

    for (uint8_t row = BOARD_HEIGHT - 1; row > 2; row--) {

        for (int col = 0; col < BOARD_WIDTH; col++) { 

            uint8_t matches= 0;
            BoardType toMatch = this->convertAnyToExisting(this->gameBoard[col][row]);

            if (this->isExistingPart(toMatch) && !this->isRockPart(toMatch)) {

                for (int8_t row2 = row - 1; row2 >= 0; row2--) {

                    if (this->convertAnyToExisting(this->gameBoard[col][row2]) == toMatch) {

                        matches++;

                    }
                    else {

                        break;

                    }

                }

                if (matches >= 2) {

                    scoringRowFound = true;
                    launchPointsParticles(boardColWins[matches < 9 ? matches : 9], this->getColor(this->gameBoard[col][row]), scoreCount++);
                    launchParticles(col, row, ExplosionSize::Large);

                    for (uint8_t row2 = 0; row2 <= matches; row2++) {

                        this->gameBoard[col][row - row2] = this->convertToMarkedBlock(this->gameBoard[col][row - row2]);

                    }

                    // Check for rocks: either side of the run, above it and below it ..

                    for (uint8_t row2 = 0; row2 <= matches; row2++) {

                        if (!this->isMarkedPart(gameBoard[col][row - row2])) continue;

                        if (col > 0)                    this->damageRock(col - 1, row - row2, Color::White, scoreCount);
                        if (col < BOARD_WIDTH - 1)      this->damageRock(col + 1, row - row2, Color::White, scoreCount);

                    }

                    if (row - matches > 0 && this->isMarkedPart(gameBoard[col][row - matches])) {

                        this->damageRock(col, row - matches - 1, Color::White, scoreCount);

                    }

                    if (row < BOARD_HEIGHT - 1 && this->isMarkedPart(gameBoard[col][row])) {

                        this->damageRock(col, row + 1, Color::White, scoreCount);

                    }

                    break;

                }

            }

        }

        if (scoringRowFound) break;

    }

    switch (scoreCount) {

        case 1:
            this->playSoundEffect(SoundTheme::Bubble_Med);
            break;

        case 2:
            this->playSoundEffect(SoundTheme::Bubble_Med2);
            break;

        default:
            this->playSoundEffect(SoundTheme::Bubble_Med);
            break;
            
    }

    return scoringRowFound;

}

// ------------------------------------------------------------
//  A rock beside a match is hit: on its last hit it is marked for
//  clearing, and scores.
//
void Game::damageRock(uint8_t col, uint8_t row, Color color, uint8_t &scoreCount) {

    if (this->gameBoard[col][row] != BoardType::Existing_Rock) return;

    --this->gameBoard_Frames[col][row];

    if (this->gameBoard_Frames[col][row] == 0) {

        this->gameBoard[col][row] = BoardType::Marked_Rock;
        launchPointsParticles(ROCK_POINTS, color, scoreCount++);

    }

}

void Game::clearMarkedBlocks() {

    for (int8_t row = BOARD_HEIGHT - 1; row >= 0; row--) {

        bool repeatRow = false;

        for (uint8_t col = 0; col < BOARD_WIDTH; col++) {

            if (isMarkedPart(col, row)) {

                // Drop the column above it by one. (The Pokitto's read a cell
                // above the top row, outside the board, into the top row.)

                for (int8_t row2 = row; row2 > 0; row2--) {

                    gameBoard[col][row2] = gameBoard[col][row2 - 1];
                    gameBoard_Frames[col][row2] = gameBoard_Frames[col][row2 - 1];
                    if (isMarkedPart(gameBoard[col][row2])) repeatRow = true;

                }

                gameBoard[col][0] = BoardType::None;
                gameBoard_Frames[col][0] = 0;

            }

        }

        if (repeatRow) row++;

    }

    // Clear the deck>

    if (this->currentScore > 25) {//SJH

        for (uint8_t col = 0; col < BOARD_WIDTH; col++) {

            if (gameBoard[col][BOARD_HEIGHT - 1] != BoardType::None) return;

        }

    }
    else {

        return;  

    }

    launchClearParticles(500, Color::White, 0);
    this->playSoundEffect(SoundTheme::Awesome);
    this->clearDecks++;

}

void Game::moveDown() {
    
    for (int row = BOARD_HEIGHT - 1; row > 0; row--) {

        for (int col = 0; col < BOARD_WIDTH; col++) {

            if (isNewPart(col, row)) {

                dropCol = col;
                dropRow = row;

                for (int rowSearch = row; rowSearch < BOARD_HEIGHT; rowSearch++) {

                    if (isExistingPart(col, rowSearch)) {

                        switch (row) {

                            case 0:

                                switch (rowSearch) {

                                    case 2:

                                        gameBoard[col][rowSearch - 1]           = this->convertNewToExisting(gameBoard[col][row]);
                                        gameBoard_Frames[col][rowSearch - 1]    = this->gameBoard_Frames[col][row];
                                        gameBoard[col][rowSearch - 2]           = this->convertNewToExisting(this->launchBlocks[0]);
                                        gameBoard_Frames[col][rowSearch - 2]    = this->launchBlocks_Frames[0];
                                        this->launchBlocks[0]                   = this->convertNewToExisting(this->launchBlocks[1]);
                                        this->launchBlocks_Frames[0]            = this->launchBlocks_Frames[1];
                                        this->launchBlocks[1]                   = BoardType::None;

                                        break;

                                    default:

                                        gameBoard[col][rowSearch - 1]           = this->convertNewToExisting(gameBoard[col][row]);
                                        gameBoard_Frames[col][rowSearch - 1]    = this->gameBoard_Frames[col][row];
                                        gameBoard[col][rowSearch - 2]           = this->convertNewToExisting(this->launchBlocks[0]);
                                        gameBoard_Frames[col][rowSearch - 2]    = this->launchBlocks_Frames[0];
                                        gameBoard[col][rowSearch - 3]           = this->convertNewToExisting(this->launchBlocks[1]);
                                        gameBoard_Frames[col][rowSearch - 3]    = this->launchBlocks_Frames[1];

                                        if (rowSearch >= 4) gameBoard[col][row] = BoardType::None;
                                        this->launchBlocks[0] = BoardType::None;
                                        this->launchBlocks[1] = BoardType::None;

                                        break;

                                }

                                break;

                            case 1:

                                switch (rowSearch) {

                                    case 2:

                                        // Already resting on the block below (the Pokitto's code
                                        // wrote above the board's top here): it stops where it is.

                                        gameBoard[col][1]                       = this->convertNewToExisting(gameBoard[col][1]);
                                        gameBoard[col][0]                       = this->convertNewToExisting(gameBoard[col][0]);
                                        this->launchBlocks[0]                   = BoardType::None;
                                        this->launchBlocks[1]                   = BoardType::None;

                                        break;

                                    case 3:

                                        gameBoard[col][rowSearch - 1]           = this->convertNewToExisting(gameBoard[col][row]);
                                        gameBoard_Frames[col][rowSearch - 1]    = this->gameBoard_Frames[col][row];
                                        gameBoard[col][rowSearch - 2]           = this->convertNewToExisting(gameBoard[col][row - 1]);
                                        gameBoard_Frames[col][rowSearch - 2]    = this->gameBoard_Frames[col][row - 1];
                                        gameBoard[col][rowSearch - 3]           = this->convertNewToExisting(this->launchBlocks[0]);
                                        gameBoard_Frames[col][rowSearch - 3]    = this->launchBlocks_Frames[0];
                                        this->launchBlocks[0]                   = BoardType::None;
                                        this->launchBlocks[1]                   = BoardType::None;

                                        break;

                                    default:

                                        gameBoard[col][rowSearch - 1]           = this->convertNewToExisting(gameBoard[col][row]);
                                        gameBoard_Frames[col][rowSearch - 1]    = this->gameBoard_Frames[col][row];
                                        gameBoard[col][rowSearch - 2]           = this->convertNewToExisting(gameBoard[col][row - 1]);
                                        gameBoard_Frames[col][rowSearch - 2]    = this->gameBoard_Frames[col][row - 1];
                                        gameBoard[col][rowSearch - 3]           = this->convertNewToExisting(this->launchBlocks[0]);
                                        gameBoard_Frames[col][rowSearch - 3]    = this->launchBlocks_Frames[0];
                                        this->launchBlocks[0]                   = BoardType::None;
                                        if (rowSearch - row >= 3)               gameBoard[col][row - 1] = BoardType::None;
                                        if (rowSearch - row >= 4)               gameBoard[col][row] = BoardType::None;

                                        break;

                                }

                                break;

                            default:

                                gameBoard[col][rowSearch - 1]           = this->convertNewToExisting(gameBoard[col][row]);
                                gameBoard_Frames[col][rowSearch - 1]    = this->gameBoard_Frames[col][row];
                                gameBoard[col][rowSearch - 2]           = this->convertNewToExisting(gameBoard[col][row - 1]);
                                gameBoard_Frames[col][rowSearch - 2]    = this->gameBoard_Frames[col][row - 1];
                                gameBoard[col][rowSearch - 3]           = this->convertNewToExisting(gameBoard[col][row - 2]);
                                gameBoard_Frames[col][rowSearch - 3]    = this->gameBoard_Frames[col][row - 2];
                                if (rowSearch - row >= 2)               gameBoard[col][row - 2] = BoardType::None;
                                if (rowSearch - row >= 3)               gameBoard[col][row - 1] = BoardType::None;
                                if (rowSearch - row >= 4)               gameBoard[col][row] = BoardType::None;

                                break;
                        }

                        dropRowSearch = rowSearch;
                        dropCount = 1;
                        partStopped(col, rowSearch - 1);
                        return;

                    }

                }

                // The blocks have 'landed' ..

                switch (row) {

                    case 0:

                        gameBoard[col][BOARD_HEIGHT - 1]            = this->convertNewToExisting(gameBoard[col][row]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 1]     = this->gameBoard_Frames[col][row];
                        gameBoard[col][BOARD_HEIGHT - 2]            = this->convertNewToExisting(this->launchBlocks[0]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 2]     = this->launchBlocks_Frames[0];
                        gameBoard[col][BOARD_HEIGHT - 3]            = this->convertNewToExisting(this->launchBlocks[1]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 3]     = this->launchBlocks_Frames[1];
                        if (BOARD_HEIGHT - 1 - row >= 4)            gameBoard[col][row] = BoardType::None;
                        this->launchBlocks[0] = BoardType::None;
                        this->launchBlocks[1] = BoardType::None;

                        break;

                    case 1:

                        gameBoard[col][BOARD_HEIGHT - 1]            = this->convertNewToExisting(gameBoard[col][row]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 1]     = this->gameBoard_Frames[col][row];
                        gameBoard[col][BOARD_HEIGHT - 2]            = this->convertNewToExisting(gameBoard[col][row - 1]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 2]     = this->gameBoard_Frames[col][row - 1];
                        gameBoard[col][BOARD_HEIGHT - 3]            = this->convertNewToExisting(this->launchBlocks[0]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 3]     = this->launchBlocks_Frames[0];
                        gameBoard[col][row]                         = BoardType::None;
                        if (BOARD_HEIGHT - row >= 4)                gameBoard[col][row - 1] = BoardType::None;
                        if (BOARD_HEIGHT - row >= 5)                gameBoard[col][row] = BoardType::None;

                        break;

                    default:

                        gameBoard[col][BOARD_HEIGHT - 1]            = this->convertNewToExisting(gameBoard[col][row]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 1]     = this->gameBoard_Frames[col][row];
                        gameBoard[col][BOARD_HEIGHT - 2]            = this->convertNewToExisting(gameBoard[col][row - 1]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 2]     = this->gameBoard_Frames[col][row - 1];
                        gameBoard[col][BOARD_HEIGHT - 3]            = this->convertNewToExisting(gameBoard[col][row - 2]);
                        gameBoard_Frames[col][BOARD_HEIGHT - 3]     = this->gameBoard_Frames[col][row - 2];
                        if (BOARD_HEIGHT - row >= 2)                gameBoard[col][row - 2] = BoardType::None;
                        if (BOARD_HEIGHT - row >= 3)                gameBoard[col][row - 1] = BoardType::None;
                        if (BOARD_HEIGHT - row >= 4)                gameBoard[col][row] = BoardType::None;

                        break;

                }

                dropRowSearch = BOARD_HEIGHT;
                dropCount = 2;
                partLanded(col);
                return;

            }
        
        }

    }

}

bool Game::moveCycle() {

    // Update image frames ..

    if (Utils::isFrameCount(12)) {

        for (int row = 0; row < BOARD_HEIGHT; row++) {

            for (int col = 0; col < BOARD_WIDTH; col++) {

                if (!this->isRockPart(this->gameBoard[col][row])) { 

                    this->gameBoard_Frames[col][row] = (this->gameBoard_Frames[col][row] + 1) % 4;

                }

            }

        }

    }

    if (PC::buttons.pressed(BTN_A)) {
        rotateColumnDown();
    }

    if (PC::buttons.pressed(BTN_B)) {
        rotateColumnUp();
    }

    if (PC::buttons.pressed(BTN_UP)) {
        moveDown();
    }

    if (PC::buttons.pressed(BTN_C)) {
        this->playSoundEffect(SoundTheme::Chime);
        this->gameState = GameState::Pause_Init;
    }

    uint8_t col = NO_BLOCK_FOUND;
    uint8_t row = NO_BLOCK_FOUND;
    
    this->findMovingPart(col, row);

    if (col != NO_BLOCK_FOUND && row != NO_BLOCK_FOUND) {      

        if (isNewPart(col, row)) {

            if (PC::buttons.pressed(BTN_RIGHT) || PC::buttons.repeat(BTN_RIGHT, 8)) {

                if (col < BOARD_WIDTH - 1) {                                 // not at the right edge of the board

                    if (gameBoard[col + 1][row] == BoardType::None && (row < 1 || gameBoard[col + 1][row - 1] == BoardType::None) && (row < 2 || gameBoard[col + 1][row - 2] == BoardType::None)) {                     // nothing to the right

                        gameBoard[col + 1][row] = gameBoard[col][row];
                        gameBoard_Frames[col + 1][row] = gameBoard_Frames[col][row];
                        gameBoard[col][row] = BoardType::None;
                        gameBoard_Frames[col][row] = 0;

                        if (row >= 1) {
                            gameBoard[col + 1][row - 1] = gameBoard[col][row - 1];
                            gameBoard_Frames[col + 1][row - 1] = gameBoard_Frames[col][row - 1];
                            gameBoard[col][row - 1] = BoardType::None;
                            gameBoard_Frames[col][row - 1] = 0;
                        }

                        if (row >= 2) {
                            gameBoard[col + 1][row - 2] = gameBoard[col][row - 2];
                            gameBoard_Frames[col + 1][row - 2] = gameBoard_Frames[col][row - 2];
                            gameBoard[col][row - 2] = BoardType::None;
                            gameBoard_Frames[col][row - 2] = 0;
                        }

                        if (row < BOARD_HEIGHT - 1) {

                            if (this->isExistingPart(gameBoard[col + 1][row + 1])) {

                                gameBoard[col + 1][row] = this->convertNewToExisting(gameBoard[col + 1][row]);
                                if (row >= 1) gameBoard[col + 1][row - 1] = this->convertNewToExisting(gameBoard[col + 1][row - 1]);
                                if (row >= 2) gameBoard[col + 1][row - 2] = this->convertNewToExisting(gameBoard[col + 1][row - 2]);

                                partStopped(col + 1, row);
                                return true;

                            }

                        }
                        else {

                            gameBoard[col + 1][row] = this->convertNewToExisting(gameBoard[col + 1][row]);
                            gameBoard[col + 1][row - 1] = this->convertNewToExisting(gameBoard[col + 1][row - 1]);
                            gameBoard[col + 1][row - 2] = this->convertNewToExisting(gameBoard[col + 1][row - 2]);

                            partLanded(col + 1);
                            return true;

                        }

                    }

                }

            }

            if (PC::buttons.pressed(BTN_LEFT) || PC::buttons.repeat(BTN_LEFT, 8)) {

                if (col > 0) {                                            // not at the left edge of the board

                    if (gameBoard[col - 1][row] == BoardType::None && (row < 1 || gameBoard[col - 1][row - 1] == BoardType::None) && (row < 2 || gameBoard[col - 1][row - 2] == BoardType::None)) {                     // nothing to the left

                        gameBoard[col - 1][row] = gameBoard[col][row];
                        gameBoard_Frames[col - 1][row] = gameBoard_Frames[col][row];
                        gameBoard[col][row] = BoardType::None;
                        gameBoard_Frames[col][row] = 0;

                        if (row >= 1) {
                            gameBoard[col - 1][row - 1] = gameBoard[col][row - 1];
                            gameBoard_Frames[col - 1][row - 1] = gameBoard_Frames[col][row - 1];
                            gameBoard[col][row - 1] = BoardType::None;
                            gameBoard_Frames[col][row - 1] = 0;
                        }

                        if (row >= 2) {
                            gameBoard[col - 1][row - 2] = gameBoard[col][row - 2];
                            gameBoard_Frames[col - 1][row - 2] = gameBoard_Frames[col][row - 2];
                            gameBoard[col][row - 2] = BoardType::None;
                            gameBoard_Frames[col][row - 2] = 0;
                        }

                        if (row < BOARD_HEIGHT - 1) {

                            if (this->isExistingPart(gameBoard[col - 1][row + 1])) {

                                gameBoard[col - 1][row] = this->convertNewToExisting(gameBoard[col - 1][row]);
                                if (row >= 1) gameBoard[col - 1][row - 1] = this->convertNewToExisting(gameBoard[col - 1][row - 1]);
                                if (row >= 2) gameBoard[col - 1][row - 2] = this->convertNewToExisting(gameBoard[col - 1][row - 2]);

                                partStopped(col - 1, row);
                                return true;

                            }

                        }
                        else {

                            gameBoard[col - 1][row] = this->convertNewToExisting(gameBoard[col - 1][row]);
                            gameBoard[col - 1][row - 1] = this->convertNewToExisting(gameBoard[col - 1][row - 1]);
                            gameBoard[col - 1][row - 2] = this->convertNewToExisting(gameBoard[col - 1][row - 2]);

                            partLanded(col - 1);
                            return true;
  
                        }

                    }

                }

            }

        }

    }

    return false;
  
}

