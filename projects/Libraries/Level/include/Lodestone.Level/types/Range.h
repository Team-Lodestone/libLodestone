//
// Created by zach on 11/11/26.
//

#ifndef LODESTONE_BOUNDED_H
#define LODESTONE_BOUNDED_H
#include <type_traits>

#include "Lodestone.Level/types/Vec2.h"

#include <fmt/format.h>
#include <generator>

namespace lodestone::level::types {
    template <typename T> struct RangeLimits {
        static constexpr T min() noexcept
            requires std::numeric_limits<T>::is_specialized
        {
            return std::numeric_limits<T>::lowest();
        }

        static constexpr T max() noexcept
            requires std::numeric_limits<T>::is_specialized
        {
            return std::numeric_limits<T>::max();
        }

        static constexpr T next(const T v)
            requires std::integral<T>
        {
            return static_cast<T>(v + 1);
        }

        static constexpr T prev(const T v)
            requires std::integral<T>
        {
            return static_cast<T>(v - 1);
        }
    };

    template <typename T>
    concept RangeBounded = requires {
        { RangeLimits<T>::min() } -> std::convertible_to<T>;
        { RangeLimits<T>::max() } -> std::convertible_to<T>;
    };

    template <typename T>
    concept RangeSteppable = requires(T v) { // I think this has right name meaning?
        { RangeLimits<T>::next(v) } -> std::convertible_to<T>;
        { RangeLimits<T>::prev(v) } -> std::convertible_to<T>;
    };

    enum class RangeInclusivity : uint8_t {
        Inclusive,      //[start, end] -> S <= x && x <= E
        Exclusive,      //(start, end) -> S <  x && x <  E
        StartExclusive, //(start, end] -> S <  x && x <= E
        EndExclusive    //[start, end) -> S <= x && x <  E
    };

    /**
     * A range of numbers
     * Can be open-ended.
     *
     * @tparam T Type being stored in the range
     */
    template <typename T = uint32_t>
        requires std::three_way_comparable<std::remove_cvref_t<T>>
    struct [[nodiscard]] Range {
      private:
        T m_start, m_end;

      public:
        /**
         * Constructs a Range with a start and an end
         * @param start The start value
         * @param end The end value
         *
         * @see Range::Range(T) for constructing with only a start value and open-ended end value
         * @see Range::Range() for constructing with the default start and end value for T
         * @see Range::Range(T, T, RangeInclusivity) for constructing with specified inclusivity
         * @see Range::Range(const Vec2<TT> &) for constructing from a Vec2
         */
        constexpr Range(T start, T end) : m_start(start), m_end(end) {
            if (!(start <= end)) {
                throw std::invalid_argument("start must be less than or equal to end");
            }
        }

        constexpr Range(T start, T end, const RangeInclusivity inclusivity)
            requires RangeSteppable<T>
            : Range(applyStartInclusivity(start, inclusivity), applyEndInclusivity(end, inclusivity)) {}

        explicit constexpr Range(T start)
            requires RangeBounded<T>
            : Range(start, RangeLimits<T>::max()) {}

        constexpr Range()
            requires RangeBounded<T>
            : Range(RangeLimits<T>::min(), RangeLimits<T>::max()) {}

        template <typename TT>
            requires std::same_as<TT, T>
        explicit constexpr Range(const Vec2<TT> &vec) : Range(vec.x, vec.y) {}

        constexpr ~Range() = default;

        [[nodiscard]] constexpr bool operator==(const Range &rhs) const = default; // allegedly compiler generates it for you in cpp23???

        constexpr Range operator+(const T v) const { return {m_start + v, m_end + v}; }

        constexpr Range operator-(const T v) const { return {m_start - v, m_end - v}; }

        constexpr Range operator*(const T v) const { return {m_start * v, m_end * v}; }

        constexpr Range operator/(const T v) const { return {m_start / v, m_end / v}; }

        constexpr Range operator+(const Range &rhs) const { return {m_start + rhs.m_start, m_end + rhs.m_end}; }

        constexpr Range operator-(const Range &rhs) const { return {m_start - rhs.m_start, m_end - rhs.m_end}; }

        constexpr Range operator*(const Range &rhs) const { return {m_start * rhs.m_start, m_end * rhs.m_end}; }

        constexpr Range operator/(const Range &rhs) const { return {m_start / rhs.m_start, m_end / rhs.m_end}; }

        [[nodiscard]] constexpr T start() const { return m_start; }

        [[nodiscard]] constexpr T end() const { return m_end; }

        [[nodiscard]] constexpr bool hasEnd() const { return m_end != RangeLimits<T>::max(); }

        [[nodiscard]] constexpr bool contains(T value) const {
            [[assume(m_start <= m_end)]];
            return m_start <= value && value <= m_end;
        }

        [[nodiscard]] constexpr bool contains(const Range &other) const {
            [[assume(m_start <= m_end)]];
            return m_start <= other.m_start && other.m_end <= m_end;
        }

        constexpr Range withStart(const T s) const { return Range{s, this->m_end}; }

        constexpr Range withEnd(const T e) const { return Range{this->m_start, e}; }

        static constexpr Range from(const T start)
            requires RangeBounded<T>
        {
            return Range{start};
        }

