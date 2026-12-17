//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>
#include <Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h>

#include <Lodestone.Minecraft.Common/block/data/NumericBlockData.h>
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template <>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::common::block::data::NumericBlockData, lodestone::minecraft::java::InfdevStage, lodestone::minecraft::java::JavaBlockConversionPipeline) {
  public:
    static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
        using Blocks = block::Blocks;
        using Range = level::types::EnumRange<java::InfdevStage>;
        using enum java::InfdevStage;

        doRegister(pipeline, Range::from(inf20100607), &Blocks::OAK_SIGN, 63, 0);
        doRegister(pipeline, Range::from(inf20100607), &Blocks::OAK_DOOR, 64, 0);
        doRegister(pipeline, Range::from(inf20100607), &Blocks::LADDER, 65, 0);
        doRegister(pipeline, Range::from(inf20100618), &Blocks::RAIL, 66, 0);
        doRegister(pipeline, Range::from(inf20100624), &Blocks::WHITE_WOOL, 35, 0);

        // TODO substitutions for now
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::RED_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::ORANGE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::YELLOW_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::CHARTREUSE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::GREEN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::LIME_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::SPRING_GREEN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::CYAN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::CAPRI_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::LIGHT_BLUE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::ULTRAMARINE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::PURPLE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::VIOLET_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::MAGENTA_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::PINK_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::GRAY_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(inf20100624), &Blocks::LIGHT_GRAY_WOOL, 35, 0);

        doRegister(pipeline, Range::from(inf20100625_1917), &Blocks::MOB_SPAWNER, 52, 0);
        doRegister(pipeline, Range::from(inf20100629), &Blocks::OAK_STAIRS, 53, 0);
        doRegister(pipeline, Range::from(inf20100629), &Blocks::COBBLESTONE_STAIRS, 67, 0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using InfdevBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<lodestone::minecraft::common::block::data::NumericBlockData, InfdevStage, JavaBlockConversionPipeline>;
}

#endif // LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
