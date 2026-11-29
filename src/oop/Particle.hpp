#pragma once

#include "GameObject.hpp"
namespace OOP {
    class Particle final : public GameObject {
    public:
        explicit Particle(const ObjectState& initialState)
            : GameObject(initialState) {}

        ObjectType getType() const override {
            return ObjectType::Particle;
        }

        void update(float deltaTime) override {
            velocity.y -= 9.81f * deltaTime;

            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;

            lifetime -= deltaTime;
        }
    };
}