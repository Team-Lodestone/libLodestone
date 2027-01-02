//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_OPTIONS_H
#define LODESTONE_OPTIONS_H

#include <Lodestone.Common/util/Concepts.h>

#include <concepts>
#include <functional>
#include <type_traits>
#include <utility>

namespace lodestone::conversion::io::options {
    struct IOptions {};

    struct EmptyOptions : IOptions {};

    template <typename T>
    concept Option = std::is_base_of_v<IOptions, std::remove_cvref_t<T>>;

    template <Option... TOptions> struct OptionsBuilder;

    namespace detail {
        template <typename T> inline constexpr bool is_options_builder_v = false;

        template <Option... TOptions> inline constexpr bool is_options_builder_v<OptionsBuilder<TOptions...>> = true;

        template <typename...> struct HasOptions {};
    } // namespace detail

    template <typename T, typename... TOthers>
    concept OptionPart = Option<T> && !std::is_final_v<std::remove_cvref_t<T>> && common::util::concepts::brace_constructible<std::remove_cvref_t<T>, T &&> &&
                         common::util::concepts::derived_from_any<T, TOthers...>;

    template <Option... TOptions> struct OptionsBuilder : std::conditional_t<sizeof...(TOptions) == 0, IOptions, detail::HasOptions<TOptions...>>, TOptions... {
        OptionsBuilder() = default;

        /** Constructs an OptionsBuilder with the given options (one arg per opt, in order) */
        template <typename... TArgs>
            requires(sizeof...(TArgs) == sizeof...(TOptions)) && (sizeof...(TArgs) > 0) &&
                    (!(sizeof...(TOptions) == 1 && (detail::is_options_builder_v<std::remove_cvref_t<TArgs>> && ...))) &&
                    (common::util::concepts::brace_constructible<TOptions, TArgs &&> && ...)
        explicit OptionsBuilder(TArgs &&...args) : TOptions{std::forward<TArgs>(args)}... {}

        /** OptionsBuilder move constructor */
        template <Option... TOtherOptions>
            requires common::util::concepts::derived_from_all<OptionsBuilder<TOtherOptions...>, TOptions...> // require all of same options in builder we're moving into
        explicit(false) OptionsBuilder(OptionsBuilder<TOtherOptions...> &&other) : TOptions(std::move(other.template get<TOptions>()))... {}

        /** OptionsBuilder copy constructor */
        template <Option... TOtherOptions>
            requires common::util::concepts::derived_from_all<OptionsBuilder<TOtherOptions...>, TOptions...> // require all of same options in builder we're copying into
        explicit(false) OptionsBuilder(const OptionsBuilder<TOtherOptions...> &other) : TOptions(other.template get<TOptions>())... {}

        /** Allows for constructing with option parts
         *
         * NOTE: Creates a new builder (to satisfy all options) and then moves into another new builder (with correct option ordering)
         */
        template <typename... TArgs>
            requires(sizeof...(TArgs) >= 2 && sizeof...(TArgs) < sizeof...(TOptions)) && (OptionPart<TArgs, TOptions...> && ...) &&
                    (common::util::concepts::has_unique_derivative_v<TOptions, TArgs...> && ...) && (std::move_constructible<TOptions> && ...)
        explicit OptionsBuilder(TArgs &&...args) : OptionsBuilder(OptionsBuilder<std::remove_cvref_t<TArgs>...>(std::forward<TArgs>(args)...)) {}

        /** Gets an option by type */
        template <Option T>
            requires std::derived_from<OptionsBuilder, T>
        const T &get() const {
            return static_cast<const T &>(*this);
        }

        /** Gets an option by type */
        template <Option T>
            requires std::derived_from<OptionsBuilder, T>
        T &get() {
            return static_cast<T &>(*this);
        }

        /** Gets an option by type OR a provided default value if missing */
        template <Option T> T getOr(T def = T{}) const {
            if constexpr (std::derived_from<OptionsBuilder, T>) {
                return this->get<T>();
            } else {
                return def;
            }
        }

        /** Converts the OptionsBuilder into type T */
        template <typename T> T extract() const { return T(*this); }

        /** @returns <c>true</c> - if the current options builder has the option of the given type */
        template <Option T> static constexpr bool contains() { return std::derived_from<OptionsBuilder, T>; }

        /** @returns A new builder with the given options added */
        template <Option... TAddedOptions> auto with(TAddedOptions &&...opts) const {
            return OptionsBuilder<TOptions..., std::remove_cvref_t<TAddedOptions>...>(this->get<TOptions>()..., std::forward<TAddedOptions>(opts)...);
        }

        /** @returns A new builder with the given options added, or the same builder if the option already exists */
        template <Option TAddedOptions> auto withIfNotPresent(TAddedOptions &&opt) const {
            if constexpr (contains<std::remove_cvref_t<TAddedOptions>>()) {
                return *this;
            } else {
                return this->with(std::forward<TAddedOptions>(opt));
            }
        }

        /** @returns A new builder with the given options added, or the same builder if the option already exists */
        template <Option TFirst, Option... TRest>
            requires(sizeof...(TRest) > 0)
        auto withIfNotPresent(TFirst &&first, TRest &&...rest) const {
            return this->withIfNotPresent(std::forward<TFirst>(first)).withIfNotPresent(std::forward<TRest>(rest)...);
        }

        /** Performs the given action on option of type T */
        template <Option T, std::invocable<T &> TAction>
            requires std::derived_from<OptionsBuilder, T>
        OptionsBuilder &transform(TAction &&action) {
            std::invoke(std::forward<TAction>(action), this->get<T>());
            return *this;
        }
    };

    /** Used for chaining builders */
    template <Option... TLeftOptions, Option... TRightOptions> auto operator|(const OptionsBuilder<TLeftOptions...> &lhs, const OptionsBuilder<TRightOptions...> &rhs) {
        return lhs.with(rhs.template get<TRightOptions>()...);
    }

    template <Option... TOptions> OptionsBuilder(TOptions &&...) -> OptionsBuilder<std::remove_cvref_t<TOptions>...>;
} // namespace lodestone::conversion::io::options

#endif // LODESTONE_OPTIONS_H