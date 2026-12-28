//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::NumericBlockData,
                                           lodestone::minecraft::java::stages::Index::infdev,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;

        doRegister(pipeline, Range::from(java::versions::infdev::inf20100607.ordinal), &Blocks::OAK_SIGN, 63, 0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100607.ordinal), &Blocks::OAK_DOOR, 64, 0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100607.ordinal), &Blocks::LADDER, 65, 0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100618.ordinal), &Blocks::RAIL, 66, 0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::WHITE_WOOL, 35, 0);

        // TODO substitutions for now
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::RED_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::ORANGE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::YELLOW_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::CHARTREUSE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::GREEN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::LIME_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::SPRING_GREEN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::CYAN_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::CAPRI_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::LIGHT_BLUE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::ULTRAMARINE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::PURPLE_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::VIOLET_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::MAGENTA_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::PINK_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::GRAY_WOOL, 35, 0);
        // doRegister(pipeline, Range::from(java::versions::infdev::inf20100624.ordinal), &Blocks::LIGHT_GRAY_WOOL, 35, 0);

        doRegister(pipeline, Range::from(java::versions::infdev::inf20100625_1917.ordinal), &Blocks::MOB_SPAWNER, 52,
                   0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100629.ordinal), &Blocks::OAK_STAIRS, 53, 0);
        doRegister(pipeline, Range::from(java::versions::infdev::inf20100629.ordinal), &Blocks::COBBLESTONE_STAIRS, 67,
                   0);
    }
}; // namespace lodestone

namespace lodestone::minecraft::java::registrar {
    using InfdevBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::NumericBlockData,
        stages::Index::infdev, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
