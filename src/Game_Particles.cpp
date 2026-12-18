#include "Game.h"
#include "utils/Utils.h"
#include "utils/Palettes.h"
#include "images/Images.h"

using namespace Layout;

// The particles: the counts are about 0.6 of the Pokitto's, for the smaller screen.


void Game::renderParticles() {

    for (int i = 0; i < PARTICLE_MAX; i++) {

        Particle &particle = this->particles[i];

        if (!particle.isActive()) continue;

        particle.update();

        if (!particle.render()) continue;

        switch (particle.getType()) {

            case ParticleType::Score:
                {
                    const uint16_t score = particle.getScore();
                    if (score > 999) break;                         // as the original: no balloon that big

                    const uint8_t size = (score > 99 ? 2 : (score > 9 ? 1 : 0));
                    const uint8_t figures = size + 1;
                    const uint8_t *balloon = Images::ScoreBalloons[size];
                    const int16_t w = gfx_sprite4W(balloon);
                    const int16_t x = particle.getX();
                    const int16_t y = particle.getY();

                    PD::drawBitmap(x, y - 4, balloon, Images::BalloonRemaps[static_cast<uint8_t>(particle.getColour()) & 3]);
                    PD::printNumber(x + (w - (figures * 4 - 1)) / 2, y - 2, score, figures, Colour::Black);
                }
                break;

            case ParticleType::Clear:
                break;

            case ParticleType::ClearStar:
                PD::drawBitmap(particle.getX(), particle.getY(), Images::ClearStar);
                break;

            default:
                {
                    static const uint8_t colourCodes[10] = { 11, 3, 8, 14, 9, 10, 6, 7, 13, 14 };
                    const uint8_t c = colourCodes[(static_cast<uint8_t>(particle.getColour()) * 2) + (i % 2)];
                    const uint8_t pSize = particle.getSize();

                    if (pSize <= 1) {
                        PD::drawPixel(particle.getX(), particle.getY(), c);
                    }
                    else {
                        gfx_rect(particle.getX(), particle.getY(), pSize, pSize, c);
                    }
                }
                break;

        }

    }

}


void Game::launchParticles(uint8_t col, uint8_t row, ExplosionSize explosionSize) {

    uint8_t launched = 0;
    const uint8_t maxParticles[3] = { 12, 18, 30 };
    const Color colour = this->getColor(this->gameBoard[col][row]);

    for (Particle &particle : this->particles) {

        if (particle.isActive()) continue;

        switch (explosionSize) {

            case ExplosionSize::Small:
                particle.setX(Board_X + (col * PartSize) + rnd(PartSize + 3));
                particle.setY(Cells_Y + (row * PartSize) + PartSize);
                particle.setVelX(rnd(-2, 3));
                particle.setVelY(rnd(4));
                particle.setCounter(rnd(10, 25));
                particle.setSize(rnd(1, 3));
                particle.setType(ParticleType::One);
                this->shake.explosionSize = ExplosionSize::Small;
                this->shake.count = 1;
                break;

            case ExplosionSize::Medium:
                particle.setX(Board_X + (col * PartSize) + rnd(PartSize + 3));
                particle.setY(Cells_Y + (row * PartSize) + rnd(PartSize + 3));
                particle.setVelX(rnd(-3, 4));
                particle.setVelY(rnd(6));
                particle.setCounter(rnd(10, 46));
                particle.setSize(rnd(1, 4));
                particle.setType(ParticleType::One);
                this->shake.explosionSize = ExplosionSize::Medium;
                this->shake.count = 5;
                break;

            default:
                particle.setX(Board_X + rnd(BOARD_WIDTH * PartSize));
                particle.setY(Cells_Y + ((BOARD_HEIGHT - 1) * PartSize) + rnd(PartSize + 1));
                particle.setVelX(rnd(-7, 8));
                particle.setVelY(rnd(4, 9));
                particle.setCounter(rnd(20, 86));
                particle.setSize(rnd(1, 5));
                particle.setType(ParticleType::Zero);
                this->shake.explosionSize = ExplosionSize::Large;
                this->shake.count = 10;
                break;

        }

        particle.setColour(colour);
        particle.setDelay(0);

        launched++;
        if (launched == maxParticles[static_cast<uint8_t>(explosionSize)]) break;

    }

}


// The points scored float up in a balloon, beside the board. They count to
// the score here, as in the original.
//
void Game::launchPointsParticles(uint16_t points, Color color, uint8_t delay) {

    currentScore += points;

    static const uint8_t counts[3] = { 60, 90, 100 };
    static const uint8_t velY[3] = { 3, 5, 6 };

    for (Particle &particle : this->particles) {

        if (particle.isActive()) continue;

        uint8_t nums = 0;
        if (points > 9)     nums = 1;
        if (points > 99)    nums = 2;

        const int16_t w = gfx_sprite4W(Images::ScoreBalloons[nums]);

        particle.setX(rnd(Right_X + 1, 128 - w));
        particle.setY(Floor_Y);
        particle.setVelX(0);
        particle.setVelY(velY[nums]);
        particle.setCounter(counts[nums]);
        particle.setSize(1);
        particle.setType(ParticleType::Score);
        particle.setColour(color);
        particle.setScore(points);
        particle.setDelay(delay * 5);
        return;

    }

}


// The deck cleared: stars thrown up from the bottom, and a burst along it.
//
void Game::launchClearParticles(uint16_t points, Color color, uint8_t delay) {

    currentScore += points;
    uint8_t launched = 0;

    for (Particle &particle : this->particles) {

        if (particle.isActive()) continue;

        if (launched >= 1 && launched <= 18) {

            particle.setX(rnd(35, 87));
            particle.setY(129);
            particle.setVelX(rnd(-7, 8));
            particle.setVelY(rnd(3, 9));
            particle.setCounter(100);
            particle.setSize(1);
            particle.setType(ParticleType::ClearStar);
            particle.setColour(color);
            particle.setScore(points);
            particle.setDelay(launched + delay);

        }
        else if (launched >= 19 && launched <= 36) {

            particle.setX(Board_X + rnd(BOARD_WIDTH * PartSize));
            particle.setY(Cells_Y + ((BOARD_HEIGHT - 1) * PartSize) + rnd(PartSize + 1));
            particle.setVelX(rnd(-7, 8));
            particle.setVelY(rnd(4, 9));
            particle.setCounter(rnd(20, 86));
            particle.setSize(rnd(1, 5));
            particle.setType(ParticleType::Zero);
            particle.setColour(color);
            particle.setDelay(21 + delay);

        }
        else if (launched > 36) {

            break;

        }

        launched++;

    }

}


void Game::launchHighScoreParticles() {

    uint8_t launched = 0;

    for (Particle &particle : this->particles) {

        if (particle.isActive()) continue;

        particle.setX(rnd(35, 93));
        particle.setY(rnd(58, 102));
        particle.setVelX(rnd(-7, 8));
        particle.setVelY(rnd(9));
        particle.setCounter(rnd(10, 66));
        particle.setSize(rnd(1, 5));
        particle.setType(ParticleType::Two);
        particle.setColour(static_cast<Color>(rnd(0, static_cast<uint8_t>(Color::Max))));
        particle.setDelay(0);

        launched++;
        if (launched == 12) break;

    }

}
