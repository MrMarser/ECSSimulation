#pragma once

#include "GameObject.hpp"
namespace oop {
class Projectile final : public GameObject {
    public:
        explicit Projectile(const simulation::ObjectState& initialState)
            : GameObject(initialState) {}

        simulation::ObjectType getType() const override {
            return simulation::ObjectType::Projectile;
        }

        void update(float deltaTime) override {
            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;

            lifetime -= deltaTime;
        }
    };
}