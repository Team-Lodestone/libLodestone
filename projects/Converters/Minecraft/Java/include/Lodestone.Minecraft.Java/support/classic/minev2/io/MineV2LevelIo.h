//
// Created by DexrnZacAttack on 10/16/25 using zPc-i2.
//
#ifndef LODESTONE_MINEV2LEVELIO_H
#define LODESTONE_MINEV2LEVELIO_H

#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/registry/Registries.h>

#include <Lodestone.Conversion/Identifiers.h>

#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java::support::classic::minev2::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class MineV2WorldIo;

    class MineV2LevelIo : public conversion::io::LevelIO<&identifiers::MINEV2_LEVEL_IO, const CommonReadOptions<Version>, const CommonWriteOptions<Version>>,
                          public IORegistryRelations<
                              RegistryRelation<&conversion::identifiers::WORLD_IO, const MineV2WorldIo, &identifiers::MINEV2_WORLD_IO, conversion::registry::WorldIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::Level *l, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::classic::minev2::io

#endif // LODESTONE_MINEV2LEVELIO_H