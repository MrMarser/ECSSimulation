#pragma once

#include "simulation/ISimulation.hpp"
#include "simulation/SimulationTypes.hpp"
#include "objects/Particle.hpp"
#include "objects/Projectile.hpp"
#include "objects/Obstacle.hpp"
#include "objects/Agent.hpp"
#include "objects/Emitter.hpp"
#include "simulation/ObjectIdGenerator.hpp"
#include "simulation/SpawnRequest.hpp"
#include <cstddef>
#include <span>
#include <vector>

namespace oop_contiguous {
    class ContiguousSimulation final : public simulation::ISimulation {
    private:
        std::vector<Particle> particles;
        std::vector<Projectile> projectiles;
        std::vector<Obstacle> obstacles;
        std::vector<Agent> agents;
        std::vector<Emitter> emitters;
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
