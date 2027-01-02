cmake_minimum_required(VERSION VERSION 3.30)
project(Lodestone.Minecraft.Console VERSION 1.0.0)
set(PROJECT_VERSION_DEV 1) # used for dev versions, otherwise blank

set(LODESTONE_PROJECT_DESCRIPTION "Minecraft: Legacy Console Edition converters")

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(FILES
        src/LodestoneLce.cpp
        include/Lodestone.Minecraft.Console/LodestoneLce.h

)

if (BUILD_SHARED_LIBS)
    add_library(Lodestone.Minecraft.Console SHARED ${FILES})
else ()
    add_library(Lodestone.Minecraft.Console STATIC ${FILES})
endif ()
target_include_directories(Lodestone.Minecraft.Console
        PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(Lodestone.Minecraft.Console PRIVATE Lodestone.Level Lodestone.Conversion nbt++ bio-cpp20)
target_link_libraries(Lodestone.Minecraft.Console PUBLIC Lodestone.Core Lodestone.Minecraft.Common Lodestone.Threading)

getGitHash(LODESTONE_MINECRAFT_CONSOLE_GIT_HASH)

addVersionDefinitions(Lodestone.Minecraft.Console LODESTONE_MINECRAFT_CONSOLE)
addVersionPart(PROJECT_VERSION_DEV_SUFFIX "-" "dev" "${PROJECT_VERSION_DEV}")
addVersionPart(PROJECT_VERSION_GIT_SUFFIX "+" "" "${LODESTONE_MINECRAFT_JAVA_GIT_HASH}")

# DEFINITIONS
target_compile_definitions(Lodestone.Minecraft.Console PUBLIC
        LODESTONE_MINECRAFT_CONSOLE_GIT_HASH="${LODESTONE_MINECRAFT_CONSOLE_GIT_HASH}"
        LODESTONE_MINECRAFT_CONSOLE_DEV_VERSION_STR="${PROJECT_VERSION_DEV_SUFFIX_RAW}"
        LODESTONE_MINECRAFT_CONSOLE_VERSION="${PROJECT_VERSION}${PROJECT_VERSION_DEV_SUFFIX}${PROJECT_VERSION_GIT_SUFFIX}"
)

option(ENABLE_RISKY_OPTIMIZATIONS "Enable risky optimizations" ON)
if (ENABLE_RISKY_OPTIMIZATIONS STREQUAL ON)
    target_compile_definitions(Lodestone.Minecraft.Console PRIVATE USE_RISKY_OPTIMIZATIONS)
endif ()
unset(ENABLE_RISKY_OPTIMIZATIONS CACHE)

setupLinter(Lodestone.Minecraft.Console)
setupDoxygen()
