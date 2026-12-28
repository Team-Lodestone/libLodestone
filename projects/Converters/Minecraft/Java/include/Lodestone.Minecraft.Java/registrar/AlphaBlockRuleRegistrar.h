//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#define LODESTONE_ALPHABLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>


#include "Lodestone.Minecraft.Java/versioning/History.h"

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(
            lodestone::minecraft::java::block::data::NumericBlockData,
            lodestone::minecraft::java::stages::Index::alpha,
            lodestone::conversion::block::version::VersionedBlockIO
        ) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::REDSTONE_DUST, 55, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::REDSTONE_TORCH, 76, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::STONE_PRESSURE_PLATE, 70, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::OAK_PRESSURE_PLATE, 72, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::STONE_BUTTON, 77, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::LEVER, 69, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::IRON_DOOR, 71, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_1.ordinal), &Blocks::REDSTONE_ORE, 73, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_4.ordinal), &Blocks::SNOW_LAYER, 78, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_4.ordinal), &Blocks::ICE, 79, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_5.ordinal), &Blocks::SNOW_BLOCK, 80, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_6.ordinal), &Blocks::CACTUS, 81, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_11.ordinal), &Blocks::CLAY, 82, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_11.ordinal), &Blocks::SUGAR_CANE, 83, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_14.ordinal), &Blocks::JUKEBOX, 84, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_0_17.ordinal), &Blocks::OAK_FENCE, 85, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::PUMPKIN, 86, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::NETHERRACK, 87, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::SOUL_SAND, 88, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::GLOWSTONE, 89, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::NETHER_PORTAL, 90, 0);
        doRegister(pipeline, Range::from(java::versions::alpha::a1_2_0.ordinal), &Blocks::GLOWING_PUMPKIN, 91, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using AlphaBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<
        block::data::NumericBlockData, stages::Index::alpha,
        conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_ALPHABLOCKRULEREGISTRAR_H
