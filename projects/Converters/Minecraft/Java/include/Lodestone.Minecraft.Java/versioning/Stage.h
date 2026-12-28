/** @file Stage.h
 *
 * @author DexrnZacAttack
 * @date 12/24/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_STAGES_H
#define LODESTONE_STAGES_H

#include "Lodestone.Minecraft.Java/versioning/Version.h"

#include <compare>
#include <cstdint>
#include <span>
#include <string_view>

namespace lodestone::minecraft::java {
    struct Stage {
        uint32_t ordinal;
        std::string_view name;
        std::span<const Version> versions = {};

        constexpr std::strong_ordering operator<=>(const Stage& o) const noexcept { return ordinal <=> o.ordinal; }
        constexpr bool operator==(const Stage& o) const noexcept { return ordinal == o.ordinal; }
    };
} // namespace lodestone::minecraft::java

#endif // LODESTONE_STAGES_H
