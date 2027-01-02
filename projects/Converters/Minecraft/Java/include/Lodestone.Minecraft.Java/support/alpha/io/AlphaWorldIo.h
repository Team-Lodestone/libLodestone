//
// Created by Zero on 11/20/25.
//

#ifndef LODESTONE_JAVA_ALPHAWORLDIO_H
#define LODESTONE_JAVA_ALPHAWORLDIO_H
#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/alpha/io/AlphaPlayerIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionChunkIo.h"
#include <Lodestone.Conversion/Identifiers.h>
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java::support::alpha::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class AlphaWorldIo : public conversion::io::WorldIO<&identifiers::ALPHA_WORLD_IO, const CommonFilesystemOptions<Version>, const CommonFilesystemOptions<Version>>,
                         public IORegistryRelations<
                             RegistryRelation<&conversion::identifiers::CHUNK_IO, const support::mcregion::io::McRegionChunkIO, &identifiers::MCREGION_CHUNK_IO,
                                              conversion::registry::ChunkIORegistry>,
                             RegistryRelation<&conversion::identifiers::PLAYER_IO, const io::AlphaPlayerIO, &identifiers::ALPHA_PLAYER_IO, conversion::registry::PlayerIORegistry>,
                             RegistryRelation<&identifiers::NBT_PLAYER_IO, const io::AlphaNbtPlayerIO, &identifiers::ALPHA_NBT_PLAYER_IO, conversion::registry::PlayerIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::world::World>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::world::World *w, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::alpha::io

#endif // LODESTONE_JAVA_ALPHAWORLDIO_H
