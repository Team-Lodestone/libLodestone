//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_BETABLOCKRULEREGISTRAR_H
#define LODESTONE_BETABLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

#include <Lodestone.Level/types/Range.h>

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::NumericBlockData,
                                           lodestone::minecraft::java::stages::Index::beta,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::LAPIS_ORE, 21, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::LAPIS_BLOCK, 22, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::DISPENSER, 23, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::SANDSTONE, 24, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::NOTE_BLOCK, 25, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::BIRCH_LOG, 17, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::BIRCH_LEAVES, 18, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::WHITE_WOOL, 35, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::ORANGE_WOOL, 35, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::MAGENTA_WOOL, 35, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::LIGHT_BLUE_WOOL, 35, 3);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::YELLOW_WOOL, 35, 4);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::LIME_WOOL, 35, 5);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::PINK_WOOL, 35, 6);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::GRAY_WOOL, 35, 7);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::LIGHT_GRAY_WOOL, 35, 8);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::CYAN_WOOL, 35, 9);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::PURPLE_WOOL, 35, 10);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::BLUE_WOOL, 35, 11);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::BROWN_WOOL, 35, 12);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::GREEN_WOOL, 35, 13);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::RED_WOOL, 35, 14);
        doRegister(pipeline, Range::from(java::versions::beta::b1_2.ordinal), &Blocks::BLACK_WOOL, 35, 15);
        // m_blockIo.removeBlock(java::versions::beta:::b1_2.ordinal, &Blocks::CHARTREUSE_WOOL);
        // m_blockIo.removeBlock(java::versions::beta:::b1_2.ordinal, &Blocks::SPRING_GREEN_WOOL);
        // m_blockIo.removeBlock(java::versions::beta:::b1_2.ordinal, &Blocks::CAPRI_WOOL);
        // m_blockIo.removeBlock(java::versions::beta:::b1_2.ordinal, &Blocks::ULTRAMARINE_WOOL);
        // m_blockIo.removeBlock(java::versions::beta:::b1_2.ordinal, &Blocks::VIOLET_WOOL);

        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::BED, 26, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::REDSTONE_REPEATER, 93, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::PETRIFIED_OAK_SLAB, 44, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::SANDSTONE_SLAB, 44, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::SEAMLESS_STONE_SLAB, 44, 8);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::COBBLESTONE_SLAB, 44, 3);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_3.ordinal), &Blocks::SMOOTH_STONE_SLAB, 44, 0);

        doRegister(pipeline, Range::from(java::versions::beta::b1_4.ordinal), &Blocks::APRIL_FOOLS_CHEST, 95, 0);
        //NOTE in 1.7.10 this ID is replaced with stained glass, so we actually will convert this to chest block entity.
        doRegister(pipeline, Range::from(java::versions::beta::b1_5.ordinal), &Blocks::SPRUCE_SAPLING, 6, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_5.ordinal), &Blocks::BIRCH_SAPLING, 6, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_5.ordinal), &Blocks::POWERED_RAIL, 27, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_5.ordinal), &Blocks::DETECTOR_RAIL, 28, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_5.ordinal), &Blocks::COBWEB, 30, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_6.ordinal), &Blocks::DEAD_BUSH, 32, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_6.ordinal), &Blocks::GRASS, 31, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_6.ordinal), &Blocks::FERN, 31, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_6.ordinal), &Blocks::OAK_TRAPDOOR, 96, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_7.ordinal), &Blocks::PISTON, 33, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_7.ordinal), &Blocks::STICKY_PISTON, 29, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_7.ordinal), &Blocks::PISTON_HEAD, 34, 0);

        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::STONE_BRICKS, 98, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::CRACKED_STONE_BRICKS, 98, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::MOSSY_STONE_BRICKS, 98, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::INFESTED_STONE, 97, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::INFESTED_COBBLESTONE, 97, 1);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::INFESTED_STONE_BRICKS, 97, 2);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::BRICK_SLAB, 44, 4);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::STONE_BRICK_SLAB, 44, 5);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::BRICK_STAIRS, 108, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::STONE_BRICK_STAIRS, 109, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::GLASS_PANE, 102, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::IRON_BARS, 101, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::OAK_FENCE_GATE, 107, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::VINE, 106, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::MUSHROOM_STEM, 99, 10);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::BROWN_MUSHROOM_BLOCK, 99, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::RED_MUSHROOM_BLOCK, 100, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::MELON, 103, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::PUMPKIN_STEM, 104, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_8.ordinal), &Blocks::MELON_STEM, 105, 0);

        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::MYCELIUM, 110, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::LILY_PAD, 111, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::NETHER_BRICKS, 112, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::NETHER_BRICK_FENCE, 113, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::NETHER_BRICK_STAIRS, 114, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre1.ordinal), &Blocks::NETHER_WART, 115, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre2.ordinal), &Blocks::CAULDRON, 118, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre3.ordinal), &Blocks::ENCHANTMENT_TABLE, 116, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre3.ordinal), &Blocks::BREWING_STAND, 117, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre3.ordinal), &Blocks::END_PORTAL, 119, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre3.ordinal), &Blocks::END_PORTAL_FRAME, 120, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre4.ordinal), &Blocks::END_STONE, 121, 0);
        doRegister(pipeline, Range::from(java::versions::beta::b1_9_pre6.ordinal), &Blocks::DRAGON_EGG, 122, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using BetaBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::NumericBlockData,
        stages::Index::beta, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_BETABLOCKRULEREGISTRAR_H
