cmake_minimum_required(VERSION VERSION 3.30)
project(Lodestone.Common)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)
FetchContent_Declare(
        semver
        GIT_REPOSITORY https://github.com/Neargye/semver
        GIT_TAG v1.0.1
        FIND_PACKAGE_ARGS CONFIG
)
FetchContent_MakeAvailable(semver)

include(FetchContent)
FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt.git
        GIT_TAG        12.2.1
        FIND_PACKAGE_ARGS NAMES fmt
)
FetchContent_MakeAvailable(fmt)

find_package(spdlog QUIET)
if(NOT spdlog_FOUND)
    include(FetchContent)
    FetchContent_Declare(
            spdlog
            GIT_REPOSITORY https://github.com/gabime/spdlog.git
            GIT_TAG        v1.17.0
            GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(spdlog)
endif()


set(FILES
        include/Lodestone.Common/LodestoneCommon.h
        src/LodestoneCommon.cpp

        include/Lodestone.Common/Defines.h
        include/Lodestone.Common/registry/Identifier.h
        include/Lodestone.Common/Constants.h
        include/Lodestone.Common/string/StringSerializable.h
        src/io/DataBuffer.cpp
        include/Lodestone.Common/io/DataBuffer.h
        src/util/Math.cpp
        include/Lodestone.Common/util/Math.h
        include/Lodestone.Common/util/Logging.h
        src/storage/bits/BitStorage.cpp
        include/Lodestone.Common/storage/bits/BitStorage.h
        include/Lodestone.Common/storage/bits/ImmutableBitStorage.h
        src/storage/bits/ImmutableBitStorage.cpp
        src/storage/bits/AbstractBitStorage.cpp
        include/Lodestone.Common/storage/bits/AbstractBitStorage.h
        include/Lodestone.Common/storage/palette/PalletizedStorage.tpp
        include/Lodestone.Common/storage/palette/PalletizedStorage.h
        include/Lodestone.Common/exception/PaletteIndexTooLargeException.h
        include/Lodestone.Common/exception/InvalidPaletteReferenceCountException.h
        include/Lodestone.Common/registry/Identifiable.h
        include/Lodestone.Common/util/Concepts.h
        include/Lodestone.Common/util/Util.h
        include/Lodestone.Common/event/Event.h
        include/Lodestone.Common/event/Cancellable.h
        src/util/Util.cpp
        src/util/Casts.cpp
        include/Lodestone.Common/util/Casts.h
        src/util/IHasDerivedTypes.cpp
        include/Lodestone.Common/util/IHasDerivedTypes.h
        include/Lodestone.Common/safety/Safety.h
        src/util/Logging.cpp
)

if (BUILD_SHARED_LIBS)
    add_library(Lodestone.Common SHARED ${FILES})
else()
    add_library(Lodestone.Common STATIC ${FILES})
endif()
target_link_libraries(Lodestone.Common PRIVATE gtl)
target_link_libraries(Lodestone.Common PUBLIC semver::semver fmt::fmt spdlog::spdlog_header_only)
target_include_directories(Lodestone.Common
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_compile_definitions(Lodestone.Common PUBLIC
        "$<BUILD_INTERFACE:$<$<CONFIG:Debug>:SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE>>"
        "$<BUILD_INTERFACE:$<$<NOT:$<CONFIG:Debug>>:SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_INFO>>"
)
setupLinter(Lodestone.Common)
setupDoxygen()
