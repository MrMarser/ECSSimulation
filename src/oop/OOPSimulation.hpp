#pragma once

#include "simulation/ISimulation.hpp"
#include "GameObject.hpp"

namespace OOP {
    class OOPSimulation final : public ISimulation {
    private:
        std::vector<std::unique_ptr<GameObject>> objects;

    public:
        void initialize(
            std::span<const ObjectState> initialObjects
        ) override;

        void update(float deltaTime) override;

        std::size_t getObjectCount() const override;

        std::vector<ObjectState> snapshot() const override;
    };
}
