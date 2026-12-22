//
// Created by zach on 11/11/26.
//

#ifndef LODESTONE_BOUNDED_H
#define LODESTONE_BOUNDED_H
#include <type_traits>

#include "Lodestone.Level/types/Vec2.h"

namespace lodestone::level::types {
    template <typename T = uint32_t>
    requires std::three_way_comparable<std::remove_cvref_t<T>>
    struct Range {
    private:
        static constexpr T openEnd() {
            if constexpr (std::is_enum_v<T>) {
                return static_cast<T>(std::numeric_limits<std::underlying_type_t<T>>::max());
            } else {
                return std::numeric_limits<T>::max();
            }
        }

        T m_start = 0, m_end = openEnd();
    public:

        constexpr Range(T start, T end) : m_start(start), m_end(end) {
            // static_assert(start > end, "start must be larger or equal to end");

            if (!(start <= end)) {
                throw std::invalid_argument("start must be larger or equal to end");
            }
        }

        explicit constexpr Range(T start)
            : Range(start, std::numeric_limits<T>::max()) {}

        constexpr Range()
            : Range(T{0}, std::numeric_limits<T>::max()) {}

        explicit constexpr Range(const Vec2<T>& vec)
            : Range(vec.x, vec.y) {}

        constexpr ~Range() = default;

        constexpr bool operator==(const Range &rhs) const {
            return m_start == rhs.m_start && m_end == rhs.m_end;
        }

        constexpr Range operator+(const T v) const { return {m_start + v, m_end + v}; }

        constexpr Range operator-(const T v) const { return {m_start - v, m_end - v}; }

        constexpr Range operator*(const T v) const { return {m_start * v, m_end * v}; }

        constexpr Range operator/(const T v) const { return {m_start / v, m_end / v}; }

        constexpr Range operator+(const Range &rhs) const {
            return {m_start + rhs.m_start, m_end + rhs.m_end};
        }

        constexpr Range operator-(const Range &rhs) const {
            return {m_start - rhs.m_start, m_end - rhs.m_end};
        }

        constexpr Range operator*(const Range &rhs) const {
            return {m_start * rhs.m_start, m_end * rhs.m_end};
        }

        constexpr Range operator/(const Range &rhs) const {
            return {m_start / rhs.m_start, m_end / rhs.m_end};
        }

        T start() const {
            return m_start;
        }

        T end() const {
            return m_end;
        }

        constexpr bool hasEnd() const {
            return m_end != openEnd();
        }

        constexpr bool contains(T value) const {
            [[assume(m_start <= m_end)]];
            return m_start <= value && value <= m_end;
        }

        constexpr bool contains(const Range& other) const {
            [[assume(m_start <= m_end)]];
            return m_start <= other.m_start && other.m_end <= m_end;
        }

        constexpr Range withStart(const T s) {
            return Range{s, this->m_end};
        }

        constexpr Range withEnd(const T e) {
            return Range{this->m_start, this->m_end};
        }

        static constexpr Range from(const T start) {
            return Range{start};
        }

        static constexpr Range to(const T end) {
            return Range{0, end};
        }

        static constexpr Range only(const T value) {
            return Range{value, value};
        }

        std::string toString() const {
            return std::format("Range[{}...{}]", m_start, m_end);
        };
    };


    template <typename TUnderlying>
    requires std::is_scalar_v<TUnderlying>
    struct EnumRangeOfUnderlying : Range<TUnderlying> {
        using Base = Range<TUnderlying>;

        using Base::Base;
        using Base::only;
        using Base::from;
        using Base::to;

        template <typename E1, typename E2>
        requires ((std::is_enum_v<E1> && std::is_scalar_v<std::underlying_type_t<E1>>) || (std::is_enum_v<E2> && std::is_scalar_v<std::underlying_type_t<E2>>))
        constexpr EnumRangeOfUnderlying(E1 start, E2 end)
            : Base(static_cast<std::underlying_type_t<E1>>(start), static_cast<std::underlying_type_t<E2>>(end)) {}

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
    };

    template <typename TEnum>
    requires std::is_enum_v<TEnum> && std::is_scalar_v<std::underlying_type_t<TEnum>>
    using EnumRange = EnumRangeOfUnderlying<std::underlying_type_t<TEnum>>;
}

#endif //LODESTONE_BOUNDED_H
