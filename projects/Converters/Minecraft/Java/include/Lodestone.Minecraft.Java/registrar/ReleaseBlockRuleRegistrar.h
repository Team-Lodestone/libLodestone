//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
#define LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ExtendedNumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::ExtendedNumericBlockData,
                                           lodestone::minecraft::java::stages::Index::release,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        //NOTE: anvil uses 8bit per block, 8 bit plus 4 bit extended block id (extended stored elsewhere)
        //new blocks
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_LAMP, 123, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CHISELED_STONE_BRICKS, 98,
                   3);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_LOG, 17, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_LEAVES, 18, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BIRCH_LOG, 17, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BIRCH_LEAVES, 18, 2);

        //id change
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &level::block::Blocks::NONE, 0, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE, 1, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GRASS_BLOCK, 2, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DIRT, 3, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::COBBLESTONE, 4, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_PLANKS, 5, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_SAPLING, 6, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BEDROCK, 7, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FLOWING_WATER, 8, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::WATER, 9, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FLOWING_LAVA, 10, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LAVA, 11, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SAND, 12, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GRAVEL, 13, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GOLD_ORE, 14, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::IRON_ORE, 15, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::COAL_ORE, 16, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_LOG, 17, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_LEAVES, 18, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SPONGE, 19, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GLASS, 20, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::WHITE_WOOL, 35, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::ORANGE_WOOL, 35, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MAGENTA_WOOL, 35, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LIGHT_BLUE_WOOL, 35, 3);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::YELLOW_WOOL, 35, 4);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LIME_WOOL, 35, 5);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PINK_WOOL, 35, 6);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GRAY_WOOL, 35, 7);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LIGHT_GRAY_WOOL, 35, 8);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CYAN_WOOL, 35, 9);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PURPLE_WOOL, 35, 10);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BLUE_WOOL, 35, 11);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BROWN_WOOL, 35, 12);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GREEN_WOOL, 35, 13);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::RED_WOOL, 35, 14);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BLACK_WOOL, 35, 15);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DANDELION, 37, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::POPPY, 38, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BROWN_MUSHROOM, 39, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::RED_MUSHROOM, 40, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GOLD_BLOCK, 41, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::IRON_BLOCK, 42, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43,
                   0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SMOOTH_STONE_SLAB, 44, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BRICKS, 45, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::TNT, 46, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BOOKSHELF, 47, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MOSSY_COBBLESTONE, 48, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OBSIDIAN, 49, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::TORCH, 50, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FIRE, 51, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MOB_SPAWNER, 52, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_STAIRS, 53, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CHEST, 54, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_DUST, 55, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DIAMOND_ORE, 56, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DIAMOND_BLOCK, 57, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CRAFTING_TABLE, 58, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::WHEAT, 59, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FARMLAND, 60, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FURNACE, 61, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LIT_FURNACE, 62, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_SIGN, 63, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_DOOR, 64, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LADDER, 65, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::RAIL, 66, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::COBBLESTONE_STAIRS, 67, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LEVER, 69, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE_PRESSURE_PLATE, 70, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::IRON_DOOR, 71, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_PRESSURE_PLATE, 72, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_ORE, 73, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_TORCH, 76, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE_BUTTON, 77, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SNOW_LAYER, 78, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::ICE, 79, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SNOW_BLOCK, 80, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CACTUS, 81, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CLAY, 82, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SUGAR_CANE, 83, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::JUKEBOX, 84, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_FENCE, 85, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PUMPKIN, 86, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHERRACK, 87, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SOUL_SAND, 88, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GLOWSTONE, 89, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHER_PORTAL, 90, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GLOWING_PUMPKIN, 91, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CAKE, 92, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_REPEATER, 93, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::APRIL_FOOLS_CHEST, 95, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_TRAPDOOR, 96, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::INFESTED_STONE, 97, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::INFESTED_COBBLESTONE, 97, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::INFESTED_STONE_BRICKS, 97,
                   2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE_BRICKS, 98, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MOSSY_STONE_BRICKS, 98, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CRACKED_STONE_BRICKS, 98, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CHISELED_STONE_BRICKS, 98,
                   3);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BROWN_MUSHROOM_BLOCK, 99, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MUSHROOM_STEM, 99, 10);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::RED_MUSHROOM_BLOCK, 100, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::IRON_BARS, 101, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GLASS_PANE, 102, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MELON, 103, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PUMPKIN_STEM, 104, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MELON_STEM, 105, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::VINE, 106, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::OAK_FENCE_GATE, 107, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BRICK_STAIRS, 108, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE_BRICK_STAIRS, 109, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::MYCELIUM, 110, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LILY_PAD, 111, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHER_BRICKS, 112, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHER_BRICK_FENCE, 113, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHER_BRICK_STAIRS, 114, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NETHER_WART, 115, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::ENCHANTMENT_TABLE, 116, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BREWING_STAND, 117, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::CAULDRON, 118, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::END_PORTAL, 119, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::END_PORTAL_FRAME, 120, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::END_STONE, 121, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DRAGON_EGG, 122, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::REDSTONE_LAMP, 123, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BED, 26, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BIRCH_LOG, 17, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BIRCH_LEAVES, 18, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SPRUCE_SAPLING, 6, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BIRCH_SAPLING, 6, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::POWERED_RAIL, 27, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DETECTOR_RAIL, 28, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::COBWEB, 30, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DEAD_BUSH, 32, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GRASS, 31, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::FERN, 31, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PISTON, 33, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STICKY_PISTON, 29, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PISTON_HEAD, 34, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::PETRIFIED_OAK_SLAB, 44, 2);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SANDSTONE_SLAB, 44, 1);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SEAMLESS_STONE_SLAB, 44, 8);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::COBBLESTONE_SLAB, 44, 3);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BRICK_SLAB, 44, 4);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::STONE_BRICK_SLAB, 44, 5);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::SANDSTONE, 24, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::DISPENSER, 23, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::NOTE_BLOCK, 25, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LAPIS_ORE, 21, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::LAPIS_BLOCK, 22, 0);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::GREEN_WOOL, 35, 13);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BLUE_WOOL, 35, 11);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BROWN_WOOL, 35, 12);
        doRegister(pipeline, Range::from(java::versions::release::r1_2_1.ordinal), &Blocks::BLACK_WOOL, 35, 15);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using ReleaseBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::ExtendedNumericBlockData,
        stages::Index::release, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_RELEASEBLOCKRULEREGISTRAR_H
