/*
    Источник периодически создающий частицы
*/
#pragma once

#include "oop_contiguous/components/Motion.hpp"
#include "oop_contiguous/components/Lifetime.hpp"
#include "oop_contiguous/components/Target.hpp"
#include "simulation/SimulationTypes.hpp"

#include <cmath>

namespace oop_contiguous {

    class Agent {
    private:
        simulation::ObjectId id;
        Motion motion;
        Lifetime lifetime;
        Target target;

        void moveTowardsTarget(float deltaTime) noexcept {
            const float dx =
                target.position.x - motion.position.x;

            const float dy =
                target.position.y - motion.position.y;

            const float distance =
                std::sqrt(dx * dx + dy * dy);

            const float maxStep =
                target.speed * deltaTime;

            if (distance <= maxStep) {
                motion.position = target.position;
                motion.velocity = {};
                return;
            }

            motion.velocity = {
                (dx / distance) * target.speed,
                (dy / distance) * target.speed
            };

            motion.integrate(deltaTime);
        }

    public:
        explicit Agent(
            const simulation::ObjectState& state
        ) noexcept
            : id(state.id),
              motion{state.position, state.velocity},
              lifetime{state.lifetime},
              target{state.targetPosition, state.moveSpeed} {}

        void update(float deltaTime) noexcept {
            moveTowardsTarget(deltaTime);
            lifetime.update(deltaTime);
        }

        [[nodiscard]]
        bool isAlive() const noexcept {
            return lifetime.isAlive();
        }

        [[nodiscard]]
        simulation::ObjectState getState() const noexcept {
            return {
                .id = id,
                .type = simulation::ObjectType::Agent,
                .position = motion.position,
                .velocity = motion.velocity,
                .lifetime = lifetime.remaining,
                .targetPosition = target.position,
                .moveSpeed = target.speed
            };
        }
    };

}