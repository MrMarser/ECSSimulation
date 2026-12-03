#pragma once

#include "SimulationTypes.hpp"
#include <cstddef>
#include <span>
#include <vector>

namespace simulation {
    // Input contract: valid object types, unique IDs among live objects,
    // positive lifetimes (or +infinity), finite coordinates and speeds,
    // nonnegative Agent moveSpeed, and finite positive deltaTime.
    // External IDs have bit 63 clear; internal emissions use bit 63 set.
    // External IDs must be unique among live objects; snapshot order is unspecified.
    // initialize/clear reset the internal ID generator. Snapshot is not a restore format.
    // Emitter: finite interval > 0, 0 <= elapsed < interval, positive particle
    // lifetime (or +infinity), finite particle velocity, bounded emissions per step.
    // Spawn requests are processed by ascending emitter ID after updating and removing
    // old objects. New particles begin updating on the following step.
    // Inputs and intermediate arithmetic must be within representable range.
    // Obstacle velocity is ignored; unused type-specific fields retain DTO defaults in snapshots.
    class ISimulation {
    public:
        virtual ~ISimulation() = default;
        virtual void initialize(std::span<const ObjectState> initialObjects) = 0;
        virtual void spawn(std::span<const ObjectState> newObjects) = 0;
        virtual void update(float deltaTime) = 0;
        virtual void clear() = 0;
        [[nodiscard]] virtual std::size_t getObjectCount() const = 0;
        [[nodiscard]] virtual std::vector<ObjectState> snapshot() const = 0;
    };
}
