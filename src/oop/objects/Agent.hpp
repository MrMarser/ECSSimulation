/*
    Объект, движущийся к заданной цели
*/
#pragma once

#include "oop/components/Motion.hpp"
#include "oop/GameObject.hpp"
#include "oop/components/Target.hpp"
#include "simulation/SimulationTypes.hpp"

#include <cmath>

namespace oop {

    class Agent final : public GameObject {
    private:
        Motion motion;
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
            : GameObject(state),
              motion{state.position, state.velocity},
              target{state.targetPosition, state.moveSpeed} {}

        void update(
            float deltaTime,
            std::vector<simulation::SpawnRequest>&
        ) noexcept override {
            moveTowardsTarget(deltaTime);
            lifetime.update(deltaTime);
        }

        [[nodiscard]]
        simulation::ObjectState getState() const noexcept override {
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
