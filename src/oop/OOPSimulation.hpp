#pragma once

#include "simulation/ISimulation.hpp"
#include "GameObject.hpp"
#include <memory>

namespace oop {
    class OOPSimulation final : public simulation::ISimulation {
    private:
        std::vector<std::unique_ptr<GameObject>> objects;

    public:
        void initialize(
            std::span<const simulation::ObjectState> initialObjects
        ) override;

        void update(float deltaTime) override;

        std::size_t getObjectCount() const override;

        std::vector<simulation::ObjectState> snapshot() const override;
    };
}
