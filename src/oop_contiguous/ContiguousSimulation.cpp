#include "ContiguousSimulation.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace oop_contiguous {
    void ContiguousSimulation::initialize(
        std::span<const simulation::ObjectState> initialObjects
    ) {
        using simulation::ObjectType;
        std::size_t particleCount = 0;
        std::size_t projectileCount = 0;
        std::size_t obstacleCount = 0;
        std::size_t agentCount = 0;
        std::size_t emitterCount = 0;

        for (const auto& state : initialObjects) {
            switch (state.type) {
                case ObjectType::Particle:   ++particleCount; break;
                case ObjectType::Projectile: ++projectileCount; break;
                case ObjectType::Obstacle:   ++obstacleCount; break;
                case ObjectType::Agent:      ++agentCount; break;
                case ObjectType::Emitter:    ++emitterCount; break;
            }
        }

        clear();
        particles.reserve(particleCount);
        projectiles.reserve(projectileCount);
        obstacles.reserve(obstacleCount);
        agents.reserve(agentCount);
        emitters.reserve(emitterCount);
        spawn(initialObjects);
    }

    void ContiguousSimulation::spawn(
        std::span<const simulation::ObjectState> newObjects
    ) {
        using simulation::ObjectType;
        for (const auto& state : newObjects) {
            if (simulation::ObjectIdGenerator::isInternal(state.id)) {
                throw std::invalid_argument("External ID uses reserved internal bit");
            }
            switch (state.type) {
                case ObjectType::Particle:   particles.emplace_back(state); break;
                case ObjectType::Projectile: projectiles.emplace_back(state); break;
                case ObjectType::Obstacle:   obstacles.emplace_back(state); break;
                case ObjectType::Agent:      agents.emplace_back(state); break;
                case ObjectType::Emitter:
                    if (!std::isfinite(state.spawnInterval) || state.spawnInterval <= 0 ||
                        !std::isfinite(state.spawnElapsed) || state.spawnElapsed < 0 ||
                        state.spawnElapsed >= state.spawnInterval ||
                        !(state.particleLifetime > 0) ||
                        !std::isfinite(state.particleVelocity.x) ||
                        !std::isfinite(state.particleVelocity.y)) {
                        throw std::invalid_argument("Invalid emitter configuration");
                    }
                    emitters.emplace_back(state);
                    break;
            }
        }
    }

    void ContiguousSimulation::update(float deltaTime) {
        spawnBuffer.clear();
        for (auto& object : particles)   object.update(deltaTime);
        for (auto& object : projectiles) object.update(deltaTime);
        for (auto& object : obstacles)   object.update(deltaTime);
        for (auto& object : agents)      object.update(deltaTime);

        for (auto& emitter : emitters) emitter.update(deltaTime, spawnBuffer);

        const auto expired = [](const auto& object) {
            return !object.isAlive();
        };
        std::erase_if(particles, expired);
        std::erase_if(projectiles, expired);
        std::erase_if(obstacles, expired);
        std::erase_if(agents, expired);
        std::erase_if(emitters, expired);
        processSpawnBuffer();
    }

    void ContiguousSimulation::processSpawnBuffer() {
        std::ranges::sort(spawnBuffer, {}, &simulation::SpawnRequest::emitterId);
        for (const auto& request : spawnBuffer) {
            for (std::size_t i = 0; i < request.count; ++i) {
                particles.emplace_back(simulation::ObjectState{
                    .id = idGenerator.generate(),
                    .type = simulation::ObjectType::Particle,
                    .position = request.position,
                    .velocity = request.velocity,
                    .lifetime = request.lifetime
                });
            }
        }
        spawnBuffer.clear();
    }

    void ContiguousSimulation::clear() {
        particles.clear();
        projectiles.clear();
        obstacles.clear();
        agents.clear();
        emitters.clear();
        spawnBuffer.clear();
        idGenerator.reset();
    }

    std::size_t ContiguousSimulation::getObjectCount() const {
        return particles.size() + projectiles.size() + obstacles.size() + agents.size() + emitters.size();
    }

    std::vector<simulation::ObjectState> ContiguousSimulation::snapshot() const {
        std::vector<simulation::ObjectState> result;
        result.reserve(getObjectCount());

        const auto append = [&result](const auto& objects) {
            for (const auto& object : objects) {
                result.push_back(object.getState());
            }
        };
        append(particles);
        append(projectiles);
        append(obstacles);
        append(agents);
        append(emitters);
        return result;
    }
}
