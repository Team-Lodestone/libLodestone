//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_ALPHAPLAYERIO_H
#define LODESTONE_ALPHAPLAYERIO_H

#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java::support::alpha::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class AlphaNbtPlayerIO;

    class AlphaPlayerIO : public conversion::io::PlayerIO<&identifiers::ALPHA_PLAYER_IO, const CommonPlayerReadOptions<Version>, const CommonWriteOptions<Version>>,
                          public IORegistryRelations<
                              RegistryRelation<&identifiers::NBT_PLAYER_IO, const AlphaNbtPlayerIO, &identifiers::ALPHA_NBT_PLAYER_IO, conversion::registry::PlayerIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::entity::Player>> read(const ReadOptions &options) const override;

        lodestone::common::safety::Status<> write(level::entity::Player *p, const WriteOptions &options) const override;
    };

    class AlphaNbtPlayerIO
        : public common::conversion::io::NbtPlayerIO<&identifiers::ALPHA_NBT_PLAYER_IO, const CommonNbtFilesystemReadOptions<Version>,
                                                     const conversion::io::options::versioned::VersionedOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&conversion::identifiers::PLAYER_IO, const AlphaPlayerIO, &identifiers::ALPHA_PLAYER_IO, conversion::registry::PlayerIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::entity::Player>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::entity::Player *plr, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::alpha::io

#endif // LODESTONE_ALPHAPLAYERIO_H
