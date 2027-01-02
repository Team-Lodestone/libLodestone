//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_BETABLOCKRULEREGISTRAR_H
#define LODESTONE_BETABLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

#include <Lodestone.Level/types/Range.h>

namespace lodestone::minecraft::java::registrar {
    class BetaBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::NumericBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace beta = java::versions::beta;
            namespace release = java::versions::release;

            auto &registry = level::block::BlockRegistry::getInstance();

            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::LAPIS_ORE, 21, 0);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::LAPIS_BLOCK, 22, 0);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::DISPENSER, 23, 0);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::SANDSTONE, 24, 0);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::NOTE_BLOCK, 25, 0);

            const auto *oakLogBlock = registry.getBlock(&Blocks::OAK_LOG);
            const auto *spruceLogBlock = registry.getBlock(&Blocks::SPRUCE_LOG);
            const auto *birchLogBlock = registry.getBlock(&Blocks::BIRCH_LOG);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(beta::b1_2, release::snap_12w07a), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 17; },
                [oakLogBlock, spruceLogBlock, birchLogBlock](const level::block::Block *blk) { return blk == oakLogBlock || blk == spruceLogBlock || blk == birchLogBlock; },
                [oakLogBlock, spruceLogBlock, birchLogBlock](const block::data::NumericBlockData *d) {
                    switch (d->getData() & 0x3) {
                    case 1:
                        return spruceLogBlock;
                    case 2:
                        return birchLogBlock;
                    default:
                        return oakLogBlock;
                    }
                },
                [spruceLogBlock, birchLogBlock](const level::block::Block *blk) {
                    uint8_t data = 0;
                    if (blk == spruceLogBlock) {
                        data = 1;
                    } else if (blk == birchLogBlock) {
                        data = 2;
                    }
                    return std::make_unique<block::data::NumericBlockData>(17, data);
                }));

            const auto *oakLeavesBlock = registry.getBlock(&Blocks::OAK_LEAVES);
            const auto *spruceLeavesBlock = registry.getBlock(&Blocks::SPRUCE_LEAVES);
            const auto *birchLeavesBlock = registry.getBlock(&Blocks::BIRCH_LEAVES);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(beta::b1_2, release::snap_12w07a), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 18; },
                [oakLeavesBlock, spruceLeavesBlock, birchLeavesBlock](const level::block::Block *blk) {
                    return blk == oakLeavesBlock || blk == spruceLeavesBlock || blk == birchLeavesBlock;
                },
                [oakLeavesBlock, spruceLeavesBlock, birchLeavesBlock](const block::data::NumericBlockData *d) {
                    switch (d->getData() & 0x3) {
                    case 1:
                        return spruceLeavesBlock;
                    case 2:
                        return birchLeavesBlock;
                    default:
                        return oakLeavesBlock;
                    }
                },
                [spruceLeavesBlock, birchLeavesBlock](const level::block::Block *blk) {
                    uint8_t data = 0;
                    if (blk == spruceLeavesBlock) {
                        data = 1;
                    } else if (blk == birchLeavesBlock) {
                        data = 2;
                    }

                    return std::make_unique<block::data::NumericBlockData>(18, data);
                }));

            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::WHITE_WOOL, 35, 0);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::ORANGE_WOOL, 35, 1);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::MAGENTA_WOOL, 35, 2);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::LIGHT_BLUE_WOOL, 35, 3);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::YELLOW_WOOL, 35, 4);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::LIME_WOOL, 35, 5);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::PINK_WOOL, 35, 6);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::GRAY_WOOL, 35, 7);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::LIGHT_GRAY_WOOL, 35, 8);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::CYAN_WOOL, 35, 9);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::PURPLE_WOOL, 35, 10);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::BLUE_WOOL, 35, 11);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::BROWN_WOOL, 35, 12);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::GREEN_WOOL, 35, 13);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::RED_WOOL, 35, 14);
            doRegister(pipeline, Range::until(beta::b1_2, release::snap_12w07a), &Blocks::BLACK_WOOL, 35, 15);

            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::BED, 26, 0);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::REDSTONE_REPEATER, 93, 0);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::PETRIFIED_OAK_SLAB, 44, 2);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::SANDSTONE_SLAB, 44, 1);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::SEAMLESS_STONE_SLAB, 44, 8);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::COBBLESTONE_SLAB, 44, 3);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
            doRegister(pipeline, Range::until(beta::b1_3, release::snap_12w07a), &Blocks::SMOOTH_STONE_SLAB, 44, 0);

            doRegister(pipeline, Range::until(beta::b1_4, release::snap_12w07a), &Blocks::APRIL_FOOLS_CHEST, 95,
                       0); // NOTE in 1.7.10 this ID is replaced with stained glass, so we actually will convert this to chest block entity.

            const auto *oakSaplingBlock = registry.getBlock(&Blocks::OAK_SAPLING);
            const auto *spruceSaplingBlock = registry.getBlock(&Blocks::SPRUCE_SAPLING);
            const auto *birchSaplingBlock = registry.getBlock(&Blocks::BIRCH_SAPLING);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(beta::b1_5, release::snap_12w07a), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 6; },
                [oakSaplingBlock, spruceSaplingBlock, birchSaplingBlock](const level::block::Block *blk) {
                    return blk == oakSaplingBlock || blk == spruceSaplingBlock || blk == birchSaplingBlock;
                },
                [oakSaplingBlock, spruceSaplingBlock, birchSaplingBlock](const block::data::NumericBlockData *d) {
                    switch (d->getData() & 0x3) {
                    case 1:
                        return spruceSaplingBlock;
                    case 2:
                        return birchSaplingBlock;
                    default:
                        return oakSaplingBlock;
                    }
                },
                [spruceSaplingBlock, birchSaplingBlock](const level::block::Block *blk) {
                    uint8_t data = 0;
                    if (blk == spruceSaplingBlock) {
                        data = 1;
                    } else if (blk == birchSaplingBlock) {
                        data = 2;
                    }
                    return std::make_unique<block::data::NumericBlockData>(6, data);
                }));

            doRegister(pipeline, Range::until(beta::b1_5, release::snap_12w07a), &Blocks::POWERED_RAIL, 27, 0);
            doRegister(pipeline, Range::until(beta::b1_5, release::snap_12w07a), &Blocks::DETECTOR_RAIL, 28, 0);
            doRegister(pipeline, Range::until(beta::b1_5, release::snap_12w07a), &Blocks::COBWEB, 30, 0);
            doRegister(pipeline, Range::until(beta::b1_6, release::snap_12w07a), &Blocks::DEAD_BUSH, 32, 0);
            doRegister(pipeline, Range::until(beta::b1_6, release::snap_12w07a), &Blocks::GRASS, 31, 1);
            doRegister(pipeline, Range::until(beta::b1_6, release::snap_12w07a), &Blocks::FERN, 31, 2);
            doRegister(pipeline, Range::until(beta::b1_6, release::snap_12w07a), &Blocks::OAK_TRAPDOOR, 96, 0);
            doRegister(pipeline, Range::until(beta::b1_7, release::snap_12w07a), &Blocks::PISTON, 33, 0);
            doRegister(pipeline, Range::until(beta::b1_7, release::snap_12w07a), &Blocks::STICKY_PISTON, 29, 0);
            doRegister(pipeline, Range::until(beta::b1_7, release::snap_12w07a), &Blocks::PISTON_HEAD, 34, 0);

            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::STONE_BRICKS, 98, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::CRACKED_STONE_BRICKS, 98, 2);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::MOSSY_STONE_BRICKS, 98, 1);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::INFESTED_STONE, 97, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::INFESTED_COBBLESTONE, 97, 1);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::INFESTED_STONE_BRICKS, 97, 2);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::BRICK_SLAB, 44, 4);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::STONE_BRICK_SLAB, 44, 5);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::BRICK_STAIRS, 108, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::STONE_BRICK_STAIRS, 109, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::GLASS_PANE, 102, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::IRON_BARS, 101, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::OAK_FENCE_GATE, 107, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::VINE, 106, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::MUSHROOM_STEM, 99, 10);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::BROWN_MUSHROOM_BLOCK, 99, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::RED_MUSHROOM_BLOCK, 100, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::MELON, 103, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::PUMPKIN_STEM, 104, 0);
            doRegister(pipeline, Range::until(beta::b1_8, release::snap_12w07a), &Blocks::MELON_STEM, 105, 0);

            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::MYCELIUM, 110, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::LILY_PAD, 111, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::NETHER_BRICKS, 112, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::NETHER_BRICK_FENCE, 113, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::NETHER_BRICK_STAIRS, 114, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre1, release::snap_12w07a), &Blocks::NETHER_WART, 115, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre2, release::snap_12w07a), &Blocks::CAULDRON, 118, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre3, release::snap_12w07a), &Blocks::ENCHANTMENT_TABLE, 116, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre3, release::snap_12w07a), &Blocks::BREWING_STAND, 117, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre3, release::snap_12w07a), &Blocks::END_PORTAL, 119, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre3, release::snap_12w07a), &Blocks::END_PORTAL_FRAME, 120, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre4, release::snap_12w07a), &Blocks::END_STONE, 121, 0);
            doRegister(pipeline, Range::until(beta::b1_9_pre6, release::snap_12w07a), &Blocks::DRAGON_EGG, 122, 0);
        }
    }; // namespace lodestone
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_BETABLOCKRULEREGISTRAR_H
