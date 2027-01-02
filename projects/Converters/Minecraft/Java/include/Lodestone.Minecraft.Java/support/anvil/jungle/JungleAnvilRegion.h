//
// Created by DexrnZacAttack on 11/26/25 using zPc-i2.
//
#ifndef LODESTONE_JUNGLEANVILREGION_H
#define LODESTONE_JUNGLEANVILREGION_H
#include "Lodestone.Minecraft.Java/support/mcregion/McRegionRegion.h"

#include <Lodestone.Level/types/Vec2.h>

namespace lodestone::minecraft::java::support::anvil::jungle {
    class JungleAnvilRegion final : public lodestone::minecraft::java::support::mcregion::McRegionRegion {
      public:
        explicit JungleAnvilRegion(const level::coords::ChunkCoordinates &coords);
    };
} // namespace lodestone::minecraft::java::support::anvil::jungle

#endif // LODESTONE_JUNGLEANVILREGION_H
