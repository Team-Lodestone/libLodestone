//
// Created by DexrnZacAttack on 10/25/25 using zPc-i2.
//
#ifndef LODESTONE_JAVA_VERSION_H
#define LODESTONE_JAVA_VERSION_H

#include <compare>
#include <cstdint>
#include <initializer_list>
#include <string_view>

namespace lodestone::minecraft::java {
    struct Stage;

    struct Version {
        uint32_t ordinal;
        const Stage* stage;
        std::string_view name;
        /** -1 for versions that dont have it */
        int32_t dataVersion = -1;
        /** -1 for versions that dont have it */
        int32_t saveFormatVersion = -1;

        std::initializer_list<const std::string_view> aliases = {};//TODO does this actually work though?

        //due to include order we actually implement this in History.h
        //sorry
        constexpr bool isIn(const Stage& s) const noexcept;

        template <const Stage& S>
        constexpr bool isIn() const noexcept;

        constexpr std::strong_ordering operator<=>(const Version& o) const noexcept;
        constexpr bool operator==(const Version& o) const noexcept;

        std::string toString() const {
            return std::string(name);
        }
    };
} // namespace lodestone::minecraft::java

#endif // LODESTONE_VERSION_H
