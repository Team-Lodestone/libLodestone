//
// Created by DexrnZacAttack on 11/2/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/block/data/FlattenedBlockData.h"

namespace lodestone::minecraft::java::block::data {
    bool FlattenedBlockData::equals(const AbstractBlockData *rhs) const {
        if (const auto c = dynamic_cast<const FlattenedBlockData *>(rhs))
            return c->m_state == m_state && c->getTypeIdentifier() == getTypeIdentifier();

        return false;
    }
} // namespace lodestone::minecraft::common::block::data