cmake_minimum_required(VERSION VERSION 3.30)
project(Lodestone.Tests)

include(${CMAKE_CURRENT_SOURCE_DIR}/../../../scripts/cmake/tests.cmake)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(NBT_BUILD_SHARED ${BUILD_SHARED_LIBS} CACHE BOOL "" FORCE)


set(FILES
        src/LodestoneTests.cpp
        include/Lodestone.Tests/util/util.h
        include/Lodestone.Tests/LodestoneTests.h
        include/Lodestone.Tests/suites/conversion/AlphaTests.h
        src/suites/conversion/AlphaTests.cpp
        src/suites/conversion/ReleaseTests.cpp
        src/suites/conversion/InfdevTests.cpp
        src/suites/conversion/Infdev624Tests.cpp
        src/suites/conversion/IndevTests.cpp
        src/suites/conversion/ClassicTests.cpp
        src/suites/conversion/PreClassicTests.cpp
        src/suites/conversion/BetaTests.cpp
        include/Lodestone.Tests/suites/conversion/BetaTests.h
        include/Lodestone.Tests/suites/conversion/ClassicTests.h
        include/Lodestone.Tests/suites/conversion/PreClassicTests.h
        include/Lodestone.Tests/suites/conversion/ReleaseTests.h
        include/Lodestone.Tests/suites/conversion/Infdev624Tests.h
        include/Lodestone.Tests/suites/conversion/InfdevTests.h
        include/Lodestone.Tests/suites/conversion/IndevTests.h
        include/Lodestone.Tests/suites/InternalTests.h
        src/suites/InternalTests.cpp
        include/Lodestone.Tests/util/ZipUtils.h
        src/util/ZipUtils.cpp
        src/suites/conversion/ConversionTests.cpp
        include/Lodestone.Tests/suites/conversion/ConversionTests.h
        src/suites/ParserTests.cpp
        include/Lodestone.Tests/suites/ParserTests.h
        src/util/util.cpp
        src/suites/BlockInstanceTests.cpp
        include/Lodestone.Tests/suites/BlockInstanceTests.h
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
            GIT_TAG 1.3.0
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
target_link_libraries(Lodestone.Tests PRIVATE Lodestone.Minecraft.Java Lodestone.Conversion Lodestone.Visualizer)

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
        READ_PRECLASSIC_WORLD_ZERO=true
)

addTestSuite(Lodestone.Tests RUN_CLASSIC_TESTS
        READ_CLASSIC_WORLD_ZERO=true
        READ_CLASSIC_WORLD_MCA=true
)

addTestSuite(Lodestone.Tests RUN_INDEV_TESTS
        READ_INDEV_HUGE_FLOATING=true
        WRITE_CLASSIC_WORLD_ZERO=true
)

addTestSuite(Lodestone.Tests RUN_INFDEV624_TESTS
        READ_INFDEV_624_WORLD4=true
        WRITE_INFDEV_624_SUPERFLAT_WORLD_ZERO=true
)

addTestSuite(Lodestone.Tests RUN_INFDEV_TESTS
        READ_SNOW_WORLD_ZERO=true
        READ_NETHER_WORLD_ZERO=true
)

addTestSuite(Lodestone.Tests RUN_ALPHA_TESTS
        READ_SNOW_WORLD_ZERO=true
        READ_NETHER_WORLD_ZERO=true
)

addTestSuite(Lodestone.Tests RUN_BETA_TESTS
        READ_BETA_SERVER_WORLD=true
        WRITE_BETA_SUPERFLAT_WORLD=true
)

addTestSuite(Lodestone.Tests RUN_RELEASE_TESTS
        READ_SNOW_RELEASE_WORLD_ZERO=true
        READ_LOG_BLOCKSTATE_WORLD=true
)

addTestSuite(Lodestone.Tests PARSER_TEST_SUITE
        FLATTENED_BLOCKSTATE_TESTS=true
)

addTestSuite(Lodestone.Tests BLOCK_INSTANCE_TEST_SUITE
        CREATE_WITH_PROPERTIES=true
        CREATE_WITH_PROPERTIES_MUTATE=true
)

setupLinter(Lodestone.Tests)