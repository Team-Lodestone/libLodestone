//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_JUNGLEANVILCHUNKIO_H
#define LODESTONE_JUNGLEANVILCHUNKIO_H
#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

namespace lodestone::minecraft::java::support::anvil::jungle::io {
    using namespace common::conversion::io::options::presets;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class JungleAnvilNbtChunkIO;

    // 1.2.1+
    class JungleAnvilChunkIO
        : public conversion::io::ChunkIO<&identifiers::ANVIL_JUNGLE_CHUNK_IO, const CommonReadOptions<Version>, const CommonChunkWriteOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&identifiers::NBT_CHUNK_IO, const JungleAnvilNbtChunkIO, &identifiers::ANVIL_JUNGLE_NBT_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        static constexpr int CHUNK_WIDTH = 16;
        static constexpr int CHUNK_DEPTH = 16;
        static constexpr int SECTION_HEIGHT = 16;

        lodestone::common::safety::Result<std::unique_ptr<level::chunk::Chunk>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::chunk::Chunk *chunk, const WriteOptions &options) const override;
    };

    class JungleAnvilNbtChunkIO
        : public common::conversion::io::NbtChunkIO<&identifiers::ANVIL_JUNGLE_NBT_CHUNK_IO, const CommonNbtReadOptions<Version>, const CommonChunkOptions<Version>>,
          public IORegistryRelations<
              RegistryRelation<&conversion::identifiers::CHUNK_IO, const JungleAnvilChunkIO, &identifiers::ANVIL_JUNGLE_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::chunk::Chunk>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::chunk::Chunk *chunk, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::anvil::jungle::io

#endif // LODESTONE_JUNGLEANVILCHUNKIO_H
