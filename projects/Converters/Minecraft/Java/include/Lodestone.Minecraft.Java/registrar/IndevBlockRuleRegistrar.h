//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#define LODESTONE_INDEVBLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java::registrar {
    class IndevBlockRuleRegistrar : public common::registrar::IBlockRuleRegistrar<block::data::NumericBlockData, JavaBlockConversionPipeline> {
      public:
        static void doRegisterAll(java::JavaBlockConversionPipeline &pipeline) {
            using Blocks = common::block::Blocks;
            namespace indev = java::versions::indev;
            namespace infdev = java::versions::infdev;
            namespace alpha = java::versions::alpha;
            namespace beta = java::versions::beta;
            namespace release = java::versions::release;

            auto &registry = level::block::BlockRegistry::getInstance();

            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &level::block::Blocks::NONE, 0, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::STONE, 1, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::GRASS_BLOCK, 2, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::DIRT, 3, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::COBBLESTONE, 4, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::OAK_PLANKS, 5, 0);

            const auto *oakSaplingBlock = registry.getBlock(&Blocks::OAK_SAPLING);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(indev::in20091223_1457, beta::b1_5), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 6; },
                [oakSaplingBlock](const level::block::Block *blk) { return blk == oakSaplingBlock; },
                [oakSaplingBlock](const block::data::NumericBlockData *d) { return oakSaplingBlock; },
                [](const level::block::Block *blk) { return std::make_unique<block::data::NumericBlockData>(6, 0); }));

            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::BEDROCK, 7, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::FLOWING_WATER, 8, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::WATER, 9, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::FLOWING_LAVA, 10, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::LAVA, 11, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::SAND, 12, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::GRAVEL, 13, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::GOLD_ORE, 14, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::IRON_ORE, 15, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::COAL_ORE, 16, 0);

            const auto *oakLogBlock = registry.getBlock(&Blocks::OAK_LOG);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(indev::in20091223_1457, beta::b1_2), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 17; },
                [oakLogBlock](const level::block::Block *blk) { return blk == oakLogBlock; }, [oakLogBlock](const block::data::NumericBlockData *) { return oakLogBlock; },
                [](const level::block::Block *blk) { return std::make_unique<block::data::NumericBlockData>(17, 0); }));

            const auto *oakLeavesBlock = registry.getBlock(&Blocks::OAK_LEAVES);
            pipeline.registerTypeRule(common::pipeline::BlockPipelineRuleFactory::createRule<block::data::NumericBlockData>(
                Range::until(indev::in20091223_1457, beta::b1_2), 0, [](const block::data::NumericBlockData *d) { return d->getId() == 18; },
                [oakLeavesBlock](const level::block::Block *blk) { return blk == oakLeavesBlock; },
                [oakLeavesBlock](const block::data::NumericBlockData *d) { return oakLeavesBlock; },
                [](const level::block::Block *blk) { return std::make_unique<block::data::NumericBlockData>(18, 0); }));

            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::SPONGE, 19, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::GLASS, 20, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::RED_WOOL, 21, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::ORANGE_WOOL, 22, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::YELLOW_WOOL, 23, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::CHARTREUSE_WOOL, 24, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::GREEN_WOOL, 25, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::SPRING_GREEN_WOOL, 26, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::CYAN_WOOL, 27, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::CAPRI_WOOL, 28, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::ULTRAMARINE_WOOL, 29, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::PURPLE_WOOL, 30, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::VIOLET_WOOL, 31, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::MAGENTA_WOOL, 32, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::PINK_WOOL, 33, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::GRAY_WOOL, 34, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::LIGHT_GRAY_WOOL, 35, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, infdev::inf20100624), &Blocks::WHITE_WOOL, 36, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::DANDELION, 37, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::POPPY, 38, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::BROWN_MUSHROOM, 39, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::RED_MUSHROOM, 40, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::GOLD_BLOCK, 41, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::IRON_BLOCK, 42, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::DOUBLE_SMOOTH_STONE_SLAB, 43, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::SMOOTH_STONE_SLAB, 44, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::BRICKS, 45, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::TNT, 46, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::BOOKSHELF, 47, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::MOSSY_COBBLESTONE, 48, 0);
            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::OBSIDIAN, 49, 0);

            doRegister(pipeline, Range::until(indev::in20091223_1457, release::snap_12w07a), &Blocks::TORCH, 50, 0);
            doRegister(pipeline, Range::until(indev::in20100109_1939, release::snap_12w07a), &Blocks::FIRE, 51, 0);
            doRegister(pipeline, Range::until(indev::in20100114, infdev::inf20100625_1917), &Blocks::WATER_SPAWNER, 52, 0);
            doRegister(pipeline, Range::until(indev::in20100122_2251, infdev::inf20100625_1917), &Blocks::LAVA_SPAWNER, 53, 0);
            doRegister(pipeline, Range::until(indev::in20100124_2119, release::snap_12w07a), &Blocks::CHEST, 54, 0);
            doRegister(pipeline, Range::until(indev::in20100128_2200, alpha::a1_0_1), &Blocks::GEAR, 55, 0);
            doRegister(pipeline, Range::until(indev::in20100128_2200, release::snap_12w07a), &Blocks::DIAMOND_ORE, 56, 0);
            doRegister(pipeline, Range::until(indev::in20100128_2200, release::snap_12w07a), &Blocks::DIAMOND_BLOCK, 57, 0);
            doRegister(pipeline, Range::until(indev::in20100129_2332, release::snap_12w07a), &Blocks::CRAFTING_TABLE, 58, 0);
            doRegister(pipeline, Range::until(indev::in20100206_2034, release::snap_12w07a), &Blocks::WHEAT, 59, 0);
            doRegister(pipeline, Range::until(indev::in20100206_2034, release::snap_12w07a), &Blocks::FARMLAND, 60, 0);
            doRegister(pipeline, Range::until(indev::in20100219, release::snap_12w07a), &Blocks::FURNACE, 61, 0);
            doRegister(pipeline, Range::until(indev::in20100219, release::snap_12w07a), &Blocks::LIT_FURNACE, 62, 0);
        }
    }; // namespace lodestone
} // namespace lodestone::minecraft::java::registrar

#endif // LODESTONE_INDEVBLOCKRULEREGISTRAR_H
