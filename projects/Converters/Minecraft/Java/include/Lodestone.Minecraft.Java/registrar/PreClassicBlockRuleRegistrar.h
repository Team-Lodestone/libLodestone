//
// Created by zach on 11/13/26.
//

#ifndef LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>
#include <Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h>

#include <Lodestone.Minecraft.Common/block/data/ClassicBlockData.h>
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>


template <>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::common::block::data::ClassicBlockData, lodestone::minecraft::java::PreClassicStage, lodestone::minecraft::java::JavaBlockConversionPipeline) {
public:
    static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
        using Blocks = block::Blocks;
        using Range = level::types::EnumRange<java::PreClassicStage>;
        using enum java::PreClassicStage;

        doRegister(pipeline, Range(rd131655, java::IndevStage::in20091223_1457), &level::block::Blocks::NONE, 0);
        doRegister(pipeline, Range(rd131655, java::IndevStage::in20091223_1457), &Blocks::STONE, 1);
        doRegister(pipeline, Range(rd131655, java::IndevStage::in20091223_1457), &Blocks::GRASS_BLOCK, 2);
        doRegister(pipeline, Range(rd20090515, java::IndevStage::in20091223_1457), &Blocks::DIRT, 3);
        doRegister(pipeline, Range(rd20090515, java::IndevStage::in20091223_1457), &Blocks::COBBLESTONE, 4);
        doRegister(pipeline, Range(rd20090515, java::IndevStage::in20091223_1457), &Blocks::OAK_PLANKS, 5);
        doRegister(pipeline, Range(rd161348, java::IndevStage::in20091223_1457), &Blocks::OAK_SAPLING, 6);
    }
};

namespace lodestone::minecraft::java::registrar {
    using PreClassicBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<lodestone::minecraft::common::block::data::ClassicBlockData, PreClassicStage, JavaBlockConversionPipeline>;
}

#endif // LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H