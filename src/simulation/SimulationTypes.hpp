#pragma once

namespace simulation {
    struct Vector2 {
        float x = 0.0f;
        float y = 0.0f;
    };

    enum class ObjectType {
        Particle,
        Projectile
    };

    struct ObjectState {
        ObjectType type;
        Vector2 position;
        Vector2 velocity;
        float lifetime = -1.0f;
    };
}