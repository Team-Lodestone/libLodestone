//
// Created by DexrnZacAttack on 10/18/25 using zPc-i2.
//
#ifndef LODESTONE_NUMERICBLOCKDATA_H
#define LODESTONE_NUMERICBLOCKDATA_H
#include <cstdint>

#include <Lodestone.Common/registry/Identifier.h>
#include "Lodestone.Minecraft.Java/Identifiers.h"
#include <Lodestone.Conversion/block/data/AbstractBlockData.h>

namespace lodestone::minecraft::java::block::data {
    class NumericBlockData final : public lodestone::conversion::block::data::AbstractBlockData {
      public:
        constexpr NumericBlockData(const uint8_t id, const uint8_t data)
            : m_id(id), m_data(data) {}

        static constexpr const lodestone::common::registry::Identifier* TYPE = &identifiers::NUMERIC_BLOCK_DATA;
        constexpr const lodestone::common::registry::Identifier* getTypeIdentifier() const override { return TYPE; }

        constexpr uint8_t getId() const { return this->m_id; };
        constexpr uint8_t getData() const { return this->m_data; };

        size_t hash() const override;

        bool equals(const AbstractBlockData *rhs) const override;

        std::string toString() const override {
            return std::format("NumericBlockData[id={},data={}]", m_id, m_data);
        };

      private:
        const uint8_t m_id;
        const uint8_t m_data;
    };
} // namespace lodestone::minecraft::common::block::data

#endif // LODESTONE_NUMERICBLOCKDATA_H