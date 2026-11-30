#include "oop/OOPSimulation.hpp"
#include <iostream>
#include <vector>

using namespace oop;

int main() {
    const std::vector<simulation::ObjectState> initialObjects = {
        {
            simulation::ObjectType::Particle,
            {0, 0},
            {10, 10},
            2.0f
        },
        {
            simulation::ObjectType::Projectile,
            {0, 0},
            {20, 0},
            0.5f
        }
    };

    OOPSimulation simulation;
    simulation.initialize(initialObjects);

    std::cout << "Initial objects: "
              << simulation.getObjectCount()
              << '\n';

    constexpr float deltaTime = 1.0f / 60.0f;

    for (int frame = 0; frame < 60; ++frame) {
        simulation.update(deltaTime);
    }

    std::cout << "Remaining objects: "
              << simulation.getObjectCount()
              << '\n';

    for (const auto& state : simulation.snapshot()) {
        std::cout << "Position: "
                  << state.position.x << ", "
                  << state.position.y << '\n';
    }
}