#include "OOPSimulation.hpp"
#include "objects/Particle.hpp"
#include "objects/Projectile.hpp"
#include "objects/Obstacle.hpp"
#include "objects/Agent.hpp"
#include "objects/Emitter.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace oop {
    void OOPSimulation::initialize(
        std::span<const simulation::ObjectState> initialObjects
    ) {
        clear();
        objects.reserve(initialObjects.size());
        spawn(initialObjects);
    }

    void OOPSimulation::spawn(
        std::span<const simulation::ObjectState> newObjects
    ) {
        using simulation::ObjectType;
        for (const auto& state : newObjects) {
            if (simulation::ObjectIdGenerator::isInternal(state.id)) {
                throw std::invalid_argument("External ID uses reserved internal bit");
            }
            switch (state.type) {
                case ObjectType::Particle:   objects.push_back(std::make_unique<Particle>(state)); break;
                case ObjectType::Projectile: objects.push_back(std::make_unique<Projectile>(state)); break;
                case ObjectType::Obstacle:   objects.push_back(std::make_unique<Obstacle>(state)); break;
                case ObjectType::Agent:      objects.push_back(std::make_unique<Agent>(state)); break;
                case ObjectType::Emitter:
                    if (!std::isfinite(state.spawnInterval) || state.spawnInterval <= 0 ||
                        !std::isfinite(state.spawnElapsed) || state.spawnElapsed < 0 ||
                        state.spawnElapsed >= state.spawnInterval ||
                        !(state.particleLifetime > 0) ||
                        !std::isfinite(state.particleVelocity.x) ||
                        !std::isfinite(state.particleVelocity.y)) {
                        throw std::invalid_argument("Invalid emitter configuration");
                    }
                    objects.push_back(std::make_unique<Emitter>(state));
                    break;
            }
        }
    }

    void OOPSimulation::update(float deltaTime) {
        spawnBuffer.clear();
        for (auto& object : objects) {
            object->update(deltaTime, spawnBuffer);
        }

        std::erase_if(objects, [](const auto& object) {
            return !object->isAlive();
        });
        processSpawnBuffer();
    }

    void OOPSimulation::processSpawnBuffer() {
        std::ranges::sort(spawnBuffer, {}, &simulation::SpawnRequest::emitterId);
        for (const auto& request : spawnBuffer) {
            for (std::size_t i = 0; i < request.count; ++i) {
                objects.push_back(std::make_unique<Particle>(simulation::ObjectState{
                    .id = idGenerator.generate(),
                    .type = simulation::ObjectType::Particle,
                    .position = request.position,
                    .velocity = request.velocity,
                    .lifetime = request.lifetime
                }));
            }
        }
        spawnBuffer.clear();
    }

    void OOPSimulation::clear() {
        objects.clear();
        spawnBuffer.clear();
        idGenerator.reset();
    }

    std::size_t OOPSimulation::getObjectCount() const {
        return objects.size();
    }

    std::vector<simulation::ObjectState> OOPSimulation::snapshot() const {
        std::vector<simulation::ObjectState> result;
        result.reserve(getObjectCount());

        for (const auto& object : objects) {
            result.push_back(object->getState());
        }
        return result;
    }
}
