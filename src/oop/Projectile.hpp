#pragma once

#include "GameObject.hpp"
namespace OOP {
class Projectile final : public GameObject {
    public:
        explicit Projectile(const ObjectState& initialState)
            : GameObject(initialState) {}

        ObjectType getType() const override {
            return ObjectType::Projectile;
        }

        void update(float deltaTime) override {
            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;

            lifetime -= deltaTime;
        }
    };
}