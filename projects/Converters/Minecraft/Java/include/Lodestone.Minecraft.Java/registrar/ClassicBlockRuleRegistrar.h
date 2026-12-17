//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/LodestoneJava.h"

#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>
#include <Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h>

#include <Lodestone.Minecraft.Common/block/data/ClassicBlockData.h>
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template <>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::common::block::data::ClassicBlockData, lodestone::minecraft::java::ClassicStage, lodestone::minecraft::java::JavaBlockConversionPipeline) {
  public:
    static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
        using Blocks = block::Blocks;
        using Range = level::types::EnumRange<java::ClassicStage>;
        using enum java::ClassicStage;

        doRegister(pipeline, Range(c0_0_12a, java::IndevStage::in20091223_1457), &Blocks::BEDROCK, 7);
        doRegister(pipeline, Range(c0_0_12a, java::IndevStage::in20091223_1457), &Blocks::FLOWING_WATER, 8);
        doRegister(pipeline, Range(c0_0_12a, java::IndevStage::in20091223_1457), &Blocks::WATER, 9);
        doRegister(pipeline, Range(c0_0_12a, java::IndevStage::in20091223_1457), &Blocks::FLOWING_LAVA, 10);
        doRegister(pipeline, Range(c0_0_12a, java::IndevStage::in20091223_1457), &Blocks::LAVA, 11);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::SAND, 12);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::GRAVEL, 13);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::GOLD_ORE, 14);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::IRON_ORE, 15);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::COAL_ORE, 16);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::OAK_LOG, 17);
        doRegister(pipeline, Range(c0_0_14a, java::IndevStage::in20091223_1457), &Blocks::OAK_LEAVES, 18);
        doRegister(pipeline, Range(c0_0_19a, java::IndevStage::in20091223_1457), &Blocks::SPONGE, 19);
        doRegister(pipeline, Range(c0_0_19a, java::IndevStage::in20091223_1457), &Blocks::GLASS, 20);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::RED_WOOL, 21);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::ORANGE_WOOL, 22);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::YELLOW_WOOL, 23);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::CHARTREUSE_WOOL, 24);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::GREEN_WOOL, 25);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::SPRING_GREEN_WOOL, 26);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::CYAN_WOOL, 27);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::CAPRI_WOOL, 28);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::ULTRAMARINE_WOOL, 29);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::PURPLE_WOOL, 30);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::VIOLET_WOOL, 31);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::MAGENTA_WOOL, 32);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::PINK_WOOL, 33);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::GRAY_WOOL, 34);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::LIGHT_GRAY_WOOL, 35);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::WHITE_WOOL, 36);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::DANDELION, 37);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::POPPY, 38);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::BROWN_MUSHROOM, 39);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::RED_MUSHROOM, 40);
        doRegister(pipeline, Range(c0_0_20a, java::IndevStage::in20091223_1457), &Blocks::GOLD_BLOCK, 41);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::IRON_BLOCK, 42);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::SMOOTH_STONE_SLAB, 44);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::BRICKS, 45);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::TNT, 46);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::BOOKSHELF, 47);
        doRegister(pipeline, Range(c0_26st, java::IndevStage::in20091223_1457), &Blocks::MOSSY_COBBLESTONE, 48);
        doRegister(pipeline, Range(c0_28, java::IndevStage::in20091223_1457), &Blocks::OBSIDIAN, 49);

        // CPE specific TODO move
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::COBBLESTONE_SLAB, 50);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::ROPE, 51);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::SANDSTONE, 52);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::SNOW_LAYER, 53);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::FIRE, 54);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::ICE, 60);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::CERAMIC_TILE, 61);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::MAGMA_BLOCK, 62);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::QUARTZ_PILLAR, 63);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::CRATE, 64);
        doRegister(pipeline, Range::only(c0_30_CPE), &Blocks::STONE_BRICKS, 65);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using ClassicBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<lodestone::minecraft::common::block::data::ClassicBlockData, ClassicStage, JavaBlockConversionPipeline>;
}

#endif // LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
