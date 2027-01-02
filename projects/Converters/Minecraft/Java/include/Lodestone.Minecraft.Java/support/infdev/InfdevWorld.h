/** @file InfdevWorld.h
 *
 * @author Zero_DSRS_VX
 * @date 3/29/26
 *
 * @device mac-8
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_INFDEVWORLD_H
#define LODESTONE_INFDEVWORLD_H
#include "Lodestone.Minecraft.Java/support/infdev/InfdevLevelData.h"
#include <Lodestone.Minecraft.Common/world/MinecraftWorld.h>

namespace lodestone::minecraft::java::support::infdev {
    class InfdevWorld final : public common::world::MinecraftWorld<InfdevLevelData> {
      public:
        explicit InfdevWorld(const std::string &name, const InfdevLevelData &levelData);
        explicit InfdevWorld(const std::string &name);
    };
} // namespace lodestone::minecraft::java::support::infdev

#endif // LODESTONE_INFDEVWORLD_H
