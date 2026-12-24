//
// Created by DexrnZacAttack on 11/23/25 using zPc-i2.
//

#include "Lodestone.Minecraft.Java/block/data/ExtendedNumericBlockData.h"

namespace lodestone::minecraft::java::block::data {
    size_t ExtendedNumericBlockData::hash() const {
        return std::hash<uint16_t>()(m_id) ^ std::hash<uint8_t>()(m_data) << 8 ^
               (std::hash<const lodestone::common::registry::Identifier *>()(
                    getTypeIdentifier())
                << 16);
    }

    bool ExtendedNumericBlockData::equals(const AbstractBlockData *rhs) const {
        if (const auto c = dynamic_cast<const ExtendedNumericBlockData *>(rhs))
            return c->m_id == m_id && c->m_data == m_data &&
                   c->getTypeIdentifier() == getTypeIdentifier();

        return false;
    }
} // namespace lodestone::minecraft::common::block::data
