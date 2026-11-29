#pragma once

#include "simulation/SimulationTypes.hpp"

class GameObject {
protected:
    ObjectState state;

    explicit GameObject(const ObjectState& initialState)
        : state(initialState) {}

public:
    virtual ~GameObject() = default;

    virtual void update(float deltaTime) = 0;

    bool isAlive() const {
        return state.lifetime > 0.0f;
    }

    const ObjectState& getState() const {
        return state;
    }
};


class Particle final : public GameObject {
public:
    explicit Particle(const ObjectState& initialState)
        : GameObject(initialState) {}

    void update(float deltaTime) override {
        state.velocity.y -= 9.81f * deltaTime;

        state.position.x += state.velocity.x * deltaTime;
        state.position.y += state.velocity.y * deltaTime;

        state.lifetime -= deltaTime;
    }
};

class Projectile final : public GameObject {
public:
    explicit Projectile(const ObjectState& initialState)
        : GameObject(initialState) {}

    void update(float deltaTime) override {
        state.position.x += state.velocity.x * deltaTime;
        state.position.y += state.velocity.y * deltaTime;

        state.lifetime -= deltaTime;
    }
};