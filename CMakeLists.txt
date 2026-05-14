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

add_executable(renderer-demo
    src/main.cpp
)

target_link_libraries(renderer-demo PRIVATE
    Vulkan::Vulkan
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    ${ITK_LIBRARIES}
    Eigen3::Eigen
)
