//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::NumericBlockData,
                                           lodestone::minecraft::java::stages::Index::indev,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &level::block::Blocks::NONE,
                   0,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::STONE, 1, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::GRASS_BLOCK, 2, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::DIRT, 3, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::COBBLESTONE, 4, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_PLANKS, 5, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_SAPLING, 6, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::BEDROCK, 7, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::FLOWING_WATER, 8, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::WATER, 9, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::FLOWING_LAVA, 10, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::LAVA, 11, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::SAND, 12, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::GRAVEL, 13, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::GOLD_ORE, 14, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::IRON_ORE, 15, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::COAL_ORE, 16, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_LOG, 17, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_LEAVES, 18, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::SPONGE, 19, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::GLASS, 20, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::RED_WOOL, 21, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::ORANGE_WOOL, 22, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::YELLOW_WOOL, 23, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::CHARTREUSE_WOOL, 24, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::GREEN_WOOL, 25, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::SPRING_GREEN_WOOL, 26, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::CYAN_WOOL, 27, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::CAPRI_WOOL, 28, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::ULTRAMARINE_WOOL, 29, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::PURPLE_WOOL, 30, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::VIOLET_WOOL, 31, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::MAGENTA_WOOL, 32, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::PINK_WOOL, 33, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::GRAY_WOOL, 34, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::LIGHT_GRAY_WOOL, 35, 0);
        doRegister(pipeline, Range(java::versions::indev::in20091223_1457.ordinal,
                                   java::versions::infdev::inf20100624.ordinal), &Blocks::WHITE_WOOL, 36, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::DANDELION, 37, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::POPPY, 38, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::BROWN_MUSHROOM, 39,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::RED_MUSHROOM, 40, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::GOLD_BLOCK, 41, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::IRON_BLOCK, 42, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal),
                   &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::SMOOTH_STONE_SLAB,
                   44,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::BRICKS, 45, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::TNT, 46, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::BOOKSHELF, 47, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::MOSSY_COBBLESTONE,
                   48,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::OBSIDIAN, 49, 0);

        doRegister(pipeline, Range::from(java::versions::indev::in20091223_1457.ordinal), &Blocks::TORCH, 50, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100109_1939.ordinal), &Blocks::FIRE, 51, 0);
        doRegister(pipeline, Range(java::versions::indev::in20100114.ordinal,
                                   java::versions::infdev::inf20100625_1917.ordinal), &Blocks::WATER_SPAWNER, 52, 0);
        doRegister(pipeline, Range(java::versions::indev::in20100122_2251.ordinal,
                                   java::versions::infdev::inf20100625_1917.ordinal), &Blocks::LAVA_SPAWNER, 53, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100124_2119.ordinal), &Blocks::CHEST, 54, 0);
        doRegister(pipeline, Range(java::versions::indev::in20100128_2200.ordinal,
                                   java::versions::alpha::a1_0_1.ordinal),
                   &Blocks::GEAR, 55, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100128_2200.ordinal), &Blocks::DIAMOND_ORE, 56, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100128_2200.ordinal), &Blocks::DIAMOND_BLOCK, 57,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100129_2332.ordinal), &Blocks::CRAFTING_TABLE, 58,
                   0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100206_2034.ordinal), &Blocks::WHEAT, 59, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100206_2034.ordinal), &Blocks::FARMLAND, 60, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100219.ordinal), &Blocks::FURNACE, 61, 0);
        doRegister(pipeline, Range::from(java::versions::indev::in20100219.ordinal), &Blocks::LIT_FURNACE, 62, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using IndevBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::NumericBlockData,
        stages::Index::indev, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_INDEVBLOCKRULEREGISTRAR_H
