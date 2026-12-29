//
// Created by DexrnZacAttack on 2/15/26 using zPc-i2.
//
#ifndef LODESTONE_UTIL_H
#define LODESTONE_UTIL_H

#include <cstddef>

namespace lodestone::common::util {

#define SWITCH_STRING(s) switch (lodestone::common::util::math::fnv1a64(s))

    constexpr bool strcmpConstexpr(const char *lhs, const char *rhs) {
        while (*lhs || *rhs) {
            if (*lhs++ != *rhs++)
                return false;
        }

        return true;
    }

    constexpr size_t strlenConstexpr(const char *s) {
        size_t l = 0;
        while (*s++) {
            ++l;
        }

        return l;
    }

    template <std::size_t Len>
    consteval size_t strlenCompileTime(const char (&)[Len]) { return Len - 1; }

    unsigned long long getCurrentTimeMillis();
} // namespace lodestone::common::util

#endif // LODESTONE_UTIL_H