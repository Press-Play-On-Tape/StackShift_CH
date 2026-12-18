#pragma once

#include "../platform/CHGamePlatform.h"
#include "Consts.h"

namespace Utils {

    static inline uint16_t getFrameCount(uint16_t mod) {

        return (PC::frameCount % mod);

    }

    static inline bool getFrameCountHalf(uint16_t mod) {

        return ((PC::frameCount % mod) > (mod / 2));

    }

    static inline bool isFrameCount(uint16_t mod) {

        return ((PC::frameCount % mod) == 0);

    }

}
