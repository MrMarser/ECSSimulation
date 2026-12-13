#pragma once

#include "simulation/SimulationTypes.hpp"

namespace ecs {
    struct Position {
        simulation::Vector2 value;
    };

    struct Velocity {
        simulation::Vector2 value;
    };

    struct Lifetime {
        float remaining;
    };

    struct Target {
        simulation::Vector2 position;
        float speed;
    };

    struct SpawnTimer {
        float interval;
        double elapsed;
    };

    struct EmissionSettings {
        simulation::Vector2 velocity;
        float lifetime;
    };
}
