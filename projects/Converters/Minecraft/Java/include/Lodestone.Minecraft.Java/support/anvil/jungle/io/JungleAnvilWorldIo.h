//
// Created by Zero on 11/26/25.
//

#ifndef LODESTONE_JUNGLEANVILWORLDIO_H
#define LODESTONE_JUNGLEANVILWORLDIO_H

#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include <Lodestone.Minecraft.Common/Identifiers.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilChunkIo.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilRegionIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionPlayerIo.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Conversion/Identifiers.h>
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include <filesystem>

namespace lodestone::minecraft::java::support::anvil::jungle::io {
    using namespace common::conversion::io::options::presets;
    using namespace conversion::io::options;
    using namespace lodestone::common::safety;
    using namespace conversion::registry;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class JungleAnvilWorldIo
        : public conversion::io::WorldIO<&identifiers::ANVIL_JUNGLE_WORLD_IO, const CommonFilesystemOptions<Version>, const CommonFilesystemOptions<Version>>,
          public IORegistryRelations<RegistryRelation<&identifiers::NBT_PLAYER_IO, const support::mcregion::io::McRegionNbtPlayerIO, &identifiers::MCREGION_NBT_PLAYER_IO,
                                                      PlayerIORegistry>, // TODO we don't have a jungle anvil player type yet
                                     RegistryRelation<&identifiers::NBT_CHUNK_IO, const io::JungleAnvilChunkIO, &identifiers::ANVIL_JUNGLE_NBT_CHUNK_IO, ChunkIORegistry>,
                                     RegistryRelation<&conversion::identifiers::CHUNK_IO, const io::JungleAnvilChunkIO, &identifiers::ANVIL_JUNGLE_CHUNK_IO, ChunkIORegistry>,
                                     RegistryRelation<&common::identifiers::io::REGION_IO, const JungleAnvilRegionIO, &identifiers::ANVIL_JUNGLE_REGION_IO, RegionIORegistry>> {
      public:
        Result<std::unique_ptr<level::world::World>> read(const ReadOptions &options) const override;
        Status<> write(level::world::World *w, const WriteOptions &options) const override;
    };

} // namespace lodestone::minecraft::java::support::anvil::jungle::io

#endif // LODESTONE_JUNGLEANVILWORLDIO_H
