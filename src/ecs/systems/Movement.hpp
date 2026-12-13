#pragma once

#include "ecs/components/Components.hpp"
#include "simulation/SimulationConstants.hpp"
#include <cmath>
#include <span>

namespace ecs {
    inline void applyGravity(std::span<Velocity> velocities, float deltaTime) noexcept {
        for (auto& velocity : velocities) {
            velocity.value.y -= simulation::gravity * deltaTime;
        }
    }

    inline void integrate(
        std::span<Position> positions,
        std::span<const Velocity> velocities,
        float deltaTime
    ) noexcept {
        for (std::size_t i = 0; i < positions.size(); ++i) {
            positions[i].value.x += velocities[i].value.x * deltaTime;
            positions[i].value.y += velocities[i].value.y * deltaTime;
        }
    }

    inline void moveTowardsTarget(
        std::span<Position> positions,
        std::span<Velocity> velocities,
        std::span<const Target> targets,
        float deltaTime
    ) noexcept {
        for (std::size_t i = 0; i < positions.size(); ++i) {
            auto& position = positions[i].value;
            auto& velocity = velocities[i].value;
            const auto& target = targets[i];
            const float dx = target.position.x - position.x;
            const float dy = target.position.y - position.y;
            const float distance = std::sqrt(dx * dx + dy * dy);

            if (distance <= target.speed * deltaTime) {
                position = target.position;
                velocity = {};
                continue;
            }

            velocity = {
                (dx / distance) * target.speed,
                (dy / distance) * target.speed
            };
            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;
        }
    }
}
