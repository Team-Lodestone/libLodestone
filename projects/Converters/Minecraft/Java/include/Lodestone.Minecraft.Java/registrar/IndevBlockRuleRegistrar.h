//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>
#include <Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h>

#include <Lodestone.Minecraft.Common/block/data/NumericBlockData.h>
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template <>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::common::block::data::NumericBlockData, lodestone::minecraft::java::IndevStage, lodestone::minecraft::java::JavaBlockConversionPipeline) {
  public:
    static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
        using Blocks = block::Blocks;
        using Range = level::types::EnumRange<java::IndevStage>;
        using enum java::IndevStage;

        doRegister(pipeline, Range::from(in20091223_1457), &level::block::Blocks::NONE, 0, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::STONE, 1, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::GRASS_BLOCK, 2, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::DIRT, 3, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::COBBLESTONE, 4, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::OAK_PLANKS, 5, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::OAK_SAPLING, 6, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::BEDROCK, 7, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::FLOWING_WATER, 8, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::WATER, 9, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::FLOWING_LAVA, 10, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::LAVA, 11, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::SAND, 12, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::GRAVEL, 13, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::GOLD_ORE, 14, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::IRON_ORE, 15, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::COAL_ORE, 16, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::OAK_LOG, 17, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::OAK_LEAVES, 18, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::SPONGE, 19, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::GLASS, 20, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::RED_WOOL, 21, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::ORANGE_WOOL, 22, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::YELLOW_WOOL, 23, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::CHARTREUSE_WOOL, 24, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::GREEN_WOOL, 25, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::SPRING_GREEN_WOOL, 26, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::CYAN_WOOL, 27, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::CAPRI_WOOL, 28, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::ULTRAMARINE_WOOL, 29, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::PURPLE_WOOL, 30, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::VIOLET_WOOL, 31, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::MAGENTA_WOOL, 32, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::PINK_WOOL, 33, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::GRAY_WOOL, 34, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::LIGHT_GRAY_WOOL, 35, 0);
        doRegister(pipeline, Range(in20091223_1457, java::InfdevStage::inf20100624), &Blocks::WHITE_WOOL, 36, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::DANDELION, 37, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::POPPY, 38, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::BROWN_MUSHROOM, 39, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::RED_MUSHROOM, 40, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::GOLD_BLOCK, 41, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::IRON_BLOCK, 42, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::SMOOTH_STONE_SLAB, 44, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::BRICKS, 45, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::TNT, 46, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::BOOKSHELF, 47, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::MOSSY_COBBLESTONE, 48, 0);
        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::OBSIDIAN, 49, 0);

        doRegister(pipeline, Range::from(in20091223_1457), &Blocks::TORCH, 50, 0);
        doRegister(pipeline, Range::from(in20100109_1939), &Blocks::FIRE, 51, 0);
        doRegister(pipeline, Range(in20100114, java::InfdevStage::inf20100625_1917), &Blocks::WATER_SPAWNER, 52, 0);
        doRegister(pipeline, Range(in20100122_2251, java::InfdevStage::inf20100625_1917), &Blocks::LAVA_SPAWNER, 53, 0);
        doRegister(pipeline, Range::from(in20100124_2119), &Blocks::CHEST, 54, 0);
        doRegister(pipeline, Range(in20100128_2200, java::AlphaStage::a1_0_1), &Blocks::GEAR, 55, 0);
        doRegister(pipeline, Range::from(in20100128_2200), &Blocks::DIAMOND_ORE, 56, 0);
        doRegister(pipeline, Range::from(in20100128_2200), &Blocks::DIAMOND_BLOCK, 57, 0);
        doRegister(pipeline, Range::from(in20100129_2332), &Blocks::CRAFTING_TABLE, 58, 0);
        doRegister(pipeline, Range::from(in20100206_2034), &Blocks::WHEAT, 59, 0);
        doRegister(pipeline, Range::from(in20100206_2034), &Blocks::FARMLAND, 60, 0);
        doRegister(pipeline, Range::from(in20100219), &Blocks::FURNACE, 61, 0);
        doRegister(pipeline, Range::from(in20100219), &Blocks::LIT_FURNACE, 62, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using IndevBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<lodestone::minecraft::common::block::data::NumericBlockData, IndevStage, JavaBlockConversionPipeline>;
}

#endif // LODESTONE_INDEVBLOCKRULEREGISTRAR_H
