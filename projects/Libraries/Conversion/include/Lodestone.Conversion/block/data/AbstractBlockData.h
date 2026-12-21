//
// Created by DexrnZacAttack on 10/18/25 using zPc-i2.
//
#ifndef LODESTONE_ABSTRACTBLOCKDATA_H
#define LODESTONE_ABSTRACTBLOCKDATA_H

#include "Lodestone.Conversion/Identifiers.h"

namespace lodestone::conversion::block::data {
    class AbstractBlockData
            : public lodestone::common::string::StringSerializable {
    public:
        struct Hash {
            size_t operator()(const AbstractBlockData *blk) const noexcept {
                return blk ? blk->hash() : 0;
            }
        };

        struct Comparator {
            bool operator()(const AbstractBlockData *lhs,
                            const AbstractBlockData *rhs) const {
                if (lhs == rhs) return true;
                if (!lhs || !rhs) return false;

                return lhs->equals(rhs);
            }
        };

        constexpr ~AbstractBlockData() override = default;

        std::string toString() const override {
            return *this->getTypeIdentifier();
        };

        constexpr virtual size_t hash() const = 0;

        constexpr virtual bool equals(const AbstractBlockData *rhs) const = 0;

        constexpr virtual const lodestone::common::registry::Identifier *
        getTypeIdentifier() const {
            return &lodestone::conversion::identifiers::ABSTRACT_BLOCK_DATA;
        };

        template<class T>
            requires std::is_base_of_v<AbstractBlockData, T>
        constexpr const T* as() const {
            if constexpr (requires { T::TYPE; }) {
                return (getTypeIdentifier() == T::TYPE) ? static_cast<const T*>(this) : nullptr;
            } else if constexpr (std::is_final_v<T>) {
                return (typeid(*this) == typeid(T)) ? static_cast<const T*>(this) : nullptr;
            } else {
                return dynamic_cast<const T*>(this);
            }
        }

        constexpr bool operator==(const AbstractBlockData &rhs) const {
            return this->equals(&rhs);
        }
    };
} // namespace lodestone::conversion::block::data

template <> struct std::hash<lodestone::conversion::block::data::AbstractBlockData *> {
    size_t operator()(const lodestone::conversion::block::data::AbstractBlockData *blk) const noexcept { return blk ? blk->hash() : 0; }
};

#endif // LODESTONE_ABSTRACTBLOCKDATA_H
