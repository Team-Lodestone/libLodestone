//
// Created by DexrnZacAttack on 2/17/26 using zPc-i2.
//
#ifndef LODESTONE_NBTOUTPUTWRITABLE_H
#define LODESTONE_NBTOUTPUTWRITABLE_H
#include "Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h"
#include <Lodestone.Conversion/io/types/Writable.h>

namespace lodestone::minecraft::common::conversion::io::types {
    template <typename W, typename WO> class NbtOutputWritable : public lodestone::conversion::io::types::Writable<W, const options::presets::NbtOutputWriteOptions<WO>> {};
} // namespace lodestone::minecraft::common::conversion::io::types

#endif // LODESTONE_NBTOUTPUTWRITABLE_H