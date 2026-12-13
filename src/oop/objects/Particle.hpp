/*
    Частица подверженная гравитации
*/
#pragma once

#include "oop/components/Motion.hpp"
#include "oop/GameObject.hpp"
#include "simulation/SimulationConstants.hpp"
#include "simulation/SimulationTypes.hpp"

namespace oop {

    class Particle final : public GameObject {
    private:
        Motion motion;

    public:
        explicit Particle(
            const simulation::ObjectState& state
        ) noexcept
            : GameObject(state),
              motion{state.position, state.velocity} {}

        void update(
            float deltaTime,
            std::vector<simulation::SpawnRequest>&
        ) noexcept override {
            motion.velocity.y -=
                simulation::gravity * deltaTime;

            motion.integrate(deltaTime);
            lifetime.update(deltaTime);
        }

        [[nodiscard]]
        simulation::ObjectState getState() const noexcept override {
            return {
                .id = id,
                .type = simulation::ObjectType::Particle,
                .position = motion.position,
                .velocity = motion.velocity,
                .lifetime = lifetime.remaining
            };
        }
    };

}
