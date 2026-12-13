#pragma once

#include "ecs/Archetype.hpp"

namespace ecs {
    template<simulation::ObjectType Type, class... Components>
    void updateLifetimes(Archetype<Type, Components...>& table, float deltaTime) noexcept {
        auto& lifetimes = table.template get<Lifetime>();
        for (auto& lifetime : lifetimes) {
            lifetime.remaining -= deltaTime;
        }

        // При удалении на место истёкшей сущности перемещается последняя.
        for (std::size_t i = lifetimes.size(); i > 0; --i) {
            if (lifetimes[i - 1].remaining <= 0.0f) {
                table.erase(i - 1);
            }
        }
    }
}
