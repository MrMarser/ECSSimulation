#pragma once

#include "ecs/components/Components.hpp"
#include "simulation/SimulationConstants.hpp"
#include "simulation/SpawnRequest.hpp"
#include <cmath>
#include <span>
#include <stdexcept>
#include <vector>

namespace ecs {
    inline void emitParticles(
        std::span<const simulation::ObjectId> ids,
        std::span<const Position> positions,
        std::span<SpawnTimer> timers,
        std::span<const EmissionSettings> settings,
        float deltaTime,
        std::vector<simulation::SpawnRequest>& spawnBuffer
    ) {
        for (std::size_t i = 0; i < timers.size(); ++i) {
            auto& timer = timers[i];
            const double total = timer.elapsed + static_cast<double>(deltaTime);
            const double count = std::floor(total / timer.interval);
            if (!std::isfinite(count) || count < 0 ||
                count > simulation::maxEmissionsPerEmitterStep) {
                throw std::overflow_error("Invalid or excessive emission count");
            }

            timer.elapsed = std::fmod(total, static_cast<double>(timer.interval));
            if (count > 0) {
                spawnBuffer.push_back({
                    .emitterId = ids[i],
                    .position = positions[i].value,
                    .velocity = settings[i].velocity,
                    .lifetime = settings[i].lifetime,
                    .count = static_cast<std::size_t>(count)
                });
            }
        }
    }
}
