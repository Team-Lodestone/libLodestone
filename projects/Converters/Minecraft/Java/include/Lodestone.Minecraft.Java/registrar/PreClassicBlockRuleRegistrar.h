//
// Created by zach on 11/13/26.
//

#ifndef LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java::registrar {
    class PreClassicBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::ClassicBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace pre_classic = java::versions::pre_classic;
            namespace indev = java::versions::indev;

            doRegister(pipeline, Range::until(pre_classic::rd131655, indev::in20091223_0040), &level::block::Blocks::NONE, 0);
            doRegister(pipeline, Range::until(pre_classic::rd131655, indev::in20091223_0040), &Blocks::STONE, 1);
            doRegister(pipeline, Range::until(pre_classic::rd131655, indev::in20091223_0040), &Blocks::GRASS_BLOCK, 2);
            doRegister(pipeline, Range::until(pre_classic::rd20090515, indev::in20091223_0040), &Blocks::DIRT, 3);
            doRegister(pipeline, Range::until(pre_classic::rd20090515, indev::in20091223_0040), &Blocks::COBBLESTONE, 4);
            doRegister(pipeline, Range::until(pre_classic::rd20090515, indev::in20091223_0040), &Blocks::OAK_PLANKS, 5);
            doRegister(pipeline, Range::until(pre_classic::rd161348, indev::in20091223_0040), &Blocks::OAK_SAPLING, 6);
        }
    };
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H