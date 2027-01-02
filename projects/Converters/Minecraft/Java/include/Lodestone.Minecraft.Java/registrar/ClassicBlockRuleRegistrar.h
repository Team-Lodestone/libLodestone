//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/LodestoneJava.h"

#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java::registrar {
    class ClassicBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::ClassicBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace classic = java::versions::classic;
            namespace indev = java::versions::indev;

            doRegister(pipeline, Range::until(classic::c0_0_12a, indev::in20091223_0040), &Blocks::BEDROCK, 7);
            doRegister(pipeline, Range::until(classic::c0_0_12a, indev::in20091223_0040), &Blocks::FLOWING_WATER, 8);
            doRegister(pipeline, Range::until(classic::c0_0_12a, indev::in20091223_0040), &Blocks::WATER, 9);
            doRegister(pipeline, Range::until(classic::c0_0_12a, indev::in20091223_0040), &Blocks::FLOWING_LAVA, 10);
            doRegister(pipeline, Range::until(classic::c0_0_12a, indev::in20091223_0040), &Blocks::LAVA, 11);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::SAND, 12);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::GRAVEL, 13);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::GOLD_ORE, 14);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::IRON_ORE, 15);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::COAL_ORE, 16);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::OAK_LOG, 17);
            doRegister(pipeline, Range::until(classic::c0_0_14a, indev::in20091223_0040), &Blocks::OAK_LEAVES, 18);
            doRegister(pipeline, Range::until(classic::c0_0_19a, indev::in20091223_0040), &Blocks::SPONGE, 19);
            doRegister(pipeline, Range::until(classic::c0_0_19a, indev::in20091223_0040), &Blocks::GLASS, 20);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::RED_WOOL, 21);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::ORANGE_WOOL, 22);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::YELLOW_WOOL, 23);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::CHARTREUSE_WOOL, 24);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::GREEN_WOOL, 25);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::SPRING_GREEN_WOOL, 26);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::CYAN_WOOL, 27);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::CAPRI_WOOL, 28);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::ULTRAMARINE_WOOL, 29);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::PURPLE_WOOL, 30);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::VIOLET_WOOL, 31);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::MAGENTA_WOOL, 32);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::PINK_WOOL, 33);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::GRAY_WOOL, 34);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::LIGHT_GRAY_WOOL, 35);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::WHITE_WOOL, 36);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::DANDELION, 37);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::POPPY, 38);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::BROWN_MUSHROOM, 39);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::RED_MUSHROOM, 40);
            doRegister(pipeline, Range::until(classic::c0_0_20a, indev::in20091223_0040), &Blocks::GOLD_BLOCK, 41);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::IRON_BLOCK, 42);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::SMOOTH_STONE_SLAB, 44);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::BRICKS, 45);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::TNT, 46);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::BOOKSHELF, 47);
            doRegister(pipeline, Range::until(classic::c0_26st, indev::in20091223_0040), &Blocks::MOSSY_COBBLESTONE, 48);
            doRegister(pipeline, Range::until(classic::c0_28, indev::in20091223_0040), &Blocks::OBSIDIAN, 49);

            // CPE specific TODO move
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::COBBLESTONE_SLAB, 50);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::ROPE, 51);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::SANDSTONE, 52);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::SNOW_LAYER, 53);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::FIRE, 54);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::ICE, 60);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::CERAMIC_TILE, 61);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::MAGMA_BLOCK, 62);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::QUARTZ_PILLAR, 63);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::CRATE, 64);
            doRegister(pipeline, Range::only(classic::c0_30_CPE), &Blocks::STONE_BRICKS, 65);
        }
    }; // namespace lodestone
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_CLASSICBLOCKRULEREGISTRAR_H
