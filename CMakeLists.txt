cmake_minimum_required(VERSION 3.22)
project(renderer-demo VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Conan manages Vulkan and ITK; Qt comes from the system (Homebrew)
list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qtbase")

find_package(Vulkan REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(ITK REQUIRED)
find_package(Eigen3 REQUIRED NO_MODULE)
find_package(doctest REQUIRED)
include(CTest)

# ── Shader compilation ────────────────────────────────────────────────────────
find_program(GLSLC glslc REQUIRED)

set(SHADER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/shaders")
set(SHADER_OUT "${CMAKE_CURRENT_BINARY_DIR}/shaders")
file(MAKE_DIRECTORY "${SHADER_OUT}")

add_custom_command(
    OUTPUT  "${SHADER_OUT}/volume_vert.spv.h"
    COMMAND "${GLSLC}" -fshader-stage=vert "${SHADER_SRC}/volume.vert"
            -mfmt=num -o "${SHADER_OUT}/volume_vert.spv.h"
    DEPENDS "${SHADER_SRC}/volume.vert"
    COMMENT "Compiling volume.vert"
)
add_custom_command(
    OUTPUT  "${SHADER_OUT}/volume_frag.spv.h"
    COMMAND "${GLSLC}" -fshader-stage=frag "${SHADER_SRC}/volume.frag"
            -mfmt=num -o "${SHADER_OUT}/volume_frag.spv.h"
    DEPENDS "${SHADER_SRC}/volume.frag"
    COMMENT "Compiling volume.frag"
)
add_custom_target(shaders DEPENDS
    "${SHADER_OUT}/volume_vert.spv.h"
    "${SHADER_OUT}/volume_frag.spv.h"
)

# ── Executable ────────────────────────────────────────────────────────────────
add_executable(renderer-demo
    src/main.cpp
    src/ClearVulkanWindow.cpp
    src/MainWindow.cpp
    src/VulkanWindow.cpp
    src/VolumeRenderer.cpp
    src/VolumeLoader.cpp
)

add_dependencies(renderer-demo shaders)

target_include_directories(renderer-demo PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}"   # for #include "shaders/volume_vert.spv.h"
)

target_link_libraries(renderer-demo PRIVATE
    Vulkan::Vulkan
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    ${ITK_LIBRARIES}
    Eigen3::Eigen
)

if(BUILD_TESTING)
    add_executable(volume-loader-tests
        tests/VolumeLoaderTests.cpp
        src/VolumeLoader.cpp
    )
    target_include_directories(volume-loader-tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )
    target_link_libraries(volume-loader-tests PRIVATE
        doctest::doctest
        ${ITK_LIBRARIES}
    )
    target_compile_definitions(volume-loader-tests PRIVATE
        TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
    )
    add_test(NAME volume-loader-tests COMMAND volume-loader-tests)

    add_executable(vulkan-smoke-tests
        tests/VulkanSmokeTests.cpp
    )
    target_link_libraries(vulkan-smoke-tests PRIVATE
        doctest::doctest
        Vulkan::Vulkan
    )
    add_test(NAME vulkan-smoke-tests COMMAND vulkan-smoke-tests)

    find_program(SPIRV_VAL spirv-val REQUIRED)
    add_test(NAME shader-validation
        COMMAND "${CMAKE_COMMAND}"
            "-DGLSLC=${GLSLC}"
            "-DSPIRV_VAL=${SPIRV_VAL}"
            "-DSHADER_SRC=${SHADER_SRC}"
            "-DSHADER_TMP=${CMAKE_CURRENT_BINARY_DIR}/shader-validation"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ValidateShaders.cmake"
    )
endif()
