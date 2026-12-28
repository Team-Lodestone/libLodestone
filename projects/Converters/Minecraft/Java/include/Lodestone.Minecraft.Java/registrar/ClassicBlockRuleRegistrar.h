//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/LodestoneJava.h"

#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::ClassicBlockData,
                                           lodestone::minecraft::java::stages::Index::classic,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        doRegister(pipeline, Range(java::versions::classic::c0_0_12a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::BEDROCK, 7);
        doRegister(pipeline, Range(java::versions::classic::c0_0_12a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::FLOWING_WATER, 8);
        doRegister(pipeline, Range(java::versions::classic::c0_0_12a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::WATER, 9);
        doRegister(pipeline, Range(java::versions::classic::c0_0_12a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::FLOWING_LAVA, 10);
        doRegister(pipeline, Range(java::versions::classic::c0_0_12a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::LAVA, 11);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::SAND, 12);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GRAVEL, 13);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GOLD_ORE, 14);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::IRON_ORE, 15);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::COAL_ORE, 16);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_LOG, 17);
        doRegister(pipeline, Range(java::versions::classic::c0_0_14a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_LEAVES, 18);
        doRegister(pipeline, Range(java::versions::classic::c0_0_19a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::SPONGE, 19);
        doRegister(pipeline, Range(java::versions::classic::c0_0_19a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GLASS, 20);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::RED_WOOL, 21);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::ORANGE_WOOL, 22);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::YELLOW_WOOL, 23);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::CHARTREUSE_WOOL, 24);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GREEN_WOOL, 25);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::SPRING_GREEN_WOOL, 26);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::CYAN_WOOL, 27);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::CAPRI_WOOL, 28);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::ULTRAMARINE_WOOL, 29);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::PURPLE_WOOL, 30);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::VIOLET_WOOL, 31);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::MAGENTA_WOOL, 32);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::PINK_WOOL, 33);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GRAY_WOOL, 34);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::LIGHT_GRAY_WOOL, 35);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::WHITE_WOOL, 36);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::DANDELION, 37);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::POPPY, 38);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::BROWN_MUSHROOM, 39);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::RED_MUSHROOM, 40);
        doRegister(pipeline, Range(java::versions::classic::c0_0_20a.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GOLD_BLOCK, 41);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::IRON_BLOCK, 42);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::DOUBLE_SMOOTH_STONE_SLAB,
                   43);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::SMOOTH_STONE_SLAB, 44);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::BRICKS, 45);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::TNT, 46);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::BOOKSHELF, 47);
        doRegister(pipeline, Range(java::versions::classic::c0_26st.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::MOSSY_COBBLESTONE, 48);
        doRegister(pipeline,
                   Range(java::versions::classic::c0_28.ordinal, java::versions::indev::in20091223_1457.ordinal),
                   &Blocks::OBSIDIAN, 49);

        // CPE specific TODO move
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::COBBLESTONE_SLAB, 50);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::ROPE, 51);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::SANDSTONE, 52);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::SNOW_LAYER, 53);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::FIRE, 54);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::ICE, 60);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::CERAMIC_TILE, 61);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::MAGMA_BLOCK, 62);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::QUARTZ_PILLAR, 63);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::CRATE, 64);
        doRegister(pipeline, Range::only(java::versions::classic::c0_30_CPE.ordinal), &Blocks::STONE_BRICKS, 65);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using ClassicBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::ClassicBlockData,
        stages::Index::classic, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
