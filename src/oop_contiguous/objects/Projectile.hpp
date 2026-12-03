/*
    Снаряд с постоянной скоростью
*/
#pragma once

#include "Motion.hpp"

namespace oop_contiguous {

    class Projectile {
    private:
        Motion motion;
        float lifetime;

    public:
        explicit Projectile(const simulation::ObjectState& state)
            : motion{state.position, state.velocity},
              lifetime(state.lifetime) {}

        void update(float deltaTime) {
            motion.integrate(deltaTime);

            lifetime -= deltaTime;
        }

        bool isAlive() const {
            return lifetime > 0.0f;
        }

        simulation::ObjectState getState() const {
            return {
                simulation::ObjectType::Projectile,
                motion.position,
                motion.velocity,
                lifetime
            };
        }
    };

}