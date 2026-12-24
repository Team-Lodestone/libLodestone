//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_IORELATIONS_H
#define LODESTONE_IORELATIONS_H
#include "Lodestone.Conversion/io/IObjectIo.h"
#include <Lodestone.Common/registry/Identifier.h>

#include <type_traits>

namespace lodestone::conversion::registry {

    /**
     * @tparam _CategoryIdentifier Category of type
     * @tparam _Type Type to register
     * @tparam _RegistryIdentifier Identifier for the type (must be the same as the one registered in the registry)
     * @tparam _Registry The registry that contains the type and registry identifier
     */
     template<const common::registry::Identifier *_CategoryIdentifier, typename _Type, const common::registry::Identifier *_RegistryIdentifier, typename _Registry>
     struct RegistryIdentifierRelation {
        static constexpr const common::registry::Identifier *CategoryIdentifier = _CategoryIdentifier; // NOLINT
        static constexpr const common::registry::Identifier *RegistryIdentifier = _RegistryIdentifier; // NOLINT
        using Type = _Type;
        using Registry = _Registry;
    };

    /** Inheritable class used for getting local relations based on a category type
     *
     * @implspec A class that wants to add relations should inherit the class, and provide all desired {@ref RegistryIdentifierRelation}s in the template args
     *
     * Usage:
     * ```cpp
     *
     *
     * const AlphaNbtPlayerIO *io = this->getAsByRelation<const AlphaNbtPlayerIO, &identifiers::NBT_PLAYER_IO>();
     * ```
     */
    template <typename... Relations>
    class RegistryIdentifierRelations {
    protected:
        RegistryIdentifierRelations() = default;
    public:
        /** Gets a type instance by registered category identifier relation
         *
         * @param identifier The category type you want to get the instance of
         * @tparam T The type stored in the registry
         *
         * @returns The type, or nullptr if not found.
         */
        template<typename T>
        T* getAsByRelation(const common::registry::Identifier *identifier) const requires (std::is_base_of_v<io::IObjectIO, typename Relations::Type> && ...) {
            static_assert((std::is_same_v<T, typename Relations::Type> || ...), "Given type was never registered in this relation");

            return (Relations::Registry::getInstance().template getAs<T>(*identifier), ...);
        }

        /** Gets a type instance by registered category identifier relation
         *
         * @tparam _CategoryIdentifier The category type you want to get the instance of
         * @tparam T The type stored in the registry
         *
         * @returns The type, or nullptr if not found.
         */
        template<typename T, const common::registry::Identifier *_CategoryIdentifier>
        T* getAsByRelation() const requires (std::is_base_of_v<io::IObjectIO, typename Relations::Type> && ...) {
            static_assert(((_CategoryIdentifier == Relations::CategoryIdentifier) || ...), "Given identifier was never registered in this relation");
            static_assert((std::is_same_v<T, typename Relations::Type> || ...), "Given type was never registered in this relation");

            return getInternal<T, _CategoryIdentifier, Relations...>();
        }

        /** Gets a type-erased instance by registered category identifier relation
         *
         * @tparam _CategoryIdentifier The category type you want to get the instance of
         *
         * @returns The type, or nullptr if not found.
         */
        template<const common::registry::Identifier *_CategoryIdentifier>
        io::IObjectIO* getByRelation() const requires (std::is_base_of_v<io::IObjectIO, typename Relations::Type> && ...) {
            static_assert(((_CategoryIdentifier == Relations::CategoryIdentifier) || ...), "Given identifier was never registered in this relation");

            return (Relations::Registry::getInstance().get(*Relations::RegistryIdentifier), ...);
        }

        /** Gets a type-erased instance by registered category identifier relation
         *
         * @param identifier The category type you want to get the instance of
         *
         * @returns The type, or nullptr if not found.
         */
        io::IObjectIO* getByRelation(const common::registry::Identifier *identifier) const requires (std::is_base_of_v<io::IObjectIO, typename Relations::Type> && ...) {
            return this->template getByRelation<identifier>();
        }
    private:
        template<typename T, const common::registry::Identifier* _CategoryIdentifier, typename Current, typename... Rest>
        T* getInternal() const {
            // array from temu
            if constexpr (_CategoryIdentifier == Current::CategoryIdentifier) {
                static_assert(std::is_same_v<T, typename Current::Type>, "Wrong type for given identifier");

                //we have our id
                return Current::Registry::getInstance().template getAs<T>(*Current::RegistryIdentifier);
            } else {
                if constexpr (sizeof...(Rest) <= 0) {
                    //we hit the end of the array
                    static_assert(sizeof...(Rest) > 0, "Given identifier was never registered in this relation");
                    return nullptr;
                }

                // continue onto next value
                return getInternal<T, _CategoryIdentifier, Rest...>();
            }
        }
    };
}

#endif // LODESTONE_IORELATIONS_H
