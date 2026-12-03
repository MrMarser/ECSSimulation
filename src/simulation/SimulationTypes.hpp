#pragma once

#include <cstdint>
#include <limits>

namespace simulation {
    using ObjectId = std::uint64_t;

    struct Vector2 {
        float x = 0.0f;
        float y = 0.0f;
    };

    enum class ObjectType {
        Particle,
        Projectile,
        Obstacle,
        Agent,
        Emitter
    };

    struct ObjectState {
        ObjectId id{};
        ObjectType type = ObjectType::Particle;
        Vector2 position{};
        Vector2 velocity{};
        float lifetime = std::numeric_limits<float>::infinity();
        Vector2 targetPosition{};
        float moveSpeed = 0.0f;
        float spawnInterval = 0.1f;
        double spawnElapsed = 0.0;
        Vector2 particleVelocity{};
        float particleLifetime = 2.0f;
    };
}
