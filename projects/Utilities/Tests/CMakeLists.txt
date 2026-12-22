cmake_minimum_required(VERSION VERSION 3.30)
project(Lodestone.Tests)

include(${CMAKE_CURRENT_SOURCE_DIR}/../../../scripts/cmake/tests.cmake)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(FILES
        src/LodestoneTests.cpp
        include/Lodestone.Tests/util.h
        include/Lodestone.Tests/LodestoneTests.h
        src/util/Visualizer.cpp
        include/Lodestone.Tests/util/Visualizer.h
        include/Lodestone.Tests/tests/conversion/AlphaTests.h
        src/tests/conversion/AlphaTests.cpp
        src/tests/conversion/ReleaseTests.cpp
        src/tests/conversion/InfdevTests.cpp
        src/tests/conversion/Infdev624Tests.cpp
        src/tests/conversion/IndevTests.cpp
        src/tests/conversion/ClassicTests.cpp
        src/tests/conversion/PreClassicTests.cpp
        src/tests/conversion/BetaTests.cpp
        include/Lodestone.Tests/tests/conversion/BetaTests.h
        include/Lodestone.Tests/tests/conversion/ClassicTests.h
        include/Lodestone.Tests/tests/conversion/PreClassicTests.h
        include/Lodestone.Tests/tests/conversion/ReleaseTests.h
        include/Lodestone.Tests/tests/conversion/Infdev624Tests.h
        include/Lodestone.Tests/tests/conversion/InfdevTests.h
        include/Lodestone.Tests/tests/conversion/IndevTests.h
        include/Lodestone.Tests/tests/InternalTests.h
        src/tests/InternalTests.cpp
        include/Lodestone.Tests/util/ZipUtils.h
        src/util/ZipUtils.cpp
        src/tests/conversion/ConversionTests.cpp
        include/Lodestone.Tests/tests/conversion/ConversionTests.h
        src/tests/ParserTests.cpp
        include/Lodestone.Tests/tests/ParserTests.h
)

# NBT
set(NBT_BUILD_TESTS OFF CACHE BOOL "" FORCE)
if (NOT TARGET nbt++)
    FetchContent_Declare(
            nbt++
            GIT_REPOSITORY https://github.com/Team-Lodestone/libnbtplusplus.git
            GIT_TAG master
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(nbt++)
endif ()

if (NOT TARGET tfw)
    include(FetchContent)
    FetchContent_Declare(
            tfw
            GIT_REPOSITORY https://codeberg.org/Dexrn/tfw.git
            GIT_TAG cfd33c2c8e3a294c666fa6fd8b31c919dd8822b3 #test suite beta
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(tfw)
endif ()

if (NOT TARGET zstd)
    find_package(zstd REQUIRED)

    if (TARGET zstd::zstd AND NOT TARGET zstd::libzstd_static)
        add_library(zstd::libzstd_static ALIAS zstd::zstd)
    endif ()

    if (TARGET zstd::libzstd_shared AND NOT TARGET zstd::libzstd_static)
        add_library(zstd::libzstd_static ALIAS zstd::libzstd_shared)
    endif ()
endif ()

if (NOT TARGET zlib-ng)
    find_package(zlib-ng REQUIRED)

    if (TARGET zlib-ng::zlib AND NOT TARGET zlib-ng::zlibstatic)
        add_library(zlib-ng::zlibstatic ALIAS zlib-ng::zlib)
    endif ()

    if (TARGET zlib-ng::zlib_shared AND NOT TARGET zlib-ng::zlibstatic)
        add_library(zlib-ng::zlibstatic ALIAS zlib-ng::zlib_shared)
    endif ()
endif ()

if (NOT TARGET minizip)
    include(FetchContent)
    #    set(MZ_OPENSSL OFF CACHE INTERNAL "")
    FetchContent_Declare(
            minizip
            GIT_REPOSITORY https://github.com/zlib-ng/minizip-ng.git
            GIT_TAG master
            GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(minizip)
endif ()

add_executable(Lodestone.Tests ${FILES})


target_link_libraries(Lodestone.Tests
        PRIVATE
        zlib-ng::zlibstatic
        minizip
)

if (WIN32)
    target_link_libraries(Lodestone.Tests PRIVATE "-lstdc++exp")
endif ()

target_include_directories(Lodestone.Tests
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(Lodestone.Tests PRIVATE Lodestone.Level nbt++ bio-cpp20 tfw tfw::ui::headless tfw::ui::tui)
target_link_libraries(Lodestone.Tests PRIVATE Lodestone.Minecraft.Java Lodestone.Conversion)

get_filename_component(INPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TestResources/input" ABSOLUTE)
get_filename_component(OUTPUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/TestResources/output" ABSOLUTE)

target_compile_definitions(Lodestone.Tests PRIVATE
        LODESTONE_TESTS_INPUT_FOLDER="${INPUT_DIR}"
        LODESTONE_TESTS_OUTPUT_FOLDER="${OUTPUT_DIR}"
)

# Should we allow for exceptions to throw for debugging
target_compile_definitions(Lodestone.Tests PRIVATE
        ALLOW_THROW=true)

#TEST DEFINITIONS HERE
addTestSuite(Lodestone.Tests RUN_PRECLASSIC_TESTS
        READ_PRECLASSIC_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests RUN_CLASSIC_TESTS
        READ_CLASSIC_WORLD_ZERO=false
        READ_CLASSIC_WORLD_MCA=false
)

addTestSuite(Lodestone.Tests RUN_INDEV_TESTS
        READ_INDEV_HUGE_FLOATING=false
        WRITE_CLASSIC_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests RUN_INFDEV624_TESTS
        READ_INFDEV_624_WORLD4=false
        WRITE_INFDEV_624_SUPERFLAT_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests RUN_INFDEV_TESTS
        READ_SNOW_WORLD_ZERO=false
        READ_NETHER_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests RUN_ALPHA_TESTS
        READ_SNOW_WORLD_ZERO=false
        READ_NETHER_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests RUN_BETA_TESTS
        READ_BETA_SERVER_WORLD=false
        WRITE_BETA_SUPERFLAT_WORLD=false
)

addTestSuite(Lodestone.Tests RUN_RELEASE_TESTS
        READ_SNOW_RELEASE_WORLD_ZERO=false
)

addTestSuite(Lodestone.Tests PARSER_TEST_SUITE
        FLATTENED_BLOCKSTATE_TESTS=true
)

setupLinter(Lodestone.Tests)