#include "OOPSimulation.hpp"
#include <vector>
#include "Particle.hpp"
#include "Projectile.hpp"

namespace OOP {
    void OOPSimulation::initialize(
        std::span<const ObjectState> initialObjects
    ) {
        objects.clear();
        objects.reserve(initialObjects.size());

        for (const auto& state : initialObjects) {
            switch (state.type) {
                case ObjectType::Particle:
                    objects.push_back(
                        std::make_unique<Particle>(state)
                    );
                    break;

                case ObjectType::Projectile:
                    objects.push_back(
                        std::make_unique<Projectile>(state)
                    );
                    break;
            }
        }
    }

    void OOPSimulation::update(float deltaTime) {
        for (auto& object : objects) {
            object->update(deltaTime);
        }

        std::erase_if(objects, [](const auto& object) {
            return !object->isAlive();
        });
    }

    std::size_t OOPSimulation::getObjectCount() const {
        return objects.size();
    }

    std::vector<ObjectState> OOPSimulation::snapshot() const {
        std::vector<ObjectState> result;

        result.reserve(objects.size());

        for (const auto& object : objects) {
            result.push_back(object->getState());
        }

        return result;
    }
}