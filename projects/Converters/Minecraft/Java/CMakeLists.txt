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
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Lodestone.Minecraft.Java/versioning/History.g.h"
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
        # Core
        include/Lodestone.Minecraft.Java/LodestoneJava.h
        src/LodestoneJava.cpp
        include/Lodestone.Minecraft.Java/Identifiers.h
        include/Lodestone.Minecraft.Java/GeneratorTypes.h
        src/GeneratorTypes.cpp

        # Block Data
        include/Lodestone.Minecraft.Java/block/data/ClassicBlockData.h
        src/block/data/ClassicBlockData.cpp
        include/Lodestone.Minecraft.Java/block/data/NumericBlockData.h
        src/block/data/NumericBlockData.cpp
        include/Lodestone.Minecraft.Java/block/data/ExtendedNumericBlockData.h
        src/block/data/ExtendedNumericBlockData.cpp
        include/Lodestone.Minecraft.Java/block/data/FlattenedBlockData.h
        src/block/data/FlattenedBlockData.cpp

        # Registrars
        include/Lodestone.Minecraft.Java/registrar/PreClassicBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/ClassicBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/IndevBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/InfdevBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/BetaBlockRuleRegistrar.h
        include/Lodestone.Minecraft.Java/registrar/ReleaseBlockRuleRegistrar.h

        # History
        ${STAGE_CODEGEN_OUTPUTS}
        include/Lodestone.Minecraft.Java/versioning/History.h
        include/Lodestone.Minecraft.Java/versioning/Version.h
        include/Lodestone.Minecraft.Java/versioning/Stage.h

        # Core IO
        include/Lodestone.Minecraft.Java/io/JavaIODelegate.h
        src/io/JavaIODelegate.cpp
        include/Lodestone.Minecraft.Java/io/JavaIOVersionResolver.h

        # Classic MineV1
        # IO
        include/Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h
        src/support/classic/minev1/io/MineV1LevelIo.cpp

        # Classic MineV2
        # IO
        include/Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2LevelIo.h
        src/support/classic/minev2/io/MineV2LevelIo.cpp
        include/Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2WorldIo.h
        src/support/classic/minev2/io/MineV2WorldIo.cpp
        include/Lodestone.Minecraft.Java/support/classic/minev2/io/options/MineV2WorldWriteOptions.h
        # Classes
        include/Lodestone.Minecraft.Java/support/classic/minev2/MineV2World.h
        src/support/classic/minev2/MineV2World.cpp

        # Indev
        # IO
        include/Lodestone.Minecraft.Java/support/indev/io/McLevelLevelIo.h
        src/support/indev/io/McLevelLevelIo.cpp
        include/Lodestone.Minecraft.Java/support/indev/io/McLevelLevelDataIo.h
        src/support/indev/io/McLevelLevelDataIo.cpp

        # Infdev
        # IO
        include/Lodestone.Minecraft.Java/support/infdev/io/InfdevChunkIo.h
        src/support/infdev/io/InfdevChunkIo.cpp
        include/Lodestone.Minecraft.Java/support/infdev/io/InfdevPlayerIo.h
        src/support/infdev/io/InfdevPlayerIo.cpp
        include/Lodestone.Minecraft.Java/support/infdev/io/InfdevWorldIo.h
        src/support/infdev/io/InfdevWorldIo.cpp
        include/Lodestone.Minecraft.Java/support/infdev/io/InfdevZoneIo.h
        src/support/infdev/io/InfdevZoneIo.cpp
        # Classes
        include/Lodestone.Minecraft.Java/support/infdev/InfdevChunk.h
        src/support/infdev/InfdevChunk.cpp
        include/Lodestone.Minecraft.Java/support/infdev/InfdevLevelData.h
        src/support/infdev/InfdevLevelData.cpp
        include/Lodestone.Minecraft.Java/support/infdev/InfdevPlayer.h
        src/support/infdev/InfdevPlayer.cpp
        include/Lodestone.Minecraft.Java/support/infdev/InfdevWorld.h
        src/support/infdev/InfdevWorld.cpp
        include/Lodestone.Minecraft.Java/support/infdev/InfdevZone.h
        src/support/infdev/InfdevZone.cpp

        # Alpha
        # IO
        include/Lodestone.Minecraft.Java/support/alpha/io/AlphaLevelDataIo.h
        src/support/alpha/io/AlphaLevelDataIo.cpp
        include/Lodestone.Minecraft.Java/support/alpha/io/AlphaPlayerIo.h
        src/support/alpha/io/AlphaPlayerIo.cpp
        include/Lodestone.Minecraft.Java/support/alpha/io/AlphaWorldIo.h
        src/support/alpha/io/AlphaWorldIo.cpp
        # Classes
        include/Lodestone.Minecraft.Java/support/alpha/AlphaLevelData.h
        src/support/alpha/AlphaLevelData.cpp
        include/Lodestone.Minecraft.Java/support/alpha/AlphaPlayer.h
        src/support/alpha/AlphaPlayer.cpp
        include/Lodestone.Minecraft.Java/support/alpha/AlphaWorld.h
        src/support/alpha/AlphaWorld.cpp

        # McRegion
        # IO
        include/Lodestone.Minecraft.Java/support/mcregion/io/McRegionChunkIo.h
        src/support/mcregion/io/McRegionChunkIo.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/io/McRegionLevelDataIo.h
        src/support/mcregion/io/McRegionLevelDataIo.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/io/McRegionPlayerIo.h
        src/support/mcregion/io/McRegionPlayerIo.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/io/McRegionRegionIo.h
        src/support/mcregion/io/McRegionRegionIo.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h
        src/support/mcregion/io/McRegionWorldIo.cpp
        # Classes
        include/Lodestone.Minecraft.Java/support/mcregion/McRegionChunk.h
        src/support/mcregion/McRegionChunk.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/McRegionLevelData.h
        src/support/mcregion/McRegionLevelData.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/McRegionPlayer.h
        src/support/mcregion/McRegionPlayer.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/McRegionRegion.h
        src/support/mcregion/McRegionRegion.cpp
        include/Lodestone.Minecraft.Java/support/mcregion/McRegionWorld.h
        src/support/mcregion/McRegionWorld.cpp

        # Anvil (Jungle)
        # IO
        include/Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilChunkIo.h
        src/support/anvil/jungle/io/JungleAnvilChunkIo.cpp
        include/Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilRegionIo.h
        src/support/anvil/jungle/io/JungleAnvilRegionIo.cpp
        include/Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilWorldIo.h
        src/support/anvil/jungle/io/JungleAnvilWorldIo.cpp
        # Classes
        include/Lodestone.Minecraft.Java/support/anvil/jungle/JungleAnvilChunk.h
#        src/support/anvil/jungle/JungleAnvilChunk.cpp
        include/Lodestone.Minecraft.Java/support/anvil/jungle/JungleAnvilRegion.h
        src/support/anvil/jungle/JungleAnvilRegion.cpp
        include/Lodestone.Minecraft.Java/support/anvil/jungle/JungleAnvilWorld.h
        src/support/anvil/jungle/JungleAnvilWorld.cpp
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
