#pragma once

#include "simulation/SimulationTypes.hpp"
namespace oop {
    class GameObject {
    protected:
        simulation::Vector2 position;
        simulation::Vector2 velocity;
        float lifetime;

        explicit GameObject(const simulation::ObjectState& initialState)
            : position(initialState.position),
            velocity(initialState.velocity),
            lifetime(initialState.lifetime) {}

    public:
        virtual ~GameObject() = default;

        virtual void update(float deltaTime) = 0;

        virtual simulation::ObjectType getType() const = 0;

        bool isAlive() const {
            return lifetime > 0.0f;
        }

        simulation::ObjectState getState() const {
            return {
                getType(),
                position,
                velocity,
                lifetime
            };
        }
    };
}