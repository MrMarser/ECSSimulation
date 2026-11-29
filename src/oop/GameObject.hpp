#pragma once

#include "simulation/SimulationTypes.hpp"
namespace OOP {
    class GameObject {
    protected:
        Vector2 position;
        Vector2 velocity;
        float lifetime;

        explicit GameObject(const ObjectState& initialState)
            : position(initialState.position),
            velocity(initialState.velocity),
            lifetime(initialState.lifetime) {}

    public:
        virtual ~GameObject() = default;

        virtual void update(float deltaTime) = 0;

        virtual ObjectType getType() const = 0;

        bool isAlive() const {
            return lifetime > 0.0f;
        }

        ObjectState getState() const {
            return {
                getType(),
                position,
                velocity,
                lifetime
            };
        }
    };
}