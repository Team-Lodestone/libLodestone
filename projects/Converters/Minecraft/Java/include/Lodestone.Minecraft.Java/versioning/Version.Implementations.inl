/** @file Version.Implementations.inl
 *
 * @author DexrnZacAttack
 * @date 12/24/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_VERSION_IMPLEMENTATION_H
#define LODESTONE_VERSION_IMPLEMENTATION_H

#include "Lodestone.Minecraft.Java/versioning/Stage.h"
#include "Lodestone.Minecraft.Java/versioning/Version.Definitions.g.inl"

#include <array>
#include <cstddef>
#include <cstdint>

#define LODESTONE_ENUM_IDX(id, ...) id,
#define LODESTONE_ADD_VER(id, ...) \
    { \
        .ordinal = static_cast<std::uint32_t>(Index::id) + 1, \
        .stage = stage, \
        __VA_ARGS__ \
    },

#define LODESTONE_VERSION_BYIDX(id, ...) \
    inline constexpr const lodestone::minecraft::java::Version& id = all[static_cast<std::size_t>(Index::id)];

#define LODESTONE_GEN_ALL(X) \
    inline constexpr std::array<lodestone::minecraft::java::Version, static_cast<std::size_t>(Index::Count)> all {{ \
        X(LODESTONE_ADD_VER) \
    }};

#define LODESTONE_IMPL_VERSIONS_FOR_STAGE(nm, X) \
    inline constexpr const Stage* stage = nm; \
    enum class Index : std::uint32_t { X(LODESTONE_ENUM_IDX) Count }; \
    LODESTONE_GEN_ALL(X) \
    X(LODESTONE_VERSION_BYIDX)

#define LODESTONE_IMPL_STAGE(nm, X) \
        namespace nm { \
            LODESTONE_IMPL_VERSIONS_FOR_STAGE(&stages::nm, X) \
        }

namespace lodestone::minecraft::java::versions {
        LODESTONE_IMPL_STAGE(pre_classic, LODESTONE_STAGE_PRE_CLASSIC)
#undef LODESTONE_STAGE_PRECLASSIC

    LODESTONE_IMPL_STAGE(classic, LODESTONE_STAGE_CLASSIC)
#undef LODESTONE_STAGE_CLASSIC

    LODESTONE_IMPL_STAGE(indev, LODESTONE_STAGE_INDEV)
#undef LODESTONE_STAGE_INDEV

    LODESTONE_IMPL_STAGE(infdev, LODESTONE_STAGE_INFDEV)
#undef LODESTONE_STAGE_INFDEV

    LODESTONE_IMPL_STAGE(alpha, LODESTONE_STAGE_ALPHA)
#undef LODESTONE_STAGE_ALPHA

    namespace beta {
        inline constexpr int32_t MCRSaveFormatVersion = 19132;

        LODESTONE_IMPL_VERSIONS_FOR_STAGE(&stages::beta, LODESTONE_STAGE_BETA)
    } // namespace beta
#undef LODESTONE_STAGE_BETA

    namespace release {
        inline constexpr int32_t AnvilSaveFormatVersion = 19133;

        LODESTONE_IMPL_VERSIONS_FOR_STAGE(&stages::release, LODESTONE_STAGE_RELEASE)
    } // namespace release
#undef LODESTONE_STAGE_RELEASE

    LODESTONE_IMPL_STAGE(flattened, LODESTONE_STAGE_FLATTENED)
#undef LODESTONE_STAGE_FLATTENED

    LODESTONE_IMPL_STAGE(gamma, LODESTONE_STAGE_GAMMA)
#undef LODESTONE_STAGE_GAMMA
} // namespace lodestone::minecraft::java::versions

#undef LODESTONE_IMPL_VERSIONS_FOR_STAGE
#undef LODESTONE_ENUM_IDX
#undef LODESTONE_ADD_VER
#undef LODESTONE_VERSION_BYIDX
#undef LODESTONE_IMPL_STAGE
#undef LODESTONE_GEN_ALL

#endif // LODESTONE_VERSION_IMPLEMENTATION_H
