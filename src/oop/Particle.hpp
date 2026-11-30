#pragma once

#include "GameObject.hpp"
namespace oop {
    class Particle final : public GameObject {
    public:
        explicit Particle(const simulation::ObjectState& initialState)
            : GameObject(initialState) {}

        simulation::ObjectType getType() const override {
            return simulation::ObjectType::Particle;
        }

        void update(float deltaTime) override {
            velocity.y -= 9.81f * deltaTime;

            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;

            lifetime -= deltaTime;
        }
    };
}