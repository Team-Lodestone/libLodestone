/** @file Stage.Implementations.inl
 *
 * @author DexrnZacAttack
 * @date 12/24/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_STAGES_IMPLEMENTATIONS_H
#define LODESTONE_STAGES_IMPLEMENTATIONS_H

#include "Lodestone.Minecraft.Java/versioning/Stage.Definitions.g.inl"
#include "Lodestone.Minecraft.Java/versioning/Stage.h"

#include <array>
#include <cstdint>

//region exports
#define LODESTONE_ENUM_IDX(id, ...) id,
#define LODESTONE_DECL_STAGE(id, ...) extern inline const Stage id;

//exports
namespace lodestone::minecraft::java::stages {
    enum class Index : uint32_t { LODESTONE_STAGES(LODESTONE_ENUM_IDX) };
    LODESTONE_STAGES(LODESTONE_DECL_STAGE)
} // namespace lodestone::minecraft::java::stages

#undef LODESTONE_ENUM_IDX
#undef LODESTONE_DECL_STAGE
//endregion

#include "Lodestone.Minecraft.Java/versioning/Version.Implementations.inl"

//region instances
#define LODESTONE_ADD_STAGE(id, str) \
    inline constexpr Stage id { \
        .ordinal = static_cast<uint32_t>(Index::id) + 1, \
        .name = str, \
        .versions = versions::id::all \
    };

#define LODESTONE_STAGE_ID(id, ...) id,

//instances
namespace lodestone::minecraft::java::stages {
    LODESTONE_STAGES(LODESTONE_ADD_STAGE)
    inline constexpr std::array all { LODESTONE_STAGES(&LODESTONE_STAGE_ID) };
} // namespace lodestone::minecraft::java::stages

#undef LODESTONE_ADD_STAGE
#undef LODESTONE_STAGE_ID
#undef LODESTONE_STAGES
//endregion

#endif // LODESTONE_STAGES_IMPLEMENTATIONS_H
