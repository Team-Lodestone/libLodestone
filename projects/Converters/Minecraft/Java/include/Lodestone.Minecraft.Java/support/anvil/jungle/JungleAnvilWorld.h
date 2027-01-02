//
// Created by Zero on 11/26/25.
//

#ifndef LODESTONE_JUNGLEANVILWORLD_H
#define LODESTONE_JUNGLEANVILWORLD_H
#include "Lodestone.Minecraft.Java/support/mcregion/McRegionWorld.h"

namespace lodestone::minecraft::java::support::anvil::jungle {
    class JungleAnvilWorld : public mcregion::McRegionWorld {
      public:
        explicit JungleAnvilWorld(const std::string &name);
    };
} // namespace lodestone::minecraft::java::support::anvil::jungle

#endif // LODESTONE_JUNGLEANVILWORLD_H
