//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//
#ifndef LODESTONE_MINEV1CHUNKIO_H
#define LODESTONE_MINEV1CHUNKIO_H

#include <expected>
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/io/options/fs/file/FileReaderOptions.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

namespace lodestone::minecraft::java {
    enum class PreClassicStage : std::uint32_t;
}

namespace lodestone::minecraft::java::classic::minev1 {
    using namespace common::conversion::io::options::presets;

    class MineV1LevelIo : public conversion::io::LevelIO<&identifiers::MINEV1_LEVEL_IO, const CommonReadOptions, const CommonWriteOptions> {
    public:
        static constexpr int WIDTH = 256;
        static constexpr int HEIGHT = 64;
        static constexpr int DEPTH = 256;

        lodestone::common::safety::Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(level::Level *l, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::classic::minev1

#endif // LODESTONE_MINEV1CHUNKIO_H