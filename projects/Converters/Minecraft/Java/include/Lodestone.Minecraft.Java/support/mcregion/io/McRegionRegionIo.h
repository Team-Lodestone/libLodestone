//
// Created by DexrnZacAttack on 11/9/25 using zPc-i2.
//
#ifndef LODESTONE_MCREGIONREGIONIO_H
#define LODESTONE_MCREGIONREGIONIO_H
#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionChunkIo.h"
#include <Lodestone.Conversion/Identifiers.h>
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include <cstdint>
#include <stddef.h>

#include <Lodestone.Level/types/Vec2.h>
#include <Lodestone.Minecraft.Common/region/Region.h>

namespace lodestone::minecraft::java::support::mcregion::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class McRegionRegionIO
        : public common::conversion::io::RegionIO<&identifiers::MCREGION_REGION_IO, const CommonChunkReadOptions<Version>, const CommonChunkWriteOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&conversion::identifiers::CHUNK_IO, const io::McRegionChunkIO, &identifiers::MCREGION_CHUNK_IO, conversion::registry::ChunkIORegistry>,
              RegistryRelation<&identifiers::NBT_CHUNK_IO, const io::McRegionNbtChunkIO, &identifiers::MCREGION_NBT_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        static constexpr int CHUNK_COUNT = 1024;
        static constexpr int SECTOR_SIZE = 4096;

        lodestone::common::safety::Result<std::unique_ptr<common::region::Region>> read(const ReadOptions &options) const override;

        // We take coords here so we don't have to convert our existing Level
        // into a Region. The coords are enough information to correctly write
        // the chunks
        lodestone::common::safety::Status<> write(level::Level *c, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::mcregion::io

#endif // LODESTONE_MCREGIONREGIONIO_H