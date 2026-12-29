//
// Created by zach on 11/12/26.
//

#ifndef LODESTONE_BLOCKRULEREGISTRAR_H
#define LODESTONE_BLOCKRULEREGISTRAR_H
#include "Lodestone.Minecraft.Common/pipeline/BlockPipelineRuleFactory.h"

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>

#include <concepts>

namespace lodestone::minecraft::common::registrar {
    template <typename TData, typename TPipeline>
    requires std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
    class IBlockRuleRegistrar {
    public:
        using PipelineScope = TPipeline::Scope;
        using Range = level::types::Range<PipelineScope>;

    protected:
        template <typename... Args>
        requires std::constructible_from<TData, Args...>
        static void doRegister(
            TPipeline& p,
            const Range& v,
            const lodestone::common::registry::Identifier* id,
            Args&&... args
        ) {
#ifndef NDEBUG
            if (!v.hasEnd())
                LOG_WARNING("Block with ID '" << id->toString() << "' starting in version '" << v.start().toString() << "' was registered with an open end." << "\nThis will allow this block rule to run in future versions (new.range >= range) that may not expect it.");
#endif

            p.registerTypeRule(
                pipeline::BlockPipelineRuleFactory::createDirectMappingRule<TData>(
                    v, 0, id, std::forward<Args>(args)...
                )
            );
        }
    };
}

#endif // LODESTONE_BLOCKRULEREGISTRAR_H
