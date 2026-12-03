#pragma once

#include "simulation/SimulationTypes.hpp"

namespace oop_contiguous {
    struct Motion {
        simulation::Vector2 position;
        simulation::Vector2 velocity;

        void integrate(float deltaTime) noexcept {
            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;
        }
    };
}
