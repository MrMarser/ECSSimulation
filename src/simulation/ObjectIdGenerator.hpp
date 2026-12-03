#pragma once
#include "SimulationTypes.hpp"
#include <stdexcept>

namespace simulation {
    class ObjectIdGenerator {
    private:
        static constexpr ObjectId internalBit = ObjectId{1} << 63;
        ObjectId counter = 0;
    public:
        [[nodiscard]] static constexpr bool isInternal(ObjectId id) noexcept {
            return (id & internalBit) != 0;
        }
        [[nodiscard]] ObjectId generate() {
            if (counter == internalBit) {
                throw std::overflow_error("Object ID space exhausted");
            }
            return internalBit | counter++;
        }
        void reset() noexcept { counter = 0; }
    };
}
