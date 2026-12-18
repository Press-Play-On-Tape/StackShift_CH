#pragma once

#include "../utils/Consts.h"

// -----------------------------------------------------------------------------
//  A particle: the sparks of a landing or a match, the score balloons and
//  the stars of a cleared deck.
//
//  The Pokitto's used floats. CHGame has no floating point unit, so these
//  are fixed point: a place in 1/16 pixels, a speed in 1/256 pixels a
//  frame. The screen is about 0.6 of the Pokitto's, so the speeds the game
//  gives in the Pokitto's pixels (setVelX(), setVelY()) and gravity are
//  0.6 of the original's too: the same flights, scaled down.
// -----------------------------------------------------------------------------

struct Particle {

    private:

        int16_t x = 0;              // 1/16 pixels
        int16_t y = 0;
        int16_t velx = 0;           // 1/256 pixels a frame
        int16_t vely = 0;           // up is positive
        uint16_t score = 0;
        ParticleType type = ParticleType::One;
        Color colour = Color::White;
        uint8_t counterInit = 0;
        uint8_t counter = 0;
        uint8_t pSize = 1;
        uint8_t delay = 0;

    public:

        static constexpr int16_t Scale = 154;           // 0.6, in 1/256: the Pokitto's pixels to CHGame's
        static constexpr int16_t Gravity = 18;          // 0.12 px a frame a frame there; 0.6 of it here, in 1/256
        static constexpr int16_t Damping = 246;         // 0.96 of the speed across kept each frame, in 1/256

        int16_t getX()                          { return this->x >> 4; }
        int16_t getY()                          { return this->y >> 4; }
        uint8_t getSize()                       { return this->pSize; }
        Color getColour()                       { return this->colour; }
        uint16_t getScore()                     { return this->score; }
        ParticleType getType()                  { return this->type; }

        void setX(int16_t val)                  { this->x = val * 16; }
        void setY(int16_t val)                  { this->y = val * 16; }
        void setCounter(uint8_t val)            { this->counter = val; this->counterInit = val; }
        void setVelX(int16_t val)               { this->velx = val * Scale; }       // in the Pokitto's pixels a frame
        void setVelY(int16_t val)               { this->vely = val * Scale; }
        void setSize(uint8_t val)               { this->pSize = val; }
        void setType(ParticleType val)          { this->type = val; }
        void setColour(Color val)               { this->colour = val; }
        void setScore(uint16_t val)             { this->score = val; }
        void setDelay(uint8_t val)              { this->delay = val; }

    public:

        void update() {

            // Burn the delay ..

            if (this->delay > 0) {
                this->delay--;
                return;
            }


            // Move under gravity ..

            this->vely -= Gravity * this->pSize;
            this->velx = (int16_t)(((int32_t)this->velx * Damping) / 256);

            int16_t boundL, boundR;

            switch (this->type) {

                case ParticleType::One:                 // inside the board
                    boundL = Layout::Cells_X;
                    boundR = Layout::Board_X + Layout::Board_W - 1;
                    break;

                case ParticleType::Score:               // the panel right of the board
                    boundL = Layout::Right_X;
                    boundR = 128;
                    break;

                default:                                // the screen
                    boundL = 0;
                    boundR = 128;
                    break;

            }

            if ((this->x >> 4) > boundR - this->pSize) {
                this->x = (boundR - this->pSize) * 16;
                this->velx = -this->velx;
            }

            if ((this->x >> 4) < boundL) {
                this->x = boundL * 16;
                this->velx = -this->velx;
            }

            if (this->type != ParticleType::ClearStar) {

                if ((this->y >> 4) > Layout::Floor_Y) {     // the board's bottom: they come to rest on it
                    this->y = Layout::Floor_Y * 16;
                    this->vely = 0;
                }

            }

            if (this->type != ParticleType::Score && this->type != ParticleType::ClearStar) {

                if (this->y < 0) {                          // the screen's top: they stop rising
                    this->vely = 0;
                }

            }

            this->x += this->velx / 16;
            this->y -= this->vely / 16;


            // Shrink as they die ..

            if (this->counter * 2 < this->counterInit) {
                if (this->pSize > 2) this->pSize = 2;
            }

            if (this->counter * 5 < this->counterInit) {
                if (this->pSize > 1) this->pSize = 1;
            }

            if (this->counter > 0) this->counter--;

        }

        bool render() {

            return (this->counter > 0 && this->delay == 0);

        }

        bool isActive() {

            return (this->counter > 0);

        }

};
