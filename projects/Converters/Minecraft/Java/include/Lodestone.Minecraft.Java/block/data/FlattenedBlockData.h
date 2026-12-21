//
// Created by DexrnZacAttack on 10/18/25 using zPc-i2.
//
#ifndef LODESTONE_FLATTENEDBLOCKDATA_H
#define LODESTONE_FLATTENEDBLOCKDATA_H
#include <variant>

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>
#include <Lodestone.Common/registry/Identifier.h>

namespace lodestone::minecraft::java::block::data {
    class FlattenedBlockData final : public conversion::block::data::AbstractBlockData {
      public:
        explicit constexpr FlattenedBlockData(const std::string &id)
            : m_id(id) {}

        constexpr const std::string &getId() const { return this->m_id; };

        const void *getIdPtr() const override;

        const void *getDataPtr() const override;

        const std::type_info &getIdType() const override;

        const std::type_info &getDataType() const override;

        const lodestone::common::registry::Identifier *
        getTypeName() const override;

        const std::type_info &getType() const override;

        constexpr size_t hash() const override {
            return std::hash<std::string>()(m_id) ^
                   (std::hash<const lodestone::common::registry::Identifier
                                  *>()(getTypeName())
                    << 8);
        }

        bool equals(const AbstractBlockData *rhs) const override;

        std::string toString() const override {
            return std::format("FlattenedBlockData[id={}]", m_id);
        };

      private:
        const std::string m_id;
        const std::monostate m_data = {};
    };
} // namespace lodestone::conversion::block::data

#endif // LODESTONE_FLATTENEDBLOCKDATA_H