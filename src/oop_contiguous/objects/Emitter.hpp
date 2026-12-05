/*
    Источник периодически создающий частицы
*/
#pragma once

#include "oop_contiguous/components/Lifetime.hpp"
#include "oop_contiguous/components/SpawnTimer.hpp"
#include "oop_contiguous/components/EmissionSettings.hpp"

#include "simulation/SimulationTypes.hpp"
#include "simulation/SpawnRequest.hpp"

#include <vector>

namespace oop_contiguous {

    class Emitter {
    private:
        simulation::ObjectId id;
        simulation::Vector2 position;

        Lifetime lifetime;
        SpawnTimer spawnTimer;
        EmissionSettings emissionSettings;

    public:
        explicit Emitter(
            const simulation::ObjectState& state
        ) noexcept
            : id(state.id),
              position(state.position),
              lifetime{state.lifetime},
              spawnTimer{
                  state.spawnInterval,
                  state.spawnElapsed
              },
              emissionSettings{
                  state.particleVelocity,
                  state.particleLifetime
              } {}

        void update(
            float deltaTime,
            std::vector<simulation::SpawnRequest>& spawnBuffer
        ) {
            const auto count = spawnTimer.update(deltaTime);

            if (count > 0) {
                spawnBuffer.push_back({
                    .emitterId = id,
                    .position = position,
                    .velocity = emissionSettings.velocity,
                    .lifetime = emissionSettings.lifetime,
                    .count = count
                });
            }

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
                .type = simulation::ObjectType::Emitter,
                .position = position,
                .lifetime = lifetime.remaining,
                .spawnInterval = spawnTimer.interval,
                .spawnElapsed = spawnTimer.elapsed,
                .particleVelocity = emissionSettings.velocity,
                .particleLifetime = emissionSettings.lifetime
            };
        }
    };

}