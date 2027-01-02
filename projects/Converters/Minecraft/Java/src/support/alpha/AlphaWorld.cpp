//
// Created by Zero on 11/20/25.
//

#include "Lodestone.Minecraft.Java/support/alpha/AlphaWorld.h"

namespace lodestone::minecraft::java::support::alpha {
    AlphaWorld::AlphaWorld(const std::string &name, const AlphaLevelData &levelData) : MinecraftWorld(name, levelData) {}

    AlphaWorld::AlphaWorld(const std::string &name) : MinecraftWorld(name, AlphaLevelData()) {}
} // namespace lodestone::minecraft::java::support::alpha