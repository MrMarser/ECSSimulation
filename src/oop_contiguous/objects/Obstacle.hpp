/*
    Неподвижный объект
*/
#pragma once

#include "oop_contiguous/components/Lifetime.hpp"
#include "simulation/SimulationTypes.hpp"

namespace oop_contiguous {

    class Obstacle {
    private:
        simulation::ObjectId id;
        simulation::Vector2 position;
        Lifetime lifetime;

    public:
        explicit Obstacle(
            const simulation::ObjectState& state
        ) noexcept
            : id(state.id),
              position(state.position),
              lifetime{state.lifetime} {}

        void update(float deltaTime) noexcept {
            lifetime.update(deltaTime);
        }

        [[nodiscard]]
        bool isAlive() const noexcept {
            return lifetime.isAlive();
        }

        [[nodiscard]]
        simulation::ObjectState getState() const noexcept {
            return {
                .id = id,
                .type = simulation::ObjectType::Obstacle,
                .position = position,
                .lifetime = lifetime.remaining
            };
        }
    };

}