        static constexpr Range to(const T end)
            requires RangeBounded<T>
        {
            return Range{RangeLimits<T>::min(), end};
        }

        static constexpr Range only(const T value) { return Range{value, value}; }

        /* end exclusive */
        static constexpr Range until(const T start, const T end)
            requires RangeSteppable<T>
        {
            return Range{start, applyEndInclusivity(end, RangeInclusivity::EndExclusive)};
        }

        [[nodiscard]] std::generator<T> allInRange() const {
            for (T i = m_start;; ++i) {
                co_yield i;
                if (i == m_end)
                    break;
            }
        }

        [[nodiscard]] std::generator<T> allInRangeReverse() const {
            for (T i = m_end;; --i) {
                co_yield i;
                if (i == m_start)
                    break;
            }
        }

        [[nodiscard]] std::string toString() const { return std::format("Range[{}...{}]", m_start, m_end); };

      private:
        [[nodiscard]] static constexpr T applyStartInclusivity(T start, const RangeInclusivity inclusivity)
            requires RangeSteppable<T>
        {
            switch (inclusivity) {
            case RangeInclusivity::StartExclusive:
            case RangeInclusivity::Exclusive:
                if (start == RangeLimits<T>::max())
                    throw std::invalid_argument("Exclusive start can't be max()");

                return RangeLimits<T>::next(start);
            default:
                return start;
            }
        }

        [[nodiscard]] static constexpr T applyEndInclusivity(T end, const RangeInclusivity inclusivity)
            requires RangeSteppable<T>
        {
            switch (inclusivity) {
            case RangeInclusivity::EndExclusive:
            case RangeInclusivity::Exclusive:
                if (end == RangeLimits<T>::min())
                    throw std::invalid_argument("Exclusive end can't be min()");

                return RangeLimits<T>::prev(end);
            default:
                return end;
            }
        }
    };

    template <typename TUnderlying>
        requires std::is_scalar_v<TUnderlying>
    struct [[nodiscard]] EnumRangeOfUnderlying : Range<TUnderlying> {
        using Base = Range<TUnderlying>;

        using Base::Base;
        using Base::from;
        using Base::only;
        using Base::to;

        template <typename E1, typename E2>
            requires((std::is_enum_v<E1> && std::is_scalar_v<std::underlying_type_t<E1>>) && (std::is_enum_v<E2> && std::is_scalar_v<std::underlying_type_t<E2>>))
        constexpr EnumRangeOfUnderlying(E1 start, E2 end) : Base(static_cast<std::underlying_type_t<E1>>(start), static_cast<std::underlying_type_t<E2>>(end)) {}

        template <typename E1, typename E2>
            requires std::is_enum_v<E1> && std::is_enum_v<E2> && std::integral<TUnderlying>
        constexpr EnumRangeOfUnderlying(E1 start, E2 end, const RangeInclusivity inclusivity) : Base(static_cast<TUnderlying>(start), static_cast<TUnderlying>(end), inclusivity) {}

        template <typename E>
            requires std::is_enum_v<E> && std::is_scalar_v<std::underlying_type_t<E>>
        static constexpr Base only(E value) {
            return Base::only(static_cast<std::underlying_type_t<E>>(value));
        }

        template <typename E>
            requires std::is_enum_v<E> && std::is_scalar_v<std::underlying_type_t<E>>
        static constexpr Base from(E start) {
            return Base::from(static_cast<std::underlying_type_t<E>>(start));
        }

        template <typename E>
            requires std::is_enum_v<E> && std::is_scalar_v<std::underlying_type_t<E>>
        static constexpr Base to(E end) {
            return Base::to(static_cast<std::underlying_type_t<E>>(end));
        }

        template <typename E1, typename E2>
            requires std::is_enum_v<E1> && std::is_enum_v<E2>
        static constexpr Base until(E1 start, E2 endExclusive) {
            return Base::until(static_cast<TUnderlying>(start), static_cast<TUnderlying>(endExclusive));
        }
    };

    template <typename TEnum>
        requires std::is_enum_v<TEnum> && std::is_scalar_v<std::underlying_type_t<TEnum>>
    using EnumRange = EnumRangeOfUnderlying<std::underlying_type_t<TEnum>>;
} // namespace lodestone::level::types

template <typename T> struct std::formatter<lodestone::level::types::Range<T>, char> : std::formatter<std::string_view> {
    template <typename FormatContext> auto format(const lodestone::level::types::Range<T> &r, FormatContext &ctx) const {
        if (!r.hasEnd()) {
            return std::formatter<std::string_view>::format(std::format("[{}...]", r.start), ctx);
        }

        return std::formatter<std::string_view>::format(std::format("[{}...{}]", r.start, r.end), ctx);
    }
};

template <typename T> struct fmt::formatter<lodestone::level::types::Range<T>, char> : formatter<std::string_view> {
    template <typename FormatContext> auto format(const lodestone::level::types::Range<T> &r, FormatContext &ctx) const {
        if (!r.hasEnd()) {
            return formatter<std::string_view>::format(fmt::format("[{}...]", r.start()), ctx);
        }

        return formatter<std::string_view>::format(fmt::format("[{}...{}]", r.start(), r.end()), ctx);
    }
};

#endif // LODESTONE_BOUNDED_H
