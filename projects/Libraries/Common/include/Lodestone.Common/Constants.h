//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#ifndef LODESTONE_CONSTANTS_H
#define LODESTONE_CONSTANTS_H

#include <string_view>

// Shared constants to prevent circular include (e.g. section includes chunk for
// its constants and then chunk needs to include Section)
namespace lodestone::common::constants {
    constexpr int CHUNK_AXIS_SIZE = 16;
    constexpr std::string_view LIBRARY_NAME = "lodestone";

    constexpr int CHUNK_WIDTH = CHUNK_AXIS_SIZE;
    constexpr int SECTION_HEIGHT = CHUNK_AXIS_SIZE;
    constexpr int CHUNK_DEPTH = CHUNK_AXIS_SIZE;
} // namespace lodestone::common::constants

#endif //  LODESTONE_CONSTANTS_H