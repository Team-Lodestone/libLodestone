//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
#define LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ExtendedNumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>
namespace lodestone::minecraft::java::registrar {
    class ReleaseBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::ExtendedNumericBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace release = java::versions::release;

            auto &registry = level::block::BlockRegistry::getInstance();

            // NOTE: anvil uses 8bit per block, 8 bit plus 4 bit extended block id (extended stored elsewhere)
            // new blocks
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_LAMP, 123, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CHISELED_STONE_BRICKS, 98, 3);

            const auto *oakLogBlock = registry.getBlock(&Blocks::OAK_LOG);
            const auto *spruceLogBlock = registry.getBlock(&Blocks::SPRUCE_LOG);
            const auto *birchLogBlock = registry.getBlock(&Blocks::BIRCH_LOG);
            const auto *jungleLogBlock = registry.getBlock(&Blocks::JUNGLE_LOG);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::ExtendedNumericBlockData>(
                Range::from(release::r1_2_1), 0, [](const block::data::ExtendedNumericBlockData *d) { return d->getId() == 17; },
                [birchLogBlock, oakLogBlock, spruceLogBlock, jungleLogBlock](const level::block::Block *blk) {
                    return blk == oakLogBlock || blk == spruceLogBlock || blk == birchLogBlock || blk == jungleLogBlock;
                },
                [birchLogBlock, oakLogBlock, spruceLogBlock, jungleLogBlock](const block::data::ExtendedNumericBlockData *d) {
                    switch (d->getData() & 0x3) {
                    case 1:
                        return spruceLogBlock;
                    case 2:
                        return birchLogBlock;
                    case 3:
                        return jungleLogBlock;
                    default:
                        return oakLogBlock;
                    }
                },
                [birchLogBlock, jungleLogBlock, spruceLogBlock](const level::block::Block *blk) {
                    uint8_t data = 0;
                    if (blk == spruceLogBlock) {
                        data = 1;
                    } else if (blk == birchLogBlock) {
                        data = 2;
                    } else if (blk == jungleLogBlock) {
                        data = 3;
                    }

                    return std::make_unique<block::data::ExtendedNumericBlockData>(17, data);
                }));

            const auto *oakLeavesBlock = registry.getBlock(&Blocks::OAK_LEAVES);
            const auto *spruceLeavesBlock = registry.getBlock(&Blocks::SPRUCE_LEAVES);
            const auto *birchLeavesBlock = registry.getBlock(&Blocks::BIRCH_LEAVES);
            const auto *jungleLeavesBlock = registry.getBlock(&Blocks::JUNGLE_LEAVES);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::ExtendedNumericBlockData>(
                Range::from(release::r1_2_1), 0, [](const block::data::ExtendedNumericBlockData *d) { return d->getId() == 18; },
                [birchLeavesBlock, oakLeavesBlock, spruceLeavesBlock, jungleLeavesBlock](const level::block::Block *blk) {
                    return blk == oakLeavesBlock || blk == spruceLeavesBlock || blk == birchLeavesBlock || blk == jungleLeavesBlock;
                },
                [birchLeavesBlock, oakLeavesBlock, spruceLeavesBlock, jungleLeavesBlock](const block::data::ExtendedNumericBlockData *d) {
                    switch (d->getData() & 0x3) { // TODO other flags too but this is for instance rule
                    case 1:
                        return spruceLeavesBlock;
                    case 2:
                        return birchLeavesBlock;
                    case 3:
                        return jungleLeavesBlock;
                    default:
                        return oakLeavesBlock;
                    }
                },
                [birchLeavesBlock, spruceLeavesBlock, jungleLeavesBlock](const level::block::Block *blk) {
                    uint8_t data = 0; // TODO other flags too but this is for instance rule
                    if (blk == spruceLeavesBlock) {
                        data = 1;
                    } else if (blk == birchLeavesBlock) {
                        data = 2;
                    } else if (blk == jungleLeavesBlock) {
                        data = 3;
                    }

                    return std::make_unique<block::data::ExtendedNumericBlockData>(18, data);
                }));

            // id change
            doRegister(pipeline, Range::from(release::r1_2_1), &level::block::Blocks::NONE, 0, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE, 1, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GRASS_BLOCK, 2, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DIRT, 3, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::COBBLESTONE, 4, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_PLANKS, 5, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_SAPLING, 6, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BEDROCK, 7, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FLOWING_WATER, 8, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::WATER, 9, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FLOWING_LAVA, 10, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LAVA, 11, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SAND, 12, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GRAVEL, 13, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GOLD_ORE, 14, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::IRON_ORE, 15, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::COAL_ORE, 16, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_LOG, 17, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_LEAVES, 18, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SPONGE, 19, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GLASS, 20, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::WHITE_WOOL, 35, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::ORANGE_WOOL, 35, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MAGENTA_WOOL, 35, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LIGHT_BLUE_WOOL, 35, 3);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::YELLOW_WOOL, 35, 4);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LIME_WOOL, 35, 5);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PINK_WOOL, 35, 6);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GRAY_WOOL, 35, 7);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LIGHT_GRAY_WOOL, 35, 8);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CYAN_WOOL, 35, 9);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PURPLE_WOOL, 35, 10);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BLUE_WOOL, 35, 11);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BROWN_WOOL, 35, 12);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GREEN_WOOL, 35, 13);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::RED_WOOL, 35, 14);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BLACK_WOOL, 35, 15);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DANDELION, 37, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::POPPY, 38, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BROWN_MUSHROOM, 39, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::RED_MUSHROOM, 40, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GOLD_BLOCK, 41, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::IRON_BLOCK, 42, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SMOOTH_STONE_SLAB, 44, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BRICKS, 45, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::TNT, 46, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BOOKSHELF, 47, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MOSSY_COBBLESTONE, 48, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OBSIDIAN, 49, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::TORCH, 50, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FIRE, 51, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MOB_SPAWNER, 52, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_STAIRS, 53, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CHEST, 54, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_DUST, 55, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DIAMOND_ORE, 56, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DIAMOND_BLOCK, 57, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CRAFTING_TABLE, 58, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::WHEAT, 59, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FARMLAND, 60, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FURNACE, 61, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LIT_FURNACE, 62, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_SIGN, 63, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_DOOR, 64, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LADDER, 65, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::RAIL, 66, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::COBBLESTONE_STAIRS, 67, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LEVER, 69, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE_PRESSURE_PLATE, 70, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::IRON_DOOR, 71, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_PRESSURE_PLATE, 72, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_ORE, 73, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_TORCH, 76, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE_BUTTON, 77, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SNOW_LAYER, 78, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::ICE, 79, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SNOW_BLOCK, 80, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CACTUS, 81, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CLAY, 82, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SUGAR_CANE, 83, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::JUKEBOX, 84, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_FENCE, 85, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PUMPKIN, 86, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHERRACK, 87, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SOUL_SAND, 88, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GLOWSTONE, 89, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHER_PORTAL, 90, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GLOWING_PUMPKIN, 91, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CAKE, 92, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_REPEATER, 93, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::APRIL_FOOLS_CHEST, 95, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_TRAPDOOR, 96, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::INFESTED_STONE, 97, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::INFESTED_COBBLESTONE, 97, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::INFESTED_STONE_BRICKS, 97, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE_BRICKS, 98, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MOSSY_STONE_BRICKS, 98, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CRACKED_STONE_BRICKS, 98, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CHISELED_STONE_BRICKS, 98, 3);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BROWN_MUSHROOM_BLOCK, 99, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MUSHROOM_STEM, 99, 10);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::RED_MUSHROOM_BLOCK, 100, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::IRON_BARS, 101, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GLASS_PANE, 102, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MELON, 103, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PUMPKIN_STEM, 104, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MELON_STEM, 105, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::VINE, 106, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::OAK_FENCE_GATE, 107, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BRICK_STAIRS, 108, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE_BRICK_STAIRS, 109, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::MYCELIUM, 110, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LILY_PAD, 111, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHER_BRICKS, 112, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHER_BRICK_FENCE, 113, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHER_BRICK_STAIRS, 114, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NETHER_WART, 115, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::ENCHANTMENT_TABLE, 116, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BREWING_STAND, 117, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::CAULDRON, 118, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::END_PORTAL, 119, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::END_PORTAL_FRAME, 120, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::END_STONE, 121, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DRAGON_EGG, 122, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::REDSTONE_LAMP, 123, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BED, 26, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BIRCH_LOG, 17, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BIRCH_LEAVES, 18, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SPRUCE_SAPLING, 6, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BIRCH_SAPLING, 6, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::POWERED_RAIL, 27, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DETECTOR_RAIL, 28, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::COBWEB, 30, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DEAD_BUSH, 32, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GRASS, 31, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::FERN, 31, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PISTON, 33, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STICKY_PISTON, 29, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PISTON_HEAD, 34, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::PETRIFIED_OAK_SLAB, 44, 2);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SANDSTONE_SLAB, 44, 1);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SEAMLESS_STONE_SLAB, 44, 8);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::COBBLESTONE_SLAB, 44, 3);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BRICK_SLAB, 44, 4);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::STONE_BRICK_SLAB, 44, 5);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::SANDSTONE, 24, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::DISPENSER, 23, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::NOTE_BLOCK, 25, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LAPIS_ORE, 21, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::LAPIS_BLOCK, 22, 0);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::GREEN_WOOL, 35, 13);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BLUE_WOOL, 35, 11);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BROWN_WOOL, 35, 12);
            doRegister(pipeline, Range::from(release::r1_2_1), &Blocks::BLACK_WOOL, 35, 15);
        }
    }; // namespace lodestone
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
