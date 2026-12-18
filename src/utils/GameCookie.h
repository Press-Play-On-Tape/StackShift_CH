#pragma once

#include "../platform/CHGamePlatform.h"
#include "Consts.h"


// The original kept its high scores and settings in a Pokitto cookie. On
// CHGame they are a save:: record in flash. saveCookie() only marks it
// changed: flush() writes it, between gfx_wait() and the flush
// (StackShift_CH.ino), so the game can call saveCookie() wherever the
// original did. The scores are 16 bits here, as the game counts them.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("StSh");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;
		uint16_t score[3][5];
		char initials[3][5][3];
		uint16_t lastScore = 0;
		uint8_t lastScoreIndex = 0;
		SoundEffects sfx = SoundEffects::Both;
		uint8_t track = 0;

	private:

		static bool dirty;

	public:

		void initialise() {

			static const uint16_t defaults[3][5] = {
				{  50,  40, 30, 20, 10 },
				{ 100,  80, 60, 40, 20 },
				{ 150, 120, 90, 60, 30 },
			};

			this->initialised = COOKIE_INITIALISED;
			this->sfx = SoundEffects::Both;

			for (uint8_t z = 0; z < 3; z++) {

				for (uint8_t x = 0; x < 5; x++) {

					this->score[z][x] = defaults[z][x];

					for (uint8_t y = 0; y < 3; y++) {

						this->initials[z][x][y] = x + 1;

					}

				}

			}

			this->lastScore = 0;
			this->lastScoreIndex = 0;
			this->track = 0;
			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

		uint8_t getScoreIndex() {

			return lastScoreIndex;

		}

		void setScoreIndex(uint8_t val) {

			lastScoreIndex = val;

		}

		uint8_t setLastScore(Level level, uint16_t score) {

			const uint8_t l = static_cast<uint8_t>(level);
			uint8_t index = NO_SCORE;

			for (uint8_t x = 0; x < 5; x++) {

				if (score >= this->score[l][x]) {

					index = x;
					break;

				}

			}

			if (index != NO_SCORE) {

				for (int8_t x = 3; x >= (int8_t)index; x--) {

					this->score[l][x + 1] = this->score[l][x];
					this->initials[l][x + 1][0] = this->initials[l][x][0];
					this->initials[l][x + 1][1] = this->initials[l][x][1];
					this->initials[l][x + 1][2] = this->initials[l][x][2];

				}

				this->score[l][index] = score;
				this->initials[l][index][0] = 0;
				this->initials[l][index][1] = 0;
				this->initials[l][index][2] = 0;

			}

			this->lastScore = score;
			this->lastScoreIndex = index;

			return index;

		}

};
