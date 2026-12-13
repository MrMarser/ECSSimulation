#pragma once

#include "Archetype.hpp"
#include "simulation/ISimulation.hpp"
#include "simulation/ObjectIdGenerator.hpp"
#include "simulation/SpawnRequest.hpp"

namespace ecs {
    class ECSSimulation final : public simulation::ISimulation {
    private:
        ObjectTable<simulation::ObjectType::Particle, Velocity> particles;
        ObjectTable<simulation::ObjectType::Projectile, Velocity> projectiles;
        ObjectTable<simulation::ObjectType::Obstacle> obstacles;
        ObjectTable<simulation::ObjectType::Agent, Velocity, Target> agents;
        ObjectTable<simulation::ObjectType::Emitter, SpawnTimer, EmissionSettings> emitters;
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
