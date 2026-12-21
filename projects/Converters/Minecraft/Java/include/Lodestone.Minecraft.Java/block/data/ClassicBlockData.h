//
// Created by DexrnZacAttack on 10/18/25 using zPc-i2.
//
#ifndef LODESTONE_CLASSICBLOCKDATA_H
#define LODESTONE_CLASSICBLOCKDATA_H
#include <variant>

#include <Lodestone.Conversion/block/data/AbstractBlockData.h>

#include "Lodestone.Common/registry/Identifier.h"
#include "Lodestone.Minecraft.Java/Identifiers.h"

#include <cstdint>

namespace lodestone::minecraft::java::block::data {
    class ClassicBlockData final : public lodestone::conversion::block::data::AbstractBlockData {
      public:
        explicit constexpr ClassicBlockData(const uint8_t id) : m_id(id) {}

        static constexpr const lodestone::common::registry::Identifier * TYPE = &identifiers::CLASSIC_BLOCK_DATA;
        constexpr const lodestone::common::registry::Identifier * getTypeIdentifier() const override { return TYPE; }

        constexpr uint8_t getId() const { return this->m_id; };

        constexpr size_t hash() const override {
            return std::hash<uint8_t>()(m_id) ^
                   (std::hash<const lodestone::common::registry::Identifier
                                  *>()(getTypeIdentifier())
                    << 8);
        }

        bool equals(const AbstractBlockData *rhs) const override;

        std::string toString() const override {
            return "ClassicBlockData[id=" + std::to_string(m_id) + "]";
        };

      private:
        const uint8_t m_id;
    };
} // namespace lodestone::minecraft::common::block::data

#endif // LODESTONE_BLOCKDATA_H