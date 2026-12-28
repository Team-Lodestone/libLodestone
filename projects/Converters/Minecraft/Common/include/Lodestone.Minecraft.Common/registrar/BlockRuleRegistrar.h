//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_BLOCKRULEREGISTRAR_H
#define LODESTONE_BLOCKRULEREGISTRAR_H

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>
#include <Lodestone.Conversion/block/VersionedBlockIO.h>

#include <concepts>

#include <Lodestone.Level/types/Range.h>

#define LODESTONE_INSTANTIATE_BLOCKREGISTRAR(TData, TStage, TPipeline) \
    lodestone::minecraft::common::registrar::BlockRuleRegistrar<TData, TStage, TPipeline> : public IBlockRuleRegistrar<TData, TStage, TPipeline>

namespace lodestone::minecraft::common::registrar {
    template<typename TData, auto TStage, typename TPipeline>
        requires std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
    class IBlockRuleRegistrar {
    public:
        using PipelineScope = TPipeline::Scope;

        using StageEnum = decltype(TStage);
        using Range = level::types::EnumRange<StageEnum>;

    protected:
        static void registerRange(lodestone::conversion::block::version::VersionedBlockIO &io,
                                  const level::types::Range<PipelineScope> &range,
                                  const lodestone::common::registry::Identifier *id,
                                  lodestone::conversion::block::data::AbstractBlockData *data) {
            io.registerBlock(range.start(), id, data);

            if (range.hasEnd()) {
                io.registerBlock(range.end() + 1, nullptr, nullptr);
            }
        }

        template<typename TBlockData, typename... Args>
            requires std::is_scalar_v<TBlockData> && std::constructible_from<TData, Args...>
        static void doRegister(lodestone::conversion::block::version::VersionedBlockIO &p,
                               const level::types::Range<TBlockData> &v,
                               const lodestone::common::registry::Identifier *id, Args &&... args) {
            const level::types::Range<PipelineScope> scoped{
                static_cast<PipelineScope>(v.start()),
                static_cast<PipelineScope>(v.end())
            };

            // p.registerTypeRule(
            //     pipeline::BlockPipelineRuleFactory::createDirectMappingRule<TData>(scoped, 0, id, std::forward<Args>(args)...)
            // );
            registerRange(p, scoped, id, new TData(std::forward<Args>(args)...));
        }

        template<typename... Args>
            requires (!std::is_scalar_v<PipelineScope>) && std::constructible_from<TData, Args...>
        static void doRegister(TPipeline &p, const level::types::Range<PipelineScope> &v,
                               const lodestone::common::registry::Identifier *id, Args &&... args) {
            // p.registerTypeRule(
            //     pipeline::BlockPipelineRuleFactory::createDirectMappingRule<TData>(v, 0, id, std::forward<Args>(args)...)
            // );
            registerRange(p, v, id, new TData(std::forward<Args>(args)...));
        }
    };

    template<typename TData, auto TStage, typename TPipeline>
        requires std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
    class BlockRuleRegistrar : public IBlockRuleRegistrar<TData, TStage, TPipeline> {
    public:
        static void doRegisterAll(TPipeline &pipeline) {
            static_assert("not implemented!!!!");
        }
    };
} // namespace lodestone::minecraft::common::registrar

#endif // LODESTONE_BLOCKRULEREGISTRAR_H
