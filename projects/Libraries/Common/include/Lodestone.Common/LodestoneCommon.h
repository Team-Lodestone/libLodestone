//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#ifndef LODESTONE_LODESTONECOMMON_H
#define LODESTONE_LODESTONECOMMON_H

#include "Lodestone.Common/Defines.h"
#include <semver.hpp>

#define _LODESTONE_STRINGIFY(x) #x
#define LODESTONE_STRINGIFY(x) _LODESTONE_STRINGIFY(x)

namespace lodestone::common {
    constexpr semver::version<> VERSION {
        LODESTONE_MAJOR_VERSION,
        LODESTONE_MINOR_VERSION,
        LODESTONE_PATCH_VERSION,
        LODESTONE_DEV_VERSION_STR,
        LODESTONE_GIT_HASH
    };


    constexpr const char *const LIBRARY_STRING =
        "libLodestone v" LODESTONE_VERSION " (" LODESTONE_COMPILER_NAME
        " / " LODESTONE_BUILD_TYPE " | " LODESTONE_PLATFORM_NAME
        " " LODESTONE_PLATFORM_ARCH
        ") | https://github.com/Team-Lodestone/libLodestone";

    // clang-format off
    extern "C" {
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_build_type(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_compiler_name(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_platform_arch(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_platform(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_version_string(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr semver::version<> lodestone_get_version(); // NOLINT
        LODESTONE_API NO_DISCARD constexpr const char *lodestone_get_library_string(); // NOLINT
    }
    // clang-format on
} // namespace lodestone::common

#endif // LODESTONE_LODESTONECOMMON_H