//
// Created by zero on 11/19/26.
//

#ifndef LODESTONE_CORE_VERSION_REGISTRY_H
#define LODESTONE_CORE_VERSION_REGISTRY_H

#include <string>
#include <unordered_set>
#include <Lodestone.Common/registry/Identifier.h>

namespace lodestone::core::version {
    // This is stupid...
    struct StringHasher {
        using is_transparent = void;

        [[nodiscard]] size_t operator()(const std::string_view sv) const {
            return std::hash<std::string_view>{}(sv);
        }

        [[nodiscard]] size_t operator()(const std::string &s) const {
            return std::hash<std::string>{}(s);
        }

        [[nodiscard]] size_t operator()(const char *s) const {
            return std::hash<std::string_view>{}(s);
        }
    };

    class VersionRegistry {
    public:
        void registerEdition(
            const std::string &edition,
            std::vector<std::string> versions
        );

        void registerVersion(
            const std::string &edition,
            std::string version
        );

        bool isValid(
            const common::registry::Identifier &identifier
        ) const;

        bool isValid(const std::string_view &edition, const std::string_view &version) const;

        std::optional<int> getVersionId(
            const common::registry::Identifier &identifier
        ) const;

        std::optional<int> getVersionId(
            const std::string &edition,
            const std::string &version
        ) const;

        std::optional<std::string> getVersionName(
            int id
        ) const;

        std::optional<std::string> getEdition(
            int id
        ) const;

        std::unordered_map<std::string, std::unordered_set<std::string, StringHasher, std::equal_to<> >, StringHasher,
            std::
            equal_to<> >
        getEditions() const;

        std::unordered_set<std::string, StringHasher, std::equal_to<> >
        getVersions(const std::string &edition) const;

        std::unordered_set<common::registry::Identifier>
        getAllVersions() const;

    private:
        int m_nextId = 0;

        std::unordered_map<std::string, std::unordered_set<std::string, StringHasher, std::equal_to<> >, StringHasher,
            std::equal_to<> >
        m_editions;

        std::unordered_map<std::string, int> m_versionIds;

        std::unordered_map<int, std::pair<std::string, std::string> >
        m_idToVersion;
    };
}
#endif //LODESTONE_CORE_VERSION_REGISTRY_H
