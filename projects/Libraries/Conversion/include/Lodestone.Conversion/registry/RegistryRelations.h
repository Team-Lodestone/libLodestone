//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_IORELATIONS_H
#define LODESTONE_IORELATIONS_H
#include <Lodestone.Common/registry/Identifier.h>

#include <type_traits>

namespace lodestone::conversion::registry {
    /**
     * @tparam _CategoryIdentifier Category of type
     * @tparam _Type Type to register
     * @tparam _RegistryIdentifier Identifier for the type (must be the same as the one registered in the registry)
     * @tparam _Registry The registry that contains the type and registry identifier
     */
    template <const common::registry::Identifier *_CategoryIdentifier, typename _Type, const common::registry::Identifier *_RegistryIdentifier, typename _Registry>
    struct RegistryRelation {
        static constexpr const common::registry::Identifier *CategoryIdentifier = _CategoryIdentifier; // NOLINT
        static constexpr const common::registry::Identifier *RegistryIdentifier = _RegistryIdentifier; // NOLINT

        using Type = _Type;
        using Registry = _Registry;
    };

    namespace detail {
        template<typename T>
        struct is_registry_relation : std::false_type {};

        template<const common::registry::Identifier* _CategoryIdentifier, typename _Type, const common::registry::Identifier* _RegistryIdentifier, typename _Registry>
        struct is_registry_relation<RegistryRelation<_CategoryIdentifier, _Type, _RegistryIdentifier, _Registry>> : std::true_type {};

        template<typename T>
        inline constexpr bool is_registry_relation_v = is_registry_relation<std::remove_cv_t<T>>::value;
    }

    /** Inheritable class used for getting local relations based on a category type
     *
     * @implspec A class that wants to add relations should inherit the class, and provide all desired {@ref RegistryRelation}s in the template args
     *
     * Usage:
     * ```cpp
     *
     *
     * const AlphaNbtPlayerIO *io = this->getByRelation<&identifiers::NBT_PLAYER_IO>();
     * ```
     */
    template <typename TBase, typename... Relations>
    class RegistryRelations {
        using Base = std::remove_cv_t<TBase>;

        static_assert(!detail::is_registry_relation_v<TBase>, "TBase can't be typeof RegistryRelation, you probably forgot to pass TBase.");
        static_assert((detail::is_registry_relation_v<Relations> && ...), "All relations must be typeof RegistryRelation");

      protected:
        RegistryRelations() = default;

      public:
        /**
         * Gets a type instance at compile time by registered category identifier relation.
         *
         * @tparam CategoryIdentifier The category identifier to look up
         * @returns The registered instance with the type as found, or nullptr if not found.
         */
        template<const common::registry::Identifier* CategoryIdentifier>
        const auto* getByRelation() const {
            using Relation = decltype(findRelation<CategoryIdentifier, Relations...>())::type;
            static_assert(std::is_convertible_v<const std::remove_cv_t<typename Relation::Type>*, const Base*>, "Relation type must be convertible to TBase");

            return Relation::Registry::getInstance().template getAs<std::remove_cv_t<typename Relation::Type>>(*Relation::RegistryIdentifier);
        }

        /**
         * Gets a typed instance at runtime by registered category identifier relation.
         *
         * @param identifier The category identifier to look up
         * @tparam T The expected type stored in the registry
         * @returns The registered instance, or nullptr if not found.
         */
        template<typename T>
        const T* getAsByRelation(const common::registry::Identifier* identifier) const {
            static_assert((std::is_same_v<std::remove_cv_t<T>, std::remove_cv_t<typename Relations::Type>> || ...), "Given type was never registered in this relation");
            if (!identifier) return nullptr;

            const T* r = nullptr;
            (tryGetAs<Relations>(identifier, r) || ...);

            return r;
        }

        /** Gets a type-erased instance at runtime by registered category identifier relation
         *
         * @param identifier The category identifier to look up
         *
         * @returns The registered instance as const TBase *, or nullptr if not found.
         */
        const Base *getByRelation(const common::registry::Identifier *identifier) const
        {
            static_assert((std::is_convertible_v<const std::remove_cv_t<typename Relations::Type>*, const Base*> && ...), "All relation types must be convertable to TBase");

            if (!identifier) return nullptr;

            const Base* res = nullptr;
            (tryMatch<Relations>(identifier, res) || ...);

            return res;
        }

      private:
        template<typename TRelation, typename T>
        static bool tryGetAs(const common::registry::Identifier* identifier, const T*& out) {
            using TT = std::remove_cv_t<T>;

            if constexpr (std::is_same_v<TT, std::remove_cv_t<typename TRelation::Type>>) {
                if (*TRelation::CategoryIdentifier == *identifier) {
                    out = TRelation::Registry::getInstance().template getAs<TT>(*TRelation::RegistryIdentifier);
                    return true;
                }
            }

            return false;
        }

        template<typename TRelation>
        static bool tryGet(const common::registry::Identifier* identifier, const io::IObjectIO*& out) {
            if (*TRelation::CategoryIdentifier == *identifier) {
                if constexpr (std::is_convertible_v<decltype(TRelation::Registry::getInstance().get(*TRelation::RegistryIdentifier)), const Base*>) {
                    out = TRelation::Registry::getInstance().get(*TRelation::RegistryIdentifier);
                    return true;
                }

                out = TRelation::Registry::getInstance().template getAs<std::remove_cv_t<typename TRelation::Type>>(*TRelation::RegistryIdentifier);
                return true;
            }

            return false;
        }

        template <const common::registry::Identifier *_CategoryIdentifier, typename Current, typename... Rest>
        static constexpr auto findRelation() {
            // array from temu
            if constexpr (_CategoryIdentifier == Current::CategoryIdentifier) {
                //is current value
                return std::type_identity<Current>{};
            } else if constexpr (sizeof...(Rest) > 0) {
                // continue onto next value
                return findRelation<_CategoryIdentifier, Rest...>();
            } else {
                //we hit the end of the array
                static_assert(sizeof...(Rest) > 0, "Given identifier was never registered in this relation");
                return std::type_identity<void>{};
            }
        }
    };
} // namespace lodestone::conversion::registry

#endif // LODESTONE_IORELATIONS_H
