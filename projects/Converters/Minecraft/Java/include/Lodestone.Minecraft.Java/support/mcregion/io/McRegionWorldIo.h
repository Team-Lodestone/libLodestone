//
// Created by DexrnZacAttack on 11/11/25 using zPc-i2.
//
#ifndef LODESTONE_MCREGIONWORLDIO_H
#define LODESTONE_MCREGIONWORLDIO_H

#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include <Lodestone.Minecraft.Common/Identifiers.h>

#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionChunkIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionPlayerIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionRegionIo.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include <filesystem>

namespace lodestone::minecraft::java::support::mcregion::io {
    using namespace common::conversion::io::options::presets;
    using namespace conversion::io::options;
    using namespace lodestone::common::safety;
    using namespace conversion::registry;

    using lodestone::conversion::registry::IORegistryRelations;
    using lodestone::conversion::registry::RegistryRelation;

    class McRegionWorldIo : public conversion::io::WorldIO<&identifiers::MCREGION_WORLD_IO, const CommonFilesystemOptions<Version>, const CommonFilesystemOptions<Version>>,
                            public IORegistryRelations< // allows us to do getByRelation<&identifiers::NBT_CHUNK_IO>() to get McRegionNbtChunkIO
                                RegistryRelation<&identifiers::NBT_PLAYER_IO, const io::McRegionNbtPlayerIO, &identifiers::MCREGION_NBT_PLAYER_IO,
                                                 PlayerIORegistry>, // TODO we don't have a jungle anvil player type yet
                                RegistryRelation<&identifiers::NBT_CHUNK_IO, const io::McRegionNbtChunkIO, &identifiers::MCREGION_NBT_CHUNK_IO, ChunkIORegistry>,
                                RegistryRelation<&conversion::identifiers::CHUNK_IO, const io::McRegionChunkIO, &identifiers::MCREGION_CHUNK_IO, ChunkIORegistry>,
                                RegistryRelation<&common::identifiers::io::REGION_IO, const io::McRegionRegionIO, &identifiers::MCREGION_REGION_IO, RegionIORegistry>> {
      public:
        using ReadOptions = CommonFilesystemOptions<Version>;
        using WriteOptions = CommonFilesystemOptions<Version>;

        Result<std::unique_ptr<level::world::World>> read(const ReadOptions &options) const override;
        Status<> write(level::world::World *w, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::mcregion::io

#endif // LODESTONE_MCREGIONWORLDIO_H
