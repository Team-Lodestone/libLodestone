//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_MCREGIONCHUNKIO_H
#define LODESTONE_MCREGIONCHUNKIO_H
#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include <libnbt++/tag_compound.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java::support::mcregion::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class McRegionNbtChunkIO;

    class McRegionChunkIO
        : public conversion::io::ChunkIO<&identifiers::MCREGION_CHUNK_IO, const CommonReadOptions<Version>, const CommonChunkWriteOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&identifiers::NBT_CHUNK_IO, const McRegionNbtChunkIO, &identifiers::MCREGION_NBT_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        static constexpr int CHUNK_WIDTH = 16;
        static constexpr int CHUNK_DEPTH = 16;
        static constexpr int CHUNK_HEIGHT = 128;

        lodestone::common::safety::Result<std::unique_ptr<level::chunk::Chunk>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::chunk::Chunk *c, const WriteOptions &options) const override;
    };

    class McRegionNbtChunkIO
        : public common::conversion::io::NbtChunkIO<&identifiers::MCREGION_NBT_CHUNK_IO, const CommonNbtReadOptions<Version>, const CommonChunkOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&conversion::identifiers::CHUNK_IO, const McRegionChunkIO, &identifiers::MCREGION_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::chunk::Chunk>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::chunk::Chunk *c, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::mcregion::io

#endif // LODESTONE_MCREGIONCHUNKIO_H
