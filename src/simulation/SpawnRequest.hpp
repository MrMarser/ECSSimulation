#pragma once
#include "SimulationTypes.hpp"
#include <cstddef>

namespace simulation {
    struct SpawnRequest {
        ObjectId emitterId;
        Vector2 position;
        Vector2 velocity;
        float lifetime;
        std::size_t count;
    };
}
