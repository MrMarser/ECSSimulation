#pragma once

#include "SimulationTypes.hpp"
#include <cstddef>
#include <span>
#include <vector>

namespace simulation {
    class ISimulation {
    public:
        virtual ~ISimulation() = default;

        virtual void initialize(
            std::span<const ObjectState> objects
        ) = 0;

        virtual void update(float deltaTime) = 0;

        virtual std::size_t getObjectCount() const = 0;

        virtual std::vector<ObjectState> snapshot() const = 0;
    };
}