#ifndef LODESTONE_CONVERSIONRULE_H
#define LODESTONE_CONVERSIONRULE_H

#include <memory>
#include <type_traits>
#include <utility>

#include "Lodestone.Conversion/block/data/AbstractBlockData.h"
#include <Lodestone.Level/item/ItemInstance.h>

#include <Lodestone.Level/block/Block.h>
#include <Lodestone.Level/block/instance/BlockInstance.h>

namespace lodestone::conversion::pipeline {
    //TODO we should come up with standard naming for concepts
    template <typename TFunction, typename... TArgs>
    concept RulePredicate = std::predicate<const std::decay_t<TFunction> &, TArgs &...>;

    template <typename TFunction, typename TRet, typename... TArgs>
    concept RuleConverter = std::invocable<const std::decay_t<TFunction> &, TArgs...>
                         && std::is_assignable_v<TRet &, std::invoke_result_t<const std::decay_t<TFunction> &, TArgs...>>;

    template <typename TToSignature, typename TFromSignature> class ConversionRule;

    namespace detail {
        template <typename T>
        inline constexpr bool is_conversion_rule_v = false;

        template <typename TToSignature, typename TFromSignature>
        inline constexpr bool is_conversion_rule_v<ConversionRule<TToSignature, TFromSignature>> = true;
    } // namespace detail

    template <typename T>
    concept conversion_rule = detail::is_conversion_rule_v<T>;

    // clang-format off
    template <
        typename TToSignature, typename TFromSignature,
        typename TToPredicate, typename TFromPredicate,
        typename TConvertTo,   typename TConvertFrom
    >
    // clang-format on
    class TypedConversionRule;

    // clang-format off
    template <
        typename TToRet, typename... TToArgs,
        typename TFromRet, typename... TFromArgs
    >
    // clang-format on
    class ConversionRule<TToRet(TToArgs...), TFromRet(TFromArgs...)> {
      private:
        static constexpr auto ALWAYS_TRUE_PREDICATE = [](auto &&...) { return true; };
        static constexpr std::pair<decltype(ALWAYS_TRUE_PREDICATE), decltype(ALWAYS_TRUE_PREDICATE)> ALWAYS_TRUE_PREDICATE_PAIR{ALWAYS_TRUE_PREDICATE, ALWAYS_TRUE_PREDICATE};

      public:
        const int priority;

        explicit ConversionRule(const int priority) : priority(priority) {}
        virtual ~ConversionRule() = default;

        [[nodiscard]] virtual bool tryConvertTo(TToRet &out, TToArgs... args) const = 0;
        [[nodiscard]] virtual bool tryConvertFrom(TFromRet &out, TFromArgs... args) const = 0;

        template <typename TToPredicate, typename TFromPredicate, typename TConvertTo, typename TConvertFrom>
        requires RulePredicate<TToPredicate, TToArgs...> &&
             RulePredicate<TFromPredicate, TFromArgs...> &&
             RuleConverter<TConvertTo, TToRet, TToArgs...> &&
             RuleConverter<TConvertFrom, TFromRet, TFromArgs...>
        [[nodiscard]] static std::unique_ptr<const ConversionRule> make(int priority, std::pair<TToPredicate, TFromPredicate> predicates,
                                                                        std::pair<TConvertTo, TConvertFrom> converters) {
            using TRule = TypedConversionRule<
                    TToRet(TToArgs...), TFromRet(TFromArgs...),
                    std::decay_t<TToPredicate>, std::decay_t<TFromPredicate>,
                    std::decay_t<TConvertTo>, std::decay_t<TConvertFrom>>;

            return std::make_unique<const TRule>(priority, std::move(predicates), std::move(converters));
        }

        template <typename TConvertTo, typename TConvertFrom>
        requires RuleConverter<TConvertTo, TToRet, TToArgs...> &&
             RuleConverter<TConvertFrom, TFromRet, TFromArgs...>
        [[nodiscard]] static std::unique_ptr<const ConversionRule> make(int priority, std::pair<TConvertTo, TConvertFrom> converters) {
            return ConversionRule::make(priority, ALWAYS_TRUE_PREDICATE_PAIR, std::move(converters));
        }
    };

    // clang-format off
    template <
        typename TToRet,       typename... TToArgs,
        typename TFromRet,     typename... TFromArgs,
        typename TToPredicate, typename TFromPredicate,
        typename TConvertTo,   typename TConvertFrom
    >
    class TypedConversionRule<
        TToRet(TToArgs...), TFromRet(TFromArgs...),
        TToPredicate,       TFromPredicate,
        TConvertTo,         TConvertFrom
    > final : public ConversionRule<TToRet(TToArgs...), TFromRet(TFromArgs...)> {
        // clang-format on
      public:
        TypedConversionRule(int priority, std::pair<TToPredicate, TFromPredicate> predicates, std::pair<TConvertTo, TConvertFrom> converters)
            : ConversionRule<TToRet(TToArgs...), TFromRet(TFromArgs...)>(priority), m_predicates(std::move(predicates)), m_converters(std::move(converters)) {}

        [[nodiscard]] bool tryConvertTo(TToRet &out, TToArgs... args) const override {
            if (!m_predicates.first(args...))
                return false;

            out = m_converters.first(std::forward<TToArgs>(args)...);
            return true;
        }

        [[nodiscard]] bool tryConvertFrom(TFromRet &out, TFromArgs... args) const override {
            if (!m_predicates.second(args...))
                return false;

            out = m_converters.second(std::forward<TFromArgs>(args)...);
            return true;
        }

      private:
        std::pair<TToPredicate, TFromPredicate> m_predicates;
        std::pair<TConvertTo, TConvertFrom> m_converters;
    };
} // namespace lodestone::conversion::pipeline

#endif // LODESTONE_CONVERSIONRULE_H