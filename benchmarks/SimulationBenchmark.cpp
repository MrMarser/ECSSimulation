#include "ecs/ECSSimulation.hpp"
#include "oop/OOPSimulation.hpp"
#include "oop_contiguous/ContiguousSimulation.hpp"
#include "simulation/SimulationConstants.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace {
    using namespace simulation;
    using Clock = std::chrono::steady_clock;
    using Nanoseconds = std::chrono::duration<double, std::nano>;

    struct Implementation {
        std::string_view name;
        std::unique_ptr<ISimulation> (*create)();
    };

    template<class T>
    std::unique_ptr<ISimulation> createSimulation() {
        return std::make_unique<T>();
    }

    constexpr Implementation implementations[] = {
        {"classic_oop", createSimulation<oop::OOPSimulation>},
        {"contiguous_oop", createSimulation<oop_contiguous::ContiguousSimulation>},
        {"ecs", createSimulation<ecs::ECSSimulation>}
    };

    std::vector<ObjectState> makeScene(std::string_view scene, std::size_t count) {
        constexpr ObjectType mixed[] = {
            ObjectType::Particle, ObjectType::Projectile, ObjectType::Obstacle, ObjectType::Agent
        };
        std::vector<ObjectState> states(count);
        for (std::size_t i = 0; i < count; ++i) {
            auto& state = states[i];
            state.id = i + 1;
            state.position = {float(i % 97), float(i % 53)};
            state.velocity = {float(i % 7), float(i % 11)};
            state.targetPosition = {10000, 8000};
            state.moveSpeed = 5;
            if (scene == "obstacles") state.type = ObjectType::Obstacle;
            if (scene == "agents") state.type = ObjectType::Agent;
            if (scene == "mixed") state.type = mixed[i % 4];
            if (scene == "emission") {
                if (i % 10 == 0) {
                    state.type = ObjectType::Emitter;
                    state.spawnInterval = fixedDeltaTime;
                    state.particleLifetime = 8 * fixedDeltaTime;
                    state.particleVelocity = {2, 4};
                } else {
                    state.lifetime = float(i % 10) * fixedDeltaTime;
                }
            }
        }
        return states;
    }

    struct Sample {
        double initNs;
        double stepNs;
        std::size_t finalCount;
    };

    Sample measure(const Implementation& impl, std::span<const ObjectState> states, int steps) {
        auto world = impl.create();
        const auto start = Clock::now();
        world->initialize(states);
        const auto initialized = Clock::now();
        for (int step = 0; step < steps; ++step) {
            world->update(fixedDeltaTime);
        }
        const auto end = Clock::now();
        return {
            Nanoseconds(initialized - start).count(),
            Nanoseconds(end - initialized).count() / steps,
            world->getObjectCount()
        };
    }

    double median(std::array<double, 6> samples) {
        std::ranges::sort(samples);
        return (samples[2] + samples[3]) / 2;
    }

    void benchmark(std::string_view scene, std::size_t count, std::ostream& raw, std::ostream& summary) {
        const auto states = makeScene(scene, count);
        const int steps = count < 100 ? 10000 : count < 1000 ? 1000 : 60;
        for (const auto& impl : implementations) {
            measure(impl, states, 10);
        }

        std::array<int, 3> order{0, 1, 2};
        std::array<double, 6> init[3], step[3];
        std::size_t finalCount = 0;
        int run = 0;
        do {
            for (int index : order) {
                const auto& impl = implementations[index];
                const auto sample = measure(impl, states, steps);
                if (run == 0 && index == 0) finalCount = sample.finalCount;
                if (sample.finalCount != finalCount) {
                    throw std::runtime_error("Final entity counts differ");
                }
                init[index][run] = sample.initNs;
                step[index][run] = sample.stepNs;
                raw << scene << ',' << count << ',' << impl.name << ',' << run + 1 << ','
                    << steps << ',' << finalCount << ',' << sample.initNs << ',' << sample.stepNs << '\n';
            }
            ++run;
        } while (std::next_permutation(order.begin(), order.end()));

        for (int index = 0; index < 3; ++index) {
            summary << scene << ',' << count << ',' << implementations[index].name << ','
                    << steps << ',' << finalCount << ',' << median(init[index]) << ','
                    << median(step[index]) << ',' << median(step[0]) / median(step[index]) << '\n';
        }
    }
}

int main(int argc, char** argv) {
    const std::filesystem::path directory = argc > 1 ? argv[1] : "results";
    std::filesystem::create_directories(directory);
    std::ofstream raw, summary;
    raw.exceptions(std::ios::failbit | std::ios::badbit);
    summary.exceptions(std::ios::failbit | std::ios::badbit);
    raw.open(directory / "runs.csv");
    summary.open(directory / "summary.csv");
    raw.precision(12);
    summary.precision(12);
    raw << "scenario,initial_count,implementation,run,steps,final_count,init_ns,mean_step_ns\n";
    summary << "scenario,initial_count,implementation,steps,final_count,median_init_ns,median_step_ns,speedup_vs_classic\n";
    for (auto scene : {"particles", "obstacles", "agents", "mixed", "emission"}) {
        for (auto count : {10, 100, 1000, 10000, 100000, 300000}) {
            benchmark(scene, count, raw, summary);
            std::cout << scene << ' ' << count << std::endl;
        }
    }
    raw.close();
    summary.close();
}
