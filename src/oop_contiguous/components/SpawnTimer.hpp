#pragma once
#include "simulation/SimulationConstants.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace oop_contiguous {
    struct SpawnTimer {
        float interval = 0.1f;
        double elapsed = 0.0;

        [[nodiscard]] std::size_t update(float deltaTime) {
            const double total = elapsed + static_cast<double>(deltaTime);
            const double count = std::floor(total / interval);
            if (!std::isfinite(count) || count < 0 ||
                count > simulation::maxEmissionsPerEmitterStep) {
                throw std::overflow_error("Invalid or excessive emission count");
            }
            elapsed = std::fmod(total, static_cast<double>(interval));
            return static_cast<std::size_t>(count);
        }
    };
}
