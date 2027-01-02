//
// Created by DexrnZacAttack on 11/26/25 using zPc-i2.
//
#ifndef LODESTONE_JUNGLEANVILREGIONIO_H
#define LODESTONE_JUNGLEANVILREGIONIO_H
#include <Lodestone.Conversion/Identifiers.h>
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilChunkIo.h"
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/region/Region.h>

namespace lodestone::minecraft::java::support::anvil::jungle::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class JungleAnvilRegionIO
        : public common::conversion::io::RegionIO<&identifiers::ANVIL_JUNGLE_REGION_IO, const CommonChunkReadOptions<Version>, const CommonChunkWriteOptions<Version>>,
          IORegistryRelations<
              RegistryRelation<&conversion::identifiers::CHUNK_IO, const io::JungleAnvilChunkIO, &identifiers::ANVIL_JUNGLE_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        static constexpr int CHUNK_COUNT = 1024;
        static constexpr int SECTOR_SIZE = 4096;

        lodestone::common::safety::Result<std::unique_ptr<common::region::Region>> read(const ReadOptions &options) const override;

        // We take coords here so we don't have to convert our existing Level
        // into a Region. The coords are enough information to correctly write
        // the chunks
        lodestone::common::safety::Status<> write(level::Level *c, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::anvil::jungle::io

#endif // LODESTONE_ANVILREGIONIO_H