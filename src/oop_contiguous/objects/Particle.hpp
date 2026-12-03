/*
    Частица подверженная гравитации
*/
#pragma once

#include "Motion.hpp"

namespace oop_contiguous {

    class Particle {
    private:
        Motion motion;
        float lifetime;

    public:
        explicit Particle(const simulation::ObjectState& state)
            : motion{state.position, state.velocity},
              lifetime(state.lifetime) {}

        void update(float deltaTime) {
            motion.velocity.y -= 9.81f * deltaTime;

            motion.integrate(deltaTime);

            lifetime -= deltaTime;
        }

        bool isAlive() const {
            return lifetime > 0.0f;
        }

        simulation::ObjectState getState() const {
            return {
                simulation::ObjectType::Particle,
                motion.position,
                motion.velocity,
                lifetime
            };
        }
    };

}