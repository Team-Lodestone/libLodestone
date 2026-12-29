cmake_minimum_required(VERSION VERSION 3.30)
project(Lodestone.Minecraft.Java VERSION 1.2.6)
set(PROJECT_VERSION_DEV) # used for dev versions, otherwise blank

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

find_program(DOTNET_EXECUTABLE dotnet REQUIRED)

file(GLOB_RECURSE STAGE_CODEGEN_INPUTS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/stages/*.jsonc"
        "${CMAKE_CURRENT_SOURCE_DIR}/scripts/StageCodegen.cs"
)

set(STAGE_CODEGEN_OUTPUTS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Lodestone.Minecraft.Java/versioning/Version.Definitions.g.inl"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Lodestone.Minecraft.Java/versioning/Stage.Definitions.g.inl"
)

add_custom_command(
        OUTPUT ${STAGE_CODEGEN_OUTPUTS}
        COMMAND ${DOTNET_EXECUTABLE} run "${CMAKE_CURRENT_SOURCE_DIR}/scripts/StageCodegen.cs" "${CMAKE_CURRENT_SOURCE_DIR}/assets/stages" --output "${CMAKE_CURRENT_SOURCE_DIR}/include/Lodestone.Minecraft.Java/versioning"
        DEPENDS ${STAGE_CODEGEN_INPUTS}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/scripts"
        COMMENT "Generating version and stage definitions..."
        VERBATIM
)

add_custom_target(StageCodegen ALL
        DEPENDS ${STAGE_CODEGEN_OUTPUTS}
)


set(FILES
        include/Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h
        src/classic/minev1/MineV1LevelIo.cpp
        src/LodestoneJava.cpp
        include/Lodestone.Minecraft.Java/LodestoneJava.h
        src/classic/minev2/MineV2LevelIo.cpp
        include/Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2LevelIo.h
        src/classic/minev2/MineV2World.cpp
        include/Lodestone.Minecraft.Java/classic/minev2/MineV2World.h
        src/indev/McLevelLevelIo.cpp
        include/Lodestone.Minecraft.Java/conversion/indev/McLevelLevelIo.h
        src/classic/minev2/MineV2WorldIo.cpp
        include/Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2WorldIo.h
        src/mcregion/chunk/McRegionChunkIo.cpp
        include/Lodestone.Minecraft.Java/conversion/mcregion/McRegionChunkIo.h
        src/mcregion/chunk/McRegionChunk.cpp
        include/Lodestone.Minecraft.Java/mcregion/McRegionChunk.h
        src/mcregion/region/McRegionRegionIo.cpp
        include/Lodestone.Minecraft.Java/conversion/mcregion/McRegionRegionIo.h
        include/Lodestone.Minecraft.Java/Identifiers.h
        src/mcregion/world/McRegionWorldIo.cpp
        include/Lodestone.Minecraft.Java/conversion/mcregion/McRegionWorldIo.h
        src/mcregion/world/McRegionWorld.cpp
        include/Lodestone.Minecraft.Java/mcregion/McRegionWorld.h
        src/mcregion/region/McRegionRegion.cpp
        include/Lodestone.Minecraft.Java/mcregion/McRegionRegion.h
        src/mcregion/player/McRegionPlayer.cpp
        include/Lodestone.Minecraft.Java/mcregion/McRegionPlayer.h
        src/mcregion/player/McRegionPlayerIo.cpp
        include/Lodestone.Minecraft.Java/conversion/mcregion/McRegionPlayerIo.h
        include/Lodestone.Minecraft.Java/conversion/classic/minev2/options/MineV2WorldWriteOptions.h
        include/Lodestone.Minecraft.Java/alpha/AlphaWorld.h
        src/alpha/world/AlphaWorld.cpp
        src/alpha/world/AlphaWorldIo.cpp
        include/Lodestone.Minecraft.Java/conversion/alpha/AlphaWorldIo.h
        src/alpha/player/AlphaPlayer.cpp
        include/Lodestone.Minecraft.Java/alpha/AlphaPlayer.h
        src/alpha/player/AlphaPlayerIo.cpp
        include/Lodestone.Minecraft.Java/conversion/alpha/AlphaPlayerIo.h
        include/Lodestone.Minecraft.Java/anvil/jungle/JungleAnvilChunk.h
        src/anvil/jungle/chunk/JungleAnvilChunkIo.cpp
        include/Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilChunkIo.h
        include/Lodestone.Minecraft.Java/anvil/jungle/JungleAnvilRegion.h
        src/anvil/jungle/region/JungleAnvilRegion.cpp
        include/Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilRegionIo.h
        src/anvil/jungle/region/JungleAnvilRegionIo.cpp
        src/anvil/jungle/world/JungleAnvilWorld.cpp
        include/Lodestone.Minecraft.Java/anvil/jungle/JungleAnvilWorld.h
        src/anvil/jungle/world/JungleAnvilWorldIo.cpp
        include/Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilWorldIo.h
        include/Lodestone.Minecraft.Java/GeneratorTypes.h
        src/GeneratorTypes.cpp
        include/Lodestone.Minecraft.Java/alpha/AlphaLevelData.h
        src/mcregion/world/data/McRegionLevelData.cpp
        include/Lodestone.Minecraft.Java/mcregion/McRegionLevelData.h
        src/alpha/world/data/AlphaLevelData.cpp
        include/Lodestone.Minecraft.Java/conversion/mcregion/McRegionLevelDataIo.h
        src/infdev/world/InfdevWorld.cpp
        include/Lodestone.Minecraft.Java/infdev/InfdevWorld.h
        src/infdev/world/data/InfdevLevelData.cpp
        include/Lodestone.Minecraft.Java/infdev/InfdevLevelData.h
        src/infdev/player/InfdevPlayer.cpp
        include/Lodestone.Minecraft.Java/infdev/InfdevPlayer.h
        src/infdev/player/InfdevPlayerIo.cpp
        include/Lodestone.Minecraft.Java/conversion/infdev/InfdevPlayerIo.h
        src/infdev/world/InfdevWorldIo.cpp
        include/Lodestone.Minecraft.Java/conversion/infdev/InfdevWorldIo.h
        src/infdev/zone/InfdevZoneIo.cpp
        include/Lodestone.Minecraft.Java/conversion/infdev/InfdevZoneIo.h
        src/infdev/zone/InfdevZone.cpp
        include/Lodestone.Minecraft.Java/infdev/InfdevZone.h
        src/infdev/chunk/InfdevChunk.cpp
        include/Lodestone.Minecraft.Java/infdev/InfdevChunk.h
        src/infdev/chunk/InfdevChunkIo.cpp
        include/Lodestone.Minecraft.Java/conversion/infdev/InfdevChunkIo.h
        src/alpha/AlphaLevelDataIo.cpp
        include/Lodestone.Minecraft.Java/conversion/alpha/AlphaLevelDataIo.h
        src/indev/McLevelLevelDataIo.cpp
        include/Lodestone.Minecraft.Java/conversion/indev/McLevelLevelDataIo.h
        include/Lodestone.Minecraft.Java/io/JavaIODelegate.h
        src/io/JavaIODelegate.cpp
        include/Lodestone.Minecraft.Java/io/JavaIOVersionResolver.h
        include/Lodestone.Minecraft.Java/registrar/ClassicBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/PreClassicBlockRuleRegistrar.h

        include/Lodestone.Minecraft.Java/block/data/NumericBlockData.h
        include/Lodestone.Minecraft.Java/block/data/ClassicBlockData.h
        src/block/data/ClassicBlockData.cpp
        include/Lodestone.Minecraft.Java/block/data/FlattenedBlockData.h
        src/block/data/FlattenedBlockData.cpp
        src/block/data/NumericBlockData.cpp
        src/block/data/ExtendedNumericBlockData.cpp
        include/Lodestone.Minecraft.Java/block/data/ExtendedNumericBlockData.h

        ${STAGE_CODEGEN_OUTPUTS}
        include/Lodestone.Minecraft.Java/versioning/History.h
        include/Lodestone.Minecraft.Java/versioning/Version.h
        include/Lodestone.Minecraft.Java/versioning/Version.Implementations.inl
        include/Lodestone.Minecraft.Java/versioning/Stage.h
        include/Lodestone.Minecraft.Java/versioning/Stage.Implementations.inl
)

if (NOT TARGET JavaObjectStreams)
    include(FetchContent)
    FetchContent_Declare(JavaObjectStreams
            GIT_REPOSITORY https://github.com/Team-Lodestone/JavaObjectStreams
            GIT_TAG        main
            GIT_PROGRESS   TRUE
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(JavaObjectStreams)
endif()

if (BUILD_SHARED_LIBS)
    add_library(Lodestone.Minecraft.Java SHARED ${FILES})
else()
    add_library(Lodestone.Minecraft.Java STATIC ${FILES})
endif()
target_include_directories(Lodestone.Minecraft.Java
        PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(Lodestone.Minecraft.Java PRIVATE Lodestone.Level Lodestone.Conversion nbt++ bio-cpp20 JavaObjectStreams)
target_link_libraries(Lodestone.Minecraft.Java PUBLIC Lodestone.Core Lodestone.Minecraft.Common Lodestone.Threading)
add_dependencies(Lodestone.Minecraft.Java StageCodegen)

getGitHash(LODESTONE_MINECRAFT_JAVA_GIT_HASH)

addVersionDefinitions(Lodestone.Minecraft.Java LODESTONE_MINECRAFT_JAVA)
addVersionPart(PROJECT_VERSION_DEV_SUFFIX "-" "dev" "${PROJECT_VERSION_DEV}")
addVersionPart(PROJECT_VERSION_GIT_SUFFIX "+" "" "${LODESTONE_MINECRAFT_JAVA_GIT_HASH}")

# DEFINITIONS
target_compile_definitions(Lodestone.Minecraft.Java PUBLIC
        LODESTONE_MINECRAFT_JAVA_GIT_HASH="${LODESTONE_MINECRAFT_JAVA_GIT_HASH}"
        LODESTONE_MINECRAFT_JAVA_DEV_VERSION_STR="${PROJECT_VERSION_DEV_SUFFIX_RAW}"
        LODESTONE_MINECRAFT_JAVA_VERSION="${PROJECT_VERSION}${PROJECT_VERSION_DEV_SUFFIX}${PROJECT_VERSION_GIT_SUFFIX}"
)

option(ENABLE_RISKY_OPTIMIZATIONS "Enable risky optimizations" ON)
if (ENABLE_RISKY_OPTIMIZATIONS STREQUAL ON)
    target_compile_definitions(Lodestone.Minecraft.Java PRIVATE USE_RISKY_OPTIMIZATIONS)
endif ()
unset(ENABLE_RISKY_OPTIMIZATIONS CACHE)

setupLinter(Lodestone.Minecraft.Java)
setupDoxygen()
