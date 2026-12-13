#pragma once

#include "simulation/ISimulation.hpp"
#include "simulation/SimulationTypes.hpp"
#include "GameObject.hpp"
#include <memory>
#include "simulation/ObjectIdGenerator.hpp"
#include "simulation/SpawnRequest.hpp"
#include <cstddef>
#include <span>
#include <vector>

namespace oop {
    class OOPSimulation final : public simulation::ISimulation {
    private:
        std::vector<std::unique_ptr<GameObject>> objects;
        std::vector<simulation::SpawnRequest> spawnBuffer;
        simulation::ObjectIdGenerator idGenerator;

        void processSpawnBuffer();

    public:
        void initialize(std::span<const simulation::ObjectState> initialObjects) override;
        void spawn(std::span<const simulation::ObjectState> newObjects) override;
        void update(float deltaTime) override;
        void clear() override;
        [[nodiscard]] std::size_t getObjectCount() const override;
        [[nodiscard]] std::vector<simulation::ObjectState> snapshot() const override;
    };
}
