#pragma once

#include <limits>

namespace oop {
    struct Lifetime {
        float remaining = std::numeric_limits<float>::infinity();

        void update(float deltaTime) noexcept {
            remaining -= deltaTime;
        }

        [[nodiscard]] bool isAlive() const noexcept {
            return remaining > 0.0f;
        }
    };
}
