cmake_minimum_required(VERSION 3.30)
project(Lodestone.Viewer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(FILES
        include/Lodestone.Viewer/Visualizer.h
        src/Visualizer.cpp
)

add_library(Lodestone.Viewer ${FILES})

target_include_directories(Lodestone.Viewer
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(Lodestone.Viewer PRIVATE Lodestone.Minecraft.Java Lodestone.Conversion Lodestone.Level)

setupLinter(Lodestone.Viewer)