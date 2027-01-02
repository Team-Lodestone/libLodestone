//
// Created by DexrnZacAttack on 2/15/26 using zPc-i2.
//
#ifndef LODESTONE_CONCEPTS_H
#define LODESTONE_CONCEPTS_H

#include <concepts>
#include <type_traits>
#include <utility>

namespace lodestone::common::util::concepts {
    template <typename Base, typename Type>
    concept void_or_derived_from_v = std::is_void_v<std::remove_cvref_t<Type>> || std::is_base_of_v<Base, std::remove_cvref_t<Type>>;

    template <typename T, typename... TArgs>
    concept brace_constructible = requires(TArgs &&...a) { T{std::forward<TArgs>(a)...}; };

    template <typename T, typename... TArgs> inline constexpr bool is_brace_constructible_v = brace_constructible<T, TArgs...>;

    /** Whether exactly one arg in Args is derived from T */
    template <typename T, typename... TArgs> inline constexpr bool has_unique_derivative_v = (std::derived_from<std::remove_cvref_t<TArgs>, T> + ... + 0) == 1;

    /** Whether T is derived from any of the given args */
    template <typename T, typename... TArgs>
    concept derived_from_any = (std::derived_from<std::remove_cvref_t<T>, std::remove_cvref_t<TArgs>> || ...);

    /** Whether T is derived from all of the given args */
    template <typename T, typename... TArgs>
    concept derived_from_all = (std::derived_from<std::remove_cvref_t<T>, std::remove_cvref_t<TArgs>> && ...);

    template <typename T>
    concept indexed = requires(T a, std::size_t idx) { a[idx]; };
} // namespace lodestone::common::util::concepts

#endif // LODESTONE_CONCEPTS_H