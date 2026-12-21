//
// Created by DexrnZacAttack on 11/2/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"
#include "Lodestone.Minecraft.Java/Identifiers.h"


namespace lodestone::minecraft::java::block::data {
    const void *ClassicBlockData::getIdPtr() const { return &m_id; }

    const void *ClassicBlockData::getDataPtr() const { return &m_data; }

    const std::type_info &ClassicBlockData::getIdType() const {
        return typeid(uint8_t);
    }

    const std::type_info &ClassicBlockData::getDataType() const {
        return typeid(std::monostate);
    }

    const lodestone::common::registry::Identifier *
    ClassicBlockData::getTypeName() const {
        return &identifiers::CLASSIC_BLOCK_DATA;
    }

    const std::type_info &ClassicBlockData::getType() const {
        return typeid(ClassicBlockData);
    }

    bool ClassicBlockData::equals(const AbstractBlockData *rhs) const {
        if (const auto c = dynamic_cast<const ClassicBlockData *>(rhs))
            return c->m_id == m_id && c->getTypeName() == getTypeName();

        return false;
    }
} // namespace lodestone::conversion::block::data