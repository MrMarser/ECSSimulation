/*
    Источник периодически создающий частицы
*/
#pragma once

#include "oop/GameObject.hpp"
#include "oop/components/SpawnTimer.hpp"
#include "oop/components/EmissionSettings.hpp"

#include "simulation/SimulationTypes.hpp"
#include "simulation/SpawnRequest.hpp"

#include <vector>

namespace oop {

    class Emitter final : public GameObject {
    private:
        simulation::Vector2 position;

        SpawnTimer spawnTimer;
        EmissionSettings emissionSettings;

    public:
        explicit Emitter(
            const simulation::ObjectState& state
        ) noexcept
            : GameObject(state),
              position(state.position),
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
        ) override {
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
        simulation::ObjectState getState() const noexcept override {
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
