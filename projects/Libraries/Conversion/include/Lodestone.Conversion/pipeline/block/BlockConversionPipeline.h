//
// Created by zach on 11/11/26.
//

#ifndef LODESTONE_BLOCKCONVERSIONPIPELINE_H
#define LODESTONE_BLOCKCONVERSIONPIPELINE_H
#include <algorithm>
#include <cstdint>
#include <vector>

#include "Lodestone.Conversion/block/data/AbstractBlockData.h"
#include "Lodestone.Conversion/pipeline/ConversionPipeline.h"
#include "Lodestone.Conversion/pipeline/ConversionRule.Rules.h"
#include "Lodestone.Conversion/pipeline/ConversionRule.h"
#include <Lodestone.Level/block/instance/BlockInstance.h>
#include <Lodestone.Common/util/Logging.h>

namespace lodestone::conversion::pipeline::block {

    template <typename TScope>
    class ScopedBlockConversionPipeline : public ScopedConversionPipeline<conversion::block::data::AbstractBlockData, level::block::instance::BlockInstance, TScope> {
      public:
        ScopedBlockConversionPipeline(TScope scope, std::vector<std::shared_ptr<const rules::BlockConversionRule>> typeRules,
                                      std::vector<std::shared_ptr<const rules::BlockInstanceConversionRule>> instanceRules)
            : m_scope(std::move(scope)), m_typeRules(std::move(typeRules)), m_instanceRules(std::move(instanceRules)) {}

        [[nodiscard]] TScope getScope() const override { return m_scope; }

        /** Converts from a given AbstractBlockData to a BlockInstance */
        [[nodiscard]] level::block::instance::BlockInstance convertTo(const conversion::block::data::AbstractBlockData &from) const override {
            const level::block::Block *b = nullptr;

            for (const auto r : m_typeRules) {
                if (r->tryConvertTo(b, &from)) {
                    break;
                }
            }

            if (!b) {
#ifdef USE_FALLBACK_BLOCK
                b = level::block::BlockRegistry::s_defaultBlock;
#else
                throw std::runtime_error("Reached the end of the pipeline with no block set");
#endif
            }

            level::block::instance::BlockInstance inst(b);
            bool handled = false;
            for (const auto r : m_instanceRules) {
                if (r->tryConvertTo(handled, &from, inst) && handled) {
                    break;
                }
            }

            return inst;
        }

        /** Converts from a given BlockInstance to AbstractBlockData */
        [[nodiscard]] std::unique_ptr<conversion::block::data::AbstractBlockData> convertFrom(const level::block::instance::BlockInstance &internalData) const override {
            std::unique_ptr<conversion::block::data::AbstractBlockData> d = nullptr;
            for (const auto r : m_typeRules) {
                if (r->tryConvertFrom(d, internalData.getBlock()) && d) {
                    break;
                }
            }

            for (const auto r : m_instanceRules) {
                std::unique_ptr<conversion::block::data::AbstractBlockData> next = nullptr;
                if (r->tryConvertFrom(next, &internalData, d.get()) && next) {
                    d = std::move(next);
                }
            }
            return d;
        }

      private:
        TScope m_scope;
        std::vector<std::shared_ptr<const rules::BlockConversionRule>> m_typeRules;
        std::vector<std::shared_ptr<const rules::BlockInstanceConversionRule>> m_instanceRules;
    };

    template <typename TScope>
    class BlockConversionPipeline : public GenericConversionPipeline<conversion::block::data::AbstractBlockData, level::block::instance::BlockInstance, TScope> {
      public:
        /** Registers an instance rule */
        void registerTypeRule(PipelineConversionRule<rules::BlockConversionRule, TScope> rule) {
            if (!rule)
                return;

            LODESTONE_TRACE("Registered block type rule with scope '{}'", rule.scopes);
            this->lockedInvoke([&] {
                insertRuleSort(m_typeRules, std::move(rule));
            });
        }

        /** Registers an instance rule */
        void registerInstanceRule(PipelineConversionRule<rules::BlockInstanceConversionRule, TScope> rule) {
            if (!rule)
                return;

            LODESTONE_TRACE("Registered block instance rule with scope '{}'", rule.scopes);
            this->lockedInvoke([&] {
                insertRuleSort(m_instanceRules, std::move(rule));
            });
        }

      protected:
        /** Builds a scoped pipeline */
        [[nodiscard]] std::shared_ptr<ScopedConversionPipeline<conversion::block::data::AbstractBlockData, level::block::instance::BlockInstance, TScope>>
        buildScoped(TScope scope) const override {
            auto activeTypeRules = this->filterRules(m_typeRules, scope);
            auto activeInstanceRules = this->filterRules(m_instanceRules, scope);

            return std::make_shared<ScopedBlockConversionPipeline<TScope>>(
                std::move(scope),
                std::move(activeTypeRules),
                std::move(activeInstanceRules)
            );
        }

      private:
        /** Inserts a rule */
        template <conversion_rule TRule> static void insertRuleSort(std::vector<PipelineConversionRule<TRule, TScope>> &rules, PipelineConversionRule<TRule, TScope> rule) {
            auto pos = std::ranges::upper_bound(rules, rule.rule->priority, std::ranges::greater{}, [](const auto &r) { return r.rule->priority; });

            rules.insert(pos, std::move(rule));
        }

        /** Filters rules by whether they can be applied with the given scope */
        template <conversion_rule TRule>
        static std::vector<std::shared_ptr<const TRule>> filterRules(const std::vector<PipelineConversionRule<TRule, TScope>> &rules, const TScope &scope) {
            std::vector<std::shared_ptr<const TRule>> active;
            for (const auto &r : rules) {
                if (r.appliesTo(scope)) {
                    active.push_back(r.rule);
                }
            }

            active.shrink_to_fit();
            return active;
        }

      private:
        std::vector<PipelineConversionRule<rules::BlockConversionRule, TScope>> m_typeRules;
        std::vector<PipelineConversionRule<rules::BlockInstanceConversionRule, TScope>> m_instanceRules;
    };
} // namespace lodestone::conversion::pipeline::block

#endif // LODESTONE_BLOCKCONVERSIONPIPELINE_H