#include "ContiguousSimulation.hpp"

#include <algorithm>

namespace oop_contiguous {
    void ContiguousSimulation::initialize(
        std::span<const simulation::ObjectState> initialObjects
    ) {
        const auto particleCount = std::ranges::count(
            initialObjects, simulation::ObjectType::Particle,
            &simulation::ObjectState::type
        );
        const auto projectileCount = std::ranges::count(
            initialObjects, simulation::ObjectType::Projectile,
            &simulation::ObjectState::type
        );

        particles.clear();
        projectiles.clear();
        particles.reserve(particleCount);
        projectiles.reserve(projectileCount);

        for (const auto& state : initialObjects) {
            switch (state.type) {
                case simulation::ObjectType::Particle:
                    particles.emplace_back(state);
                    break;
                case simulation::ObjectType::Projectile:
                    projectiles.emplace_back(state);
                    break;
            }
        }
    }

    void ContiguousSimulation::update(float deltaTime) {
        for (auto& particle : particles) {
            particle.update(deltaTime);
        }

        for (auto& projectile : projectiles) {
            projectile.update(deltaTime);
        }

        const auto expired = [](const auto& object) {
            return !object.isAlive();
        };
        std::erase_if(particles, expired);
        std::erase_if(projectiles, expired);
    }

    std::size_t ContiguousSimulation::getObjectCount() const {
        return particles.size() + projectiles.size();
    }

    std::vector<simulation::ObjectState> ContiguousSimulation::snapshot() const {
        std::vector<simulation::ObjectState> result;
        result.reserve(getObjectCount());

        for (const auto& particle : particles) {
            result.push_back(particle.getState());
        }

        for (const auto& projectile : projectiles) {
            result.push_back(projectile.getState());
        }

        return result;
    }
}
