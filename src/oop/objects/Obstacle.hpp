/*
    Неподвижный объект
*/
#pragma once

#include "oop/GameObject.hpp"
#include "simulation/SimulationTypes.hpp"

namespace oop {

    class Obstacle final : public GameObject {
    private:
        simulation::Vector2 position;

    public:
        explicit Obstacle(
            const simulation::ObjectState& state
        ) noexcept
            : GameObject(state),
              position(state.position) {}

        void update(
            float deltaTime,
            std::vector<simulation::SpawnRequest>&
        ) noexcept override {
            lifetime.update(deltaTime);
        }

        [[nodiscard]]
        simulation::ObjectState getState() const noexcept override {
            return {
                .id = id,
                .type = simulation::ObjectType::Obstacle,
                .position = position,
                .lifetime = lifetime.remaining
            };
        }
    };

}
