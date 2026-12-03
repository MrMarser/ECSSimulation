#pragma once
#include <cstddef>

namespace simulation {
    inline constexpr std::size_t maxEmissionsPerEmitterStep = 1'000'000;
    inline constexpr float gravity = 9.81f;
    inline constexpr float fixedDeltaTime = 1.0f / 60.0f;
}
