#pragma once
#include "simulation/SimulationTypes.hpp"

namespace oop_contiguous {
    struct EmissionSettings {
        simulation::Vector2 velocity{};
        float lifetime = 2.0f;
    };
}
