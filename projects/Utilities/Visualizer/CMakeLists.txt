cmake_minimum_required(VERSION 3.30)
project(Lodestone.Visualizer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(FILES
        include/Lodestone.Visualizer/Visualizer.h
        src/Visualizer.cpp
)

add_library(Lodestone.Visualizer ${FILES})

target_include_directories(Lodestone.Visualizer
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(Lodestone.Visualizer PRIVATE Lodestone.Minecraft.Java Lodestone.Conversion Lodestone.Level)

setupLinter(Lodestone.Visualizer)