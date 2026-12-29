/** @file History.h
*
 * @author DexrnZacAttack
 * @date 12/24/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_HISTORY_H
#define LODESTONE_HISTORY_H

#include <Lodestone.Level/types/Range.h>
#include "Lodestone.Minecraft.Java/versioning/Stage.Implementations.inl"
#include "Lodestone.Minecraft.Java/versioning/Stage.h"
#include "Lodestone.Minecraft.Java/versioning/Version.h"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>

//version impl has to go here because it requires Stage to be well defined
namespace lodestone::minecraft::java {
    constexpr bool Version::isIn(const Stage& s) const noexcept {
        return stage != nullptr && *stage == s;
    }

    template <const Stage& S>
    constexpr bool Version::isIn() const noexcept {
        return isIn(S);
    }

    constexpr std::strong_ordering Version::operator<=>(const Version& o) const noexcept {
        if (const auto c = stage->ordinal <=> o.stage->ordinal; c != 0) return c;
        return ordinal <=> o.ordinal;
    }

    constexpr bool Version::operator==(const Version& o) const noexcept {
        return stage->ordinal == o.stage->ordinal && ordinal == o.ordinal;
    }
} // namespace lodestone::minecraft::java


template <>
    struct lodestone::level::types::RangeLimits<lodestone::minecraft::java::Version> {
    static_assert(
        [] {
            for (const lodestone::minecraft::java::Stage* s : lodestone::minecraft::java::stages::all) {
                if (!s->versions.empty()) return true;
            }
            return false;
        }(),
        "stages::all must contain at least one stage containing a version"
    );

    static constexpr lodestone::minecraft::java::Version min() noexcept {
        for (const lodestone::minecraft::java::Stage* s : lodestone::minecraft::java::stages::all) {
            if (!s->versions.empty()) {
                return s->versions.front();
            }
        }

        std::unreachable();
    }

    static constexpr lodestone::minecraft::java::Version max() noexcept {
        for (std::size_t i = lodestone::minecraft::java::stages::all.size(); i-- > 0;) {
            if (const auto &versions = minecraft::java::stages::all[i]->versions; !versions.empty()) {
                return versions.back();
            }
        }

        std::unreachable();
    }

    static constexpr lodestone::minecraft::java::Version next(const lodestone::minecraft::java::Version &v) {
        const auto &stages = lodestone::minecraft::java::stages::all;
        for (std::size_t is = 0; is < stages.size(); ++is) {
            const auto *s = stages[is];
            if (s->ordinal != v.stage->ordinal) continue;

            for (std::size_t iv = 0; iv < s->versions.size(); ++iv) {
                if (s->versions[iv].ordinal != v.ordinal) continue;
                if (iv + 1 < s->versions.size()) return s->versions[iv + 1];

                for (std::size_t in = is + 1; in < stages.size(); ++in) {
                    if (const auto &next = stages[in]->versions; !next.empty()) {
                        return next.front();
                    }
                }

                throw std::out_of_range("No version is present after max()");
            }

            throw std::invalid_argument("Ordinal not present in the given version's parent stage");
        }

        throw std::invalid_argument("Stage not found");
    }

    static constexpr lodestone::minecraft::java::Version prev(const lodestone::minecraft::java::Version &v) {
        const auto &stages = lodestone::minecraft::java::stages::all;
        for (std::size_t is = 0; is < stages.size(); ++is) {
            const auto *s = stages[is];
            if (s->ordinal != v.stage->ordinal) continue;

            for (std::size_t iv = 0; iv < s->versions.size(); ++iv) {
                if (s->versions[iv].ordinal != v.ordinal) continue;
                if (iv > 0) return s->versions[iv - 1];

                for (std::size_t ip = is; ip-- > 0;) {
                    if (const auto &prev = stages[ip]->versions; !prev.empty()) {
                        return prev.back();
                    }
                }

                throw std::out_of_range("No version is present before min()");
            }

            throw std::invalid_argument("Ordinal not present in the given version's parent stage");
        }

        throw std::invalid_argument("Stage not found");
    }
};

template <>
struct lodestone::level::types::RangeLimits<lodestone::minecraft::java::Stage> {
    static_assert(!lodestone::minecraft::java::stages::all.empty(), "stages::all must not be empty");

    static constexpr lodestone::minecraft::java::Stage min() noexcept {
        return *lodestone::minecraft::java::stages::all.front();
    }

    static constexpr lodestone::minecraft::java::Stage max() noexcept {
        return *lodestone::minecraft::java::stages::all.back();
    }
};

template<>
struct std::formatter<lodestone::minecraft::java::Version, char> : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const lodestone::minecraft::java::Version& r, FormatContext& ctx) const {
        return std::formatter<std::string_view>::format(r.name, ctx);
    }
};

template<>
struct fmt::formatter<lodestone::minecraft::java::Version, char> : formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const lodestone::minecraft::java::Version& r, FormatContext& ctx) const {
        return formatter<std::string_view>::format(r.name, ctx);
    }
};


template <>
struct std::hash<lodestone::minecraft::java::Version> {
    std::size_t operator()(const lodestone::minecraft::java::Version& v) const noexcept {
        return std::hash<uint64_t>{}((uint64_t {v.stage->ordinal} << 32) | v.ordinal);
    }
};

#endif // LODESTONE_HISTORY_H