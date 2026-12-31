//
// Created by DexrnZacAttack on 10/17/25 using zPc-i2.
//
#ifndef LODESTONE_NAMESPACEDSTRING_H
#define LODESTONE_NAMESPACEDSTRING_H
#include "Lodestone.Common/string/StringSerializable.h"
#include <cstring>
#include <format>

#include "Lodestone.Common/util/Math.h"
#include <fmt/format.h>

// this class required me to upgrade to c++20
namespace lodestone::common::registry {
    class Identifier : public string::StringSerializable {
      protected:
        explicit constexpr Identifier(const char *name) noexcept : m_namespace("lodestone"), m_path(name) {};

      public:
        static const Identifier DEFAULT;

        constexpr Identifier(const char *_namespace, const char *path) noexcept : m_namespace(_namespace), m_path(path) {}

        constexpr Identifier(const Identifier&) = default;
        constexpr Identifier(Identifier&&) = default;
        constexpr Identifier& operator=(const Identifier&) = default;
        constexpr Identifier& operator=(Identifier&&) = default;

        constexpr std::string_view getPath() const noexcept { return m_path; }

        constexpr std::string_view getNamespace() const noexcept { return m_namespace; }

        constexpr std::string getString() const {
            const std::string_view ns = getNamespace();
            const std::string_view path = getPath();

            std::string res;
            res.reserve(ns.size() + 1 + path.size());

            res.append(ns);
            res.push_back(':');
            res.append(path);
            return res;
        }

        constexpr size_t hash() const {
            return util::math::combineHashes(util::math::fnv1a64(m_namespace), util::math::fnv1a64(m_path));
        }

        constexpr std::string toString() const override { return getString(); };

        constexpr bool operator==(const Identifier &rhs) const noexcept { return std::string_view{m_path} == rhs.m_path && std::string_view{m_namespace} == rhs.m_namespace; }

        constexpr operator std::string() const noexcept { return getString(); }

        constexpr friend std::ostream &operator<<(std::ostream &os, const Identifier &s) {
            os << s.getString();
            return os;
        }

      private:
        std::string_view m_namespace;
        std::string_view m_path;
    };

    inline constexpr Identifier Identifier::DEFAULT { "lodestone", "default_identifier" };
} // namespace lodestone::common::registry

template<>
struct std::formatter<lodestone::common::registry::Identifier, char> : std::formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const lodestone::common::registry::Identifier& r, FormatContext& ctx) const {
        return std::format_to(ctx.out(), "{}:{}", r.getNamespace(), r.getPath());
    }
};

template<>
struct fmt::formatter<lodestone::common::registry::Identifier, char> : formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const lodestone::common::registry::Identifier& r, FormatContext& ctx) const {
        return fmt::format_to(ctx.out(), "{}:{}", r.getNamespace(), r.getPath());
    }
};


template <> struct std::hash<lodestone::common::registry::Identifier> {
    size_t operator()(const lodestone::common::registry::Identifier &s) const noexcept {
        return std::hash<std::string_view>{}(s.getPath()) ^ (std::hash<std::string_view>{}(s.getNamespace()) << 1);
    }
};

#endif // LODESTONE_NAMESPACEDSTRING_H