//
// Created by zach on 11/11/26.
//

#ifndef LODESTONE_CONVERSIONPIPELINE_H
#define LODESTONE_CONVERSIONPIPELINE_H
#include "Lodestone.Conversion/pipeline/ConversionRule.h"

#include <memory>

#include <Lodestone.Common/Defines.h>
#include <Lodestone.Level/types/Range.h>

namespace lodestone::conversion::pipeline {
    /** Pipeline conversion rule, containing the ConversionRule and a scope */
    template <conversion_rule TRule, typename TScope>
        requires std::three_way_comparable<std::remove_cvref_t<TScope>>
    struct PipelineConversionRule {
        std::shared_ptr<const TRule> rule;
        level::types::Range<TScope> scope;

        /** @returns <c>true</c> - If the scope is contained within the rule's scope range */
        [[nodiscard]] constexpr bool appliesTo(const TScope version) const { return scope.contains(version); }

        /** @returns <c>true</c> - If the rule is not nullptr */
        explicit constexpr operator bool() const noexcept { return rule != nullptr; }
    };

    class IScopedConversionPipeline {
      public:
        virtual ~IScopedConversionPipeline() = default;
    };

    template <typename TFrom, typename TTo> class IConverter {
      public:
        virtual ~IConverter() = default;

        /** Performs a conversion to TFrom to TTo */
        [[nodiscard]] virtual std::unique_ptr<TFrom> convertFrom(const TTo &to) const = 0;
        /** Performs a conversion from TFrom to TTo */
        [[nodiscard]] virtual TTo convertTo(const TFrom &from) const = 0;
    };

    template <typename TFrom, typename TTo, typename TScope> class ScopedConversionPipeline : public IScopedConversionPipeline, public IConverter<TFrom, TTo> {
      public:
        /** @returns The scope */
        [[nodiscard]] virtual TScope getScope() const = 0;
    };

    class IConversionPipeline {
      public:
        virtual ~IConversionPipeline() = default;
    };

    template <typename TFrom, typename TTo, typename TScope> class ConversionPipeline : public IConversionPipeline {
      public:
        using Scope = TScope;

        /** Performs a conversion to TFrom from TTo via the given scope */
        [[nodiscard]] virtual std::unique_ptr<TFrom> convertFrom(const TTo &to, TScope scope) const = 0;
        /** Performs a conversion to TTo from TFrom via the given scope */
        [[nodiscard]] virtual TTo convertTo(const TFrom &from, TScope scope) const = 0;

        /** Creates a ScopedConversionPipeline with the given scope */
        [[nodiscard]] virtual std::shared_ptr<ScopedConversionPipeline<TFrom, TTo, TScope>> createScoped(TScope scope) const = 0;
    };

    template <typename TFrom, typename TTo, typename TScope> class GenericConversionPipeline : public ConversionPipeline<TFrom, TTo, TScope> {
      public:
        /** Performs a conversion to TFrom from TTo via the given scope */
        [[nodiscard]] std::unique_ptr<TFrom> convertFrom(const TTo &to, TScope scope) const override { return createScoped(scope)->convertFrom(to); }

        /** Performs a conversion to TTo from TFrom via the given scope */
        [[nodiscard]] TTo convertTo(const TFrom &from, TScope scope) const override { return createScoped(scope)->convertTo(from); }

        /** Creates a ScopedConversionPipeline with the given scope */
        [[nodiscard]] std::shared_ptr<ScopedConversionPipeline<TFrom, TTo, TScope>> createScoped(TScope scope) const override {
            {
                std::shared_lock rlock(m_mutex); // find
                if (auto it = m_cache.find(scope); it != m_cache.end()) {
                    return it->second; // found
                }
            }

            std::unique_lock wlock(m_mutex);                          // create write lock
            if (auto it = m_cache.find(scope); it != m_cache.end()) { // find again
                return it->second;                                    // found
            }

            // build
            std::shared_ptr<ScopedConversionPipeline<TFrom, TTo, TScope>> s = buildScoped(scope);

            m_cache.try_emplace(scope, s);
            return s;
        }

      protected:
        /** Builds the ScopedConversionPipeline with the given scope */
        virtual std::shared_ptr<ScopedConversionPipeline<TFrom, TTo, TScope>> buildScoped(TScope scope) const = 0;

        /** used to lock mutex when mutating the pipeline */
        template <typename TFunction> void lockedInvoke(TFunction &&fn) {
            std::unique_lock lock(m_mutex);
            std::invoke(std::forward<TFunction>(fn));
            m_cache.clear();
        }

      private:
        mutable std::shared_mutex m_mutex;
        mutable map_t<TScope, std::shared_ptr<ScopedConversionPipeline<TFrom, TTo, TScope>>> m_cache;
    };
} // namespace lodestone::conversion::pipeline

#endif // LODESTONE_CONVERSIONPIPELINE_H
