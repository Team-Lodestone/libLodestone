//
// Created by DexrnZacAttack on 10/16/25 using zPc-i2.
//
#ifndef LODESTONE_MCLEVELLEVELIO_H
#define LODESTONE_MCLEVELLEVELIO_H

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include <libnbt++/nbt_tags.h>

namespace lodestone::minecraft::java::indev {
    using namespace common::conversion::io::options::presets;
    using namespace conversion::io::options;
    using namespace lodestone::common::safety;
    using namespace conversion::registry;

    class McLevelNbtLevelIO;

    class McLevelLevelIo : public conversion::io::LevelIO<&identifiers::MCLEVEL_LEVEL_IO, const CommonReadOptions, const CommonWriteOptions>,
    public RegistryIdentifierRelations<
        RegistryIdentifierRelation<&identifiers::NBT_LEVEL_IO, const McLevelNbtLevelIO, &identifiers::MCLEVEL_NBT_LEVEL_IO, LevelIORegistry>
        > {
      public:
        Result<std::unique_ptr<level::Level>> read(const CommonReadOptions &options) const override;
        Status<> write(level::Level *l, const CommonWriteOptions &options) const override;
    };

    class McLevelNbtLevelIO : public common::conversion::io::NbtLevelIO<&identifiers::MCLEVEL_NBT_LEVEL_IO, const CommonNbtReadOptions, const versioned::VersionedOptions>,
    public RegistryIdentifierRelations<
        RegistryIdentifierRelation<&conversion::identifiers::LEVEL_IO, const McLevelLevelIo, &identifiers::MCLEVEL_LEVEL_IO, LevelIORegistry>
        > {
    public:
        /** Creates a Level from a mclevel Map compound tag */
        Result<std::unique_ptr<level::Level>> read(const CommonNbtReadOptions &options) const override;

        /** Writes a level to a given NBT compound tag */
        Status<> write(level::Level *l, const NbtOutputWriteOptions<const versioned::VersionedOptions> &options) const override;
    };
} // namespace lodestone::minecraft::java::indev

#endif // LODESTONE_MCLEVELLEVELIO_H
