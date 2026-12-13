#pragma once

#include "components/Components.hpp"
#include <cstddef>
#include <tuple>
#include <vector>

namespace ecs {
    // Один индекс во всех массивах соответствует одной сущности.
    template<simulation::ObjectType Type, class... Components>
    class Archetype {
    private:
        std::tuple<std::vector<Components>...> columns;

    public:
        static constexpr auto type = Type;

        template<class T>
        [[nodiscard]] auto& get() noexcept {
            return std::get<std::vector<T>>(columns);
        }

        template<class T>
        [[nodiscard]] const auto& get() const noexcept {
            return std::get<std::vector<T>>(columns);
        }

        [[nodiscard]] std::size_t size() const noexcept {
            return get<simulation::ObjectId>().size();
        }

        void reserve(std::size_t count) {
            (get<Components>().reserve(count), ...);
        }

        void append(Components... values) {
            if (((size() == get<Components>().capacity()) || ...)) {
                reserve(size() == 0 ? 1 : size() * 2);
            }
            (get<Components>().push_back(values), ...);
        }

        void erase(std::size_t index) noexcept {
            ((get<Components>()[index] = get<Components>().back()), ...);
            (get<Components>().pop_back(), ...);
        }

        void clear() noexcept {
            (get<Components>().clear(), ...);
        }
    };

    template<simulation::ObjectType Type, class... Extra>
    using ObjectTable = Archetype<Type, simulation::ObjectId, Position, Lifetime, Extra...>;
}
