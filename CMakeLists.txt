cmake_minimum_required(VERSION 3.16)

project(DeepTrainerLib LANGUAGES CXX)

# Use a conservative C++ standard compatible with the original codebase
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build the StaticGraph variant
file(GLOB_RECURSE DT_STATICGRAPH_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/StaticGraph/*.cpp"
)
file(GLOB_RECURSE DT_STATICGRAPH_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/StaticGraph/*.h"
)

add_library(DeepTrainerLib.StaticGraph STATIC
    ${DT_STATICGRAPH_SOURCES}
    ${DT_STATICGRAPH_HEADERS}
)

target_include_directories(DeepTrainerLib.StaticGraph
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/StaticGraph"
)

set_target_properties(DeepTrainerLib.StaticGraph PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    OUTPUT_NAME "DeepTrainerLib.StaticGraph"
)

# Build the DynamicGraph variant
file(GLOB_RECURSE DT_DYNAMICGRAPH_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/DynamicGraph/*.cpp"
)
file(GLOB_RECURSE DT_DYNAMICGRAPH_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/DynamicGraph/*.h"
)

add_library(DeepTrainerLib.DynamicGraph STATIC
    ${DT_DYNAMICGRAPH_SOURCES}
    ${DT_DYNAMICGRAPH_HEADERS}
)

target_include_directories(DeepTrainerLib.DynamicGraph
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/DeepTrainerLib/DynamicGraph"
)

set_target_properties(DeepTrainerLib.DynamicGraph PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    OUTPUT_NAME "DeepTrainerLib.DynamicGraph"
)

# Windows-specific settings
if(MSVC)
    target_compile_definitions(DeepTrainerLib.StaticGraph PUBLIC DEEPTRAINER_API= NOMINMAX PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_definitions(DeepTrainerLib.DynamicGraph PUBLIC DEEPTRAINER_API= NOMINMAX PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()


# Aggregate target to build both variants at once
add_custom_target(DeepTrainerLib
    DEPENDS
        DeepTrainerLib.StaticGraph
        DeepTrainerLib.DynamicGraph
)

# Optional Qt tester app
option(BUILD_QT_TESTER "Build Qt tester app" OFF)
if(BUILD_QT_TESTER)
    add_subdirectory(DeepTrainerTester/QT)
endif()


include(CTest)
if(BUILD_TESTING)
    foreach(graph StaticGraph DynamicGraph)
        add_executable(Test${graph} DeepTrainerLibTest/MatrixTest.cpp)
        target_link_libraries(Test${graph} PRIVATE DeepTrainerLib.${graph})
        add_test(NAME ${graph} COMMAND Test${graph})
        set_tests_properties(${graph} PROPERTIES TIMEOUT 30)
    endforeach()
    target_compile_definitions(TestDynamicGraph PRIVATE TEST_DYNAMIC_GRAPH)
    set(bridge DeepTrainerTester/MacOS/Sources/DeepTrainerBridge)
    target_sources(TestStaticGraph PRIVATE ${bridge}/DeepTrainerBridge.cpp)
    target_include_directories(TestStaticGraph PRIVATE ${bridge}/include)
endif()
