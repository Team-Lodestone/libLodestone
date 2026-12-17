//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_BLOCKRULEREGISTRAR_H
#define LODESTONE_BLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h"

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>
#include <Lodestone.Conversion/pipeline/block/BlockConversionPipeline.h>

#include <concepts>

#define LODESTONE_INSTANTIATE_BLOCKREGISTRAR(TData, TStage, TPipeline) \
    lodestone::minecraft::common::registrar::BlockRuleRegistrar<TData, TStage, TPipeline> : public IBlockRuleRegistrar<TData, TStage, TPipeline>

namespace lodestone::minecraft::common::registrar {
    template <typename TData, typename TStage, typename TPipeline>
    requires std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
    class IBlockRuleRegistrar {
    public:
        using PipelineScope = TPipeline::Scope;
        using Range = level::types::EnumRange<TStage>;

    protected:
        template <typename TBlockData, typename... Args>
        requires std::is_scalar_v<TBlockData> && std::constructible_from<TData, Args...>
        static void doRegister(TPipeline& p, const level::types::Range<TBlockData>& v, const lodestone::common::registry::Identifier* id, Args&&... args) {
            const level::types::Range<PipelineScope> scoped{
                static_cast<PipelineScope>(v.start()),
                static_cast<PipelineScope>(v.end())
            };

            p.registerTypeRule(
                pipeline::BlockPipelineRuleFactory::createDirectMappingRule<TData>(scoped, 0, id, std::forward<Args>(args)...)
            );
        }

        template <typename... Args>
        requires (!std::is_scalar_v<PipelineScope>) && std::constructible_from<TData, Args...>
        static void doRegister(TPipeline& p, const level::types::Range<PipelineScope>& v, const lodestone::common::registry::Identifier* id, Args&&... args) {
            p.registerTypeRule(
                pipeline::BlockPipelineRuleFactory::createDirectMappingRule<TData>(v, 0, id, std::forward<Args>(args)...)
            );
        }
    };

    template <typename TData, typename TStage, typename TPipeline>
        requires std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
    class BlockRuleRegistrar : public IBlockRuleRegistrar<TData, TStage, TPipeline> {
      public:
        static void doRegisterAll(TPipeline &pipeline) {
            static_assert("not implemented!!!!");
        }
    };
} // namespace lodestone::minecraft::common::registrar

#endif // LODESTONE_BLOCKRULEREGISTRAR_H
