#pragma once

#include <vector>
#include <span>
#include <cstddef>

#include "Particle.hpp"
#include "Projectile.hpp"
#include "simulation/ISimulation.hpp"

namespace oop_contiguous {
    class ContiguousSimulation final : public simulation::ISimulation {
    private:
        std::vector<Particle> particles;
        std::vector<Projectile> projectiles;

    public:
        void initialize(
            std::span<const simulation::ObjectState> initialObjects
        ) override;

        void update(float deltaTime) override;

        std::size_t getObjectCount() const override;

        std::vector<simulation::ObjectState> snapshot() const override;
    };
}
