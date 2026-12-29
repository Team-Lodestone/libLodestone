//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#define LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java::registrar {
    class AlphaBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::NumericBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace alpha = java::versions::alpha;
            namespace release = java::versions::release;

            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::REDSTONE_DUST, 55, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::REDSTONE_TORCH, 76, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::STONE_PRESSURE_PLATE, 70, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::OAK_PRESSURE_PLATE, 72, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::STONE_BUTTON, 77, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::LEVER, 69, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::IRON_DOOR, 71, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_1, release::snap_12w07a), &Blocks::REDSTONE_ORE, 73, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_4, release::snap_12w07a), &Blocks::SNOW_LAYER, 78, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_4, release::snap_12w07a), &Blocks::ICE, 79, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_5, release::snap_12w07a), &Blocks::SNOW_BLOCK, 80, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_6, release::snap_12w07a), &Blocks::CACTUS, 81, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_11, release::snap_12w07a), &Blocks::CLAY, 82, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_11, release::snap_12w07a), &Blocks::SUGAR_CANE, 83, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_14, release::snap_12w07a), &Blocks::JUKEBOX, 84, 0);
            doRegister(pipeline, Range::until(alpha::a1_0_17, release::snap_12w07a), &Blocks::OAK_FENCE, 85, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::PUMPKIN, 86, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::NETHERRACK, 87, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::SOUL_SAND, 88, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::GLOWSTONE, 89, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::NETHER_PORTAL, 90, 0);
            doRegister(pipeline, Range::until(alpha::a1_2_0, release::snap_12w07a), &Blocks::GLOWING_PUMPKIN, 91, 0);
        }
    }; // namespace lodestone

} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_ALPHABLOCKRULEREGISTRAR_H
