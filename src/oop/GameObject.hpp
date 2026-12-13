#pragma once

#include "oop/components/Lifetime.hpp"
#include "simulation/SimulationTypes.hpp"
#include "simulation/SpawnRequest.hpp"
#include <vector>

namespace oop {
    class GameObject {
    protected:
        simulation::ObjectId id;
        Lifetime lifetime;

        explicit GameObject(const simulation::ObjectState& state) noexcept
            : id(state.id),
              lifetime{state.lifetime} {}

    public:
        virtual ~GameObject() = default;

        virtual void update(
            float deltaTime,
            std::vector<simulation::SpawnRequest>& spawnBuffer
        ) = 0;

        [[nodiscard]] bool isAlive() const noexcept {
            return lifetime.isAlive();
        }

        [[nodiscard]] virtual simulation::ObjectState getState() const noexcept = 0;
    };
}
