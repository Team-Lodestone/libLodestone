//
// Created by DexrnZacAttack on 10/16/25 using zPc-i2.
//
#ifndef LODESTONE_MCLEVELLEVELIO_H
#define LODESTONE_MCLEVELLEVELIO_H

#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java::support::indev::io {
    using namespace common::conversion::io::options::presets;
    using namespace conversion::io::options;
    using namespace lodestone::common::safety;
    using namespace conversion::registry;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class McLevelNbtLevelIO;

    class McLevelLevelIo : public conversion::io::LevelIO<&identifiers::MCLEVEL_LEVEL_IO, const CommonReadOptions<Version>, const CommonWriteOptions<Version>>,
                           public IORegistryRelations<RegistryRelation<&identifiers::NBT_LEVEL_IO, const McLevelNbtLevelIO, &identifiers::MCLEVEL_NBT_LEVEL_IO, LevelIORegistry>> {
      public:
        Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;
        Status<> write(level::Level *l, const WriteOptions &options) const override;
    };

    class McLevelNbtLevelIO
        : public common::conversion::io::NbtLevelIO<&identifiers::MCLEVEL_NBT_LEVEL_IO, const CommonNbtReadOptions<Version>, const versioned::VersionedOptions<Version>>,
          public IORegistryRelations<RegistryRelation<&conversion::identifiers::LEVEL_IO, const McLevelLevelIo, &identifiers::MCLEVEL_LEVEL_IO, LevelIORegistry>> {
      public:
        /** Creates a Level from a mclevel Map compound tag */
        Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;

        /** Writes a level to a given NBT compound tag */
        Status<> write(level::Level *l, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::indev::io

#endif // LODESTONE_MCLEVELLEVELIO_H
