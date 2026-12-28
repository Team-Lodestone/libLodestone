//
// Created by zach on 11/13/26.
//

#ifndef LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#define LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>


template<>
class LODESTONE_INSTANTIATE_BLOCKREGISTRAR(lodestone::minecraft::java::block::data::ClassicBlockData,
                                           lodestone::minecraft::java::stages::Index::pre_classic,
                                           lodestone::conversion::block::version::VersionedBlockIO) {
public:
    static void doRegisterAll(lodestone::conversion::block::version::VersionedBlockIO &pipeline) {
        using Blocks = block::Blocks;
        using Stage = java::stages::Index;
        using Range = level::types::EnumRange<Stage>;
        using enum Stage;
        std::cout << java::versions::pre_classic::rd20090515.ordinal << "\n" << java::versions::indev::in20091223_1457.ordinal << std::endl;

        doRegister(pipeline, Range(java::versions::pre_classic::rd131655.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &level::block::Blocks::NONE, 0);
        doRegister(pipeline, Range(java::versions::pre_classic::rd131655.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::STONE, 1);
        doRegister(pipeline, Range(java::versions::pre_classic::rd131655.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::GRASS_BLOCK, 2);
        doRegister(pipeline, Range(java::versions::pre_classic::rd20090515.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::DIRT, 3);
        doRegister(pipeline, Range(java::versions::pre_classic::rd20090515.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::COBBLESTONE, 4);
        doRegister(pipeline, Range(java::versions::pre_classic::rd20090515.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_PLANKS, 5);
        doRegister(pipeline, Range(java::versions::pre_classic::rd161348.ordinal,
                                   java::versions::indev::in20091223_1457.ordinal), &Blocks::OAK_SAPLING, 6);
    }
};

namespace lodestone::minecraft::java::registrar {
    using PreClassicBlockRuleRegistrar = common::registrar::BlockRuleRegistrar<block::data::ClassicBlockData,
        stages::Index::pre_classic, conversion::block::version::VersionedBlockIO>;
}

#endif // LODESTONE_PRECLASSICBLOCKRULEREGISTRAR_H
