//
// Created by DexrnZacAttack on 11/2/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/block/data/NumericBlockData.h"

namespace lodestone::minecraft::java::block::data {
    size_t NumericBlockData::hash() const {
        return std::hash<uint8_t>()(m_id) ^ std::hash<uint8_t>()(m_data) << 8 ^
               (std::hash<const lodestone::common::registry::Identifier *>()(
                    getTypeIdentifier())
                << 16);
    }

    bool NumericBlockData::equals(const AbstractBlockData *rhs) const {
        if (const auto c = dynamic_cast<const NumericBlockData *>(rhs))
            return c->m_id == m_id && c->m_data == m_data &&
                   c->getTypeIdentifier() == getTypeIdentifier();

        return false;
    }
} // namespace lodestone::minecraft::common::block::data