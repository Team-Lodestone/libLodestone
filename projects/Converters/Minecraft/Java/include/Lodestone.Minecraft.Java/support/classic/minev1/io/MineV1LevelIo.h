//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//
#ifndef LODESTONE_MINEV1CHUNKIO_H
#define LODESTONE_MINEV1CHUNKIO_H

#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/io/options/fs/file/FileReaderOptions.h>
#include <expected>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java {
    enum class PreClassicStage : std::uint32_t;
}

namespace lodestone::minecraft::java::support::classic::minev1::io {
    using namespace common::conversion::io::options::presets;

    using lodestone::conversion::registry::IORegistryRelations;
    using lodestone::conversion::registry::RegistryRelation;

    class MineV1LevelIo : public conversion::io::LevelIO<&identifiers::MINEV1_LEVEL_IO, const CommonReadOptions<Version>, const CommonWriteOptions<Version>> {
      public:
        static constexpr int WIDTH = 256;
        static constexpr int HEIGHT = 64;
        static constexpr int DEPTH = 256;

        lodestone::common::safety::Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::Level *l, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::classic::minev1::io

#endif // LODESTONE_MINEV1CHUNKIO_H