//
// Created by DexrnZacAttack on 11/2/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"

namespace lodestone::minecraft::java::block::data {
    bool ClassicBlockData::equals(const AbstractBlockData *rhs) const {
        if (const auto c = dynamic_cast<const ClassicBlockData *>(rhs))
            return c->m_id == m_id && c->getTypeIdentifier() == getTypeIdentifier();

        return false;
    }
} // namespace lodestone::minecraft::common::block::data