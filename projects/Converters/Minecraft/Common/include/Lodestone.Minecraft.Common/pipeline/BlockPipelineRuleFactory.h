//
// Created by zach on 11/11/26.
//

#ifndef LODESTONE_PIPELINERULEFACTORY_H
#define LODESTONE_PIPELINERULEFACTORY_H

#include <concepts>
#include <format>
#include <memory>
#include <stdexcept>
#include <utility>

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>
#include <Lodestone.Conversion/pipeline/block/BlockConversionPipeline.h>

namespace lodestone::minecraft::common::pipeline {
    using namespace lodestone::conversion::pipeline;
    using namespace lodestone::conversion::pipeline::rules;

    class BlockPipelineRuleFactory {
    public:
        template <typename TVersions>
        requires std::three_way_comparable<std::remove_cvref_t<TVersions>>
        using ConversionRuleEntry = PipelineConversionRule<BlockConversionRule, TVersions>;

        template <typename TData, typename TScope, typename TToPredicate, typename TFromPredicate, typename TConvertTo, typename TConvertFrom>
        requires std::three_way_comparable<std::remove_cvref_t<TScope>> &&
                 std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
        static ConversionRuleEntry<TScope> createRule(
            const level::types::Range<TScope> versions,
            int priority,
            TToPredicate &&predicateTo,
            TFromPredicate &&predicateFrom,
            TConvertTo &&converterTo,
            TConvertFrom &&converterFrom
        ) {
            using AbstractBlockData = lodestone::conversion::block::data::AbstractBlockData;

            return ConversionRuleEntry<TScope>{
                BlockConversionRule::make(
                    priority,
                    std::pair{
                        [p = std::forward<TToPredicate>(predicateTo)](const AbstractBlockData *blk) -> bool {
                            if constexpr (std::same_as<TData, AbstractBlockData>) {
                                return p(blk);
                            } else {
                                const auto *t = blk->as<TData>();
                                return t && p(t);
                            }
                        },
                        std::forward<TFromPredicate>(predicateFrom)
                    },
                    std::pair{
                        [c = std::forward<TConvertTo>(converterTo)](const AbstractBlockData *blk) {
                            return c(static_cast<const TData *>(blk));
                        },

                        std::forward<TConvertFrom>(converterFrom)
                    }
                ),
                versions
            };
        }

        //TODO these are shitty
        template <typename TData, typename TScope, typename... Args>
        requires std::three_way_comparable<std::remove_cvref_t<TScope>> &&
                 std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData>
        static ConversionRuleEntry<TScope> createDirectMappingRule(
            level::types::Range<TScope> versions,
            int priority,
            const lodestone::common::registry::Identifier *id,
            Args &&...args
        ) {
            const level::block::Block *blk = level::block::BlockRegistry::getInstance().getBlock(id);

            if (!blk) {
#ifdef USE_FALLBACK_BLOCK
                blk = level::block::BlockRegistry::s_defaultBlock;
#else
                throw std::runtime_error(std::format("Block identifier '{}' not found in registry", *id));
#endif
            }

            auto tup = std::make_tuple(std::forward<Args>(args)...);
            auto blkId = std::get<0>(tup); // TODO this really shouldn't always assume block id is first arg

            return createRule<TData, TScope>(
                versions,
                priority,
                [blkId](const TData *d) { return d->getId() == blkId; },
                [blk](const level::block::Block *b) { return b == blk; },
                [blk](const TData *) { return blk; },
                [tup](const level::block::Block *) {
                    return std::apply([]<typename... T0>(T0 &&...a) {
                        return std::make_unique<TData>(std::forward<T0>(a)...);
                    }, tup);
                }
            );
        }

        template <typename TData, typename TScope, typename... Args>
requires std::three_way_comparable<std::remove_cvref_t<TScope>> &&
         std::derived_from<TData, lodestone::conversion::block::data::AbstractBlockData> && requires(TData d) { d.getData(); }
static ConversionRuleEntry<TScope> createDirectMappingRule(
    level::types::Range<TScope> versions,
    int priority,
    const lodestone::common::registry::Identifier *id,
    Args &&...args
) {
            const level::block::Block *blk = level::block::BlockRegistry::getInstance().getBlock(id);

            if (!blk) {
#ifdef USE_FALLBACK_BLOCK
                blk = level::block::BlockRegistry::s_defaultBlock;
#else
                throw std::runtime_error(std::format("Block identifier '{}' not found in registry", *id));
#endif
            }

            auto tup = std::make_tuple(std::forward<Args>(args)...);
            auto blkId = std::get<0>(tup); // TODO this really shouldn't always assume block id is first arg
            auto datId = std::get<1>(tup); // TODO this really shouldn't always assume data id is second arg

            return createRule<TData, TScope>(
                versions,
                priority,
                [blkId, datId](const TData *d) { return d->getId() == blkId && d->getData() == datId; },
                [blk](const level::block::Block *b) { return b == blk; },
                [blk](const TData *) { return blk; },
                [tup](const level::block::Block *) {
                    return std::apply([]<typename... T0>(T0 &&...a) {
                        return std::make_unique<TData>(std::forward<T0>(a)...);
                    }, tup);
                }
            );
        }
    };
}

#endif // LODESTONE_PIPELINERULEFACTORY_H