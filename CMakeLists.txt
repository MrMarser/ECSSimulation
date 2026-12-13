cmake_minimum_required(VERSION 3.20)

project(ECSSimulation LANGUAGES CXX)

add_executable(ECSSimulation
    src/main.cpp
    src/oop/OOPSimulation.cpp
    src/oop_contiguous/ContiguousSimulation.cpp
    src/ecs/ECSSimulation.cpp
    src/oop_contiguous/components/SpawnTimer.hpp
    src/simulation/SpawnRequest.hpp
    src/simulation/ObjectIdGenerator.hpp
)

target_compile_features(ECSSimulation PRIVATE cxx_std_20)

set_target_properties(ECSSimulation PROPERTIES
    CXX_EXTENSIONS OFF
)

target_include_directories(ECSSimulation PRIVATE src)

include(CTest)
if(BUILD_TESTING)
    add_executable(SimulationParity
        tests/SimulationParity.cpp
        src/ecs/ECSSimulation.cpp
        src/oop/OOPSimulation.cpp
        src/oop_contiguous/ContiguousSimulation.cpp
    )
    target_compile_features(SimulationParity PRIVATE cxx_std_20)
    set_target_properties(SimulationParity PROPERTIES CXX_EXTENSIONS OFF)
    target_include_directories(SimulationParity PRIVATE src)
    add_test(NAME SimulationParity COMMAND SimulationParity)
endif()

add_executable(SimulationBenchmark
    benchmarks/SimulationBenchmark.cpp
    src/ecs/ECSSimulation.cpp
    src/oop/OOPSimulation.cpp
    src/oop_contiguous/ContiguousSimulation.cpp
)
target_compile_features(SimulationBenchmark PRIVATE cxx_std_20)
set_target_properties(SimulationBenchmark PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(SimulationBenchmark PRIVATE src)
