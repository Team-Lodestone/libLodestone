//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#define LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template <>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::NumericBlockData, lodestone::minecraft::java::AlphaStage, lodestone::conversion::block::version::VersionedBlockIO) {
  public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Range = level::types::EnumRange<java::AlphaStage>;
        using enum java::AlphaStage;

        doRegister(pipeline, Range::from(a1_0_1), &Blocks::REDSTONE_DUST, 55, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::REDSTONE_TORCH, 76, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::STONE_PRESSURE_PLATE, 70, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::OAK_PRESSURE_PLATE, 72, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::STONE_BUTTON, 77, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::LEVER, 69, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::IRON_DOOR, 71, 0);
        doRegister(pipeline, Range::from(a1_0_1), &Blocks::REDSTONE_ORE, 73, 0);
        doRegister(pipeline, Range::from(a1_0_4), &Blocks::SNOW_LAYER, 78, 0);
        doRegister(pipeline, Range::from(a1_0_4), &Blocks::ICE, 79, 0);
        doRegister(pipeline, Range::from(a1_0_5), &Blocks::SNOW_BLOCK, 80, 0);
        doRegister(pipeline, Range::from(a1_0_6), &Blocks::CACTUS, 81, 0);
        doRegister(pipeline, Range::from(a1_0_11), &Blocks::CLAY, 82, 0);
        doRegister(pipeline, Range::from(a1_0_11), &Blocks::SUGAR_CANE, 83, 0);
        doRegister(pipeline, Range::from(a1_0_14), &Blocks::JUKEBOX, 84, 0);
        doRegister(pipeline, Range::from(a1_0_17), &Blocks::OAK_FENCE, 85, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::PUMPKIN, 86, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::NETHERRACK, 87, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::SOUL_SAND, 88, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::GLOWSTONE, 89, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::NETHER_PORTAL, 90, 0);
        doRegister(pipeline, Range::from(a1_2_0), &Blocks::GLOWING_PUMPKIN, 91, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using AlphaBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<lodestone::minecraft::java::block::data::NumericBlockData, AlphaStage, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_ALPHABLOCKRULEREGISTRAR_H
