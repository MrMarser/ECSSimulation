/*
    Частица подверженная гравитации
*/
#pragma once

#include "oop_contiguous/components/Motion.hpp"
#include "oop_contiguous/components/Lifetime.hpp"
#include "simulation/SimulationConstants.hpp"
#include "simulation/SimulationTypes.hpp"

namespace oop_contiguous {

    class Particle {
    private:
        simulation::ObjectId id;
        Motion motion;
        Lifetime lifetime;

    public:
        explicit Particle(
            const simulation::ObjectState& state
        ) noexcept
            : id(state.id),
              motion{state.position, state.velocity},
              lifetime{state.lifetime} {}

        void update(float deltaTime) noexcept {
            motion.velocity.y -=
                simulation::gravity * deltaTime;

            motion.integrate(deltaTime);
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
                .type = simulation::ObjectType::Particle,
                .position = motion.position,
                .velocity = motion.velocity,
                .lifetime = lifetime.remaining
            };
        }
    };

}