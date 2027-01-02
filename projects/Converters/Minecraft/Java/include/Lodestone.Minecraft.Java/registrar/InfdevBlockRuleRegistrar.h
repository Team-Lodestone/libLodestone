//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java::registrar {
    class InfdevBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::NumericBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace infdev = java::versions::infdev;
            namespace release = java::versions::release;

            doRegister(pipeline, Range::until(infdev::inf20100607, release::snap_12w07a), &Blocks::OAK_SIGN, 63, 0);
            doRegister(pipeline, Range::until(infdev::inf20100607, release::snap_12w07a), &Blocks::OAK_DOOR, 64, 0);
            doRegister(pipeline, Range::until(infdev::inf20100607, release::snap_12w07a), &Blocks::LADDER, 65, 0);
            doRegister(pipeline, Range::until(infdev::inf20100618, release::snap_12w07a), &Blocks::RAIL, 66, 0);
            doRegister(pipeline, Range::until(infdev::inf20100624, release::snap_12w07a), &Blocks::WHITE_WOOL, 35, 0);

            // TODO substitutions for now
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::RED_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::ORANGE_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::YELLOW_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::CHARTREUSE_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::GREEN_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::LIME_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::SPRING_GREEN_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::CYAN_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::CAPRI_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::LIGHT_BLUE_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::ULTRAMARINE_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::PURPLE_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::VIOLET_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::MAGENTA_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::PINK_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::GRAY_WOOL, 35, 0);
            // doRegister(pipeline, Range::from(infdev::inf20100624), &Blocks::LIGHT_GRAY_WOOL, 35, 0);

            doRegister(pipeline, Range::until(infdev::inf20100625_1917, release::snap_12w07a), &Blocks::MOB_SPAWNER, 52, 0);
            doRegister(pipeline, Range::until(infdev::inf20100629, release::snap_12w07a), &Blocks::OAK_STAIRS, 53, 0);
            doRegister(pipeline, Range::until(infdev::inf20100629, release::snap_12w07a), &Blocks::COBBLESTONE_STAIRS, 67, 0);
        }
    }; // namespace lodestone
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_INFDEVBLOCKRULEREGISTRAR_H
