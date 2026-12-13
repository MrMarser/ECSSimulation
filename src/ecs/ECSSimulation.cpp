#include "ECSSimulation.hpp"
#include "systems/Emission.hpp"
#include "systems/Lifetime.hpp"
#include "systems/Movement.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ecs {
    void ECSSimulation::initialize(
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

    void ECSSimulation::spawn(
        std::span<const simulation::ObjectState> newObjects
    ) {
        using simulation::ObjectType;
        for (const auto& state : newObjects) {
            if (simulation::ObjectIdGenerator::isInternal(state.id)) {
                throw std::invalid_argument("External ID uses reserved internal bit");
            }
            const Position position{state.position};
            const Lifetime lifetime{state.lifetime};
            switch (state.type) {
                case ObjectType::Particle:
                    particles.append(state.id, position, lifetime, {state.velocity});
                    break;
                case ObjectType::Projectile:
                    projectiles.append(state.id, position, lifetime, {state.velocity});
                    break;
                case ObjectType::Obstacle:
                    obstacles.append(state.id, position, lifetime);
                    break;
                case ObjectType::Agent:
                    agents.append(state.id, position, lifetime, {state.velocity},
                                  {state.targetPosition, state.moveSpeed});
                    break;
                case ObjectType::Emitter:
                    if (!std::isfinite(state.spawnInterval) || state.spawnInterval <= 0 ||
                        !std::isfinite(state.spawnElapsed) || state.spawnElapsed < 0 ||
                        state.spawnElapsed >= state.spawnInterval ||
                        !(state.particleLifetime > 0) ||
                        !std::isfinite(state.particleVelocity.x) ||
                        !std::isfinite(state.particleVelocity.y)) {
                        throw std::invalid_argument("Invalid emitter configuration");
                    }
                    emitters.append(state.id, position, lifetime,
                                    {state.spawnInterval, state.spawnElapsed},
                                    {state.particleVelocity, state.particleLifetime});
                    break;
            }
        }
    }

    void ECSSimulation::update(float deltaTime) {
        spawnBuffer.clear();
        applyGravity(particles.get<Velocity>(), deltaTime);
        integrate(particles.get<Position>(), particles.get<Velocity>(), deltaTime);
        integrate(projectiles.get<Position>(), projectiles.get<Velocity>(), deltaTime);
        moveTowardsTarget(agents.get<Position>(), agents.get<Velocity>(),
                          agents.get<Target>(), deltaTime);
        emitParticles(emitters.get<simulation::ObjectId>(), emitters.get<Position>(),
                      emitters.get<SpawnTimer>(), emitters.get<EmissionSettings>(),
                      deltaTime, spawnBuffer);

        updateLifetimes(particles, deltaTime);
        updateLifetimes(projectiles, deltaTime);
        updateLifetimes(obstacles, deltaTime);
        updateLifetimes(agents, deltaTime);
        updateLifetimes(emitters, deltaTime);
        processSpawnBuffer();
    }

    void ECSSimulation::processSpawnBuffer() {
        std::ranges::sort(spawnBuffer, {}, &simulation::SpawnRequest::emitterId);
        for (const auto& request : spawnBuffer) {
            for (std::size_t i = 0; i < request.count; ++i) {
                particles.append(idGenerator.generate(), {request.position},
                                 {request.lifetime}, {request.velocity});
            }
        }
        spawnBuffer.clear();
    }

    void ECSSimulation::clear() {
        particles.clear();
        projectiles.clear();
        obstacles.clear();
        agents.clear();
        emitters.clear();
        spawnBuffer.clear();
        idGenerator.reset();
    }

    std::size_t ECSSimulation::getObjectCount() const {
        return particles.size() + projectiles.size() + obstacles.size() + agents.size() + emitters.size();
    }

    std::vector<simulation::ObjectState> ECSSimulation::snapshot() const {
        std::vector<simulation::ObjectState> result;
        result.reserve(getObjectCount());

        const auto append = [&result]<simulation::ObjectType Type, class... Components>(
            const Archetype<Type, Components...>& table
        ) {
            using simulation::ObjectType;
            for (std::size_t i = 0; i < table.size(); ++i) {
                simulation::ObjectState state{
                    .id = table.template get<simulation::ObjectId>()[i],
                    .type = Type,
                    .position = table.template get<Position>()[i].value,
                    .lifetime = table.template get<Lifetime>()[i].remaining
                };
                if constexpr (Type == ObjectType::Particle || Type == ObjectType::Projectile ||
                              Type == ObjectType::Agent) {
                    state.velocity = table.template get<Velocity>()[i].value;
                }
                if constexpr (Type == ObjectType::Agent) {
                    const auto& target = table.template get<Target>()[i];
                    state.targetPosition = target.position;
                    state.moveSpeed = target.speed;
                }
                if constexpr (Type == ObjectType::Emitter) {
                    const auto& timer = table.template get<SpawnTimer>()[i];
                    const auto& settings = table.template get<EmissionSettings>()[i];
                    state.spawnInterval = timer.interval;
                    state.spawnElapsed = timer.elapsed;
                    state.particleVelocity = settings.velocity;
                    state.particleLifetime = settings.lifetime;
                }
                result.push_back(state);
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
