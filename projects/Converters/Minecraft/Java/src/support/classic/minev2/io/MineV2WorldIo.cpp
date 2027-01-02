//
// Created by DexrnZacAttack on 11/2/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2WorldIo.h"

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/classic/minev2/MineV2World.h"
#include "Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2LevelIo.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <BinaryIO/buffer/BinaryBuffer.h>
#include <Lodestone.Common/util/Util.h>

#include <BinaryIO/stream/BinaryInputStream.h>
#include <BinaryIO/stream/BinaryOutputStream.h>

namespace lodestone::minecraft::java::support::classic::minev2::io {
    lodestone::common::safety::Result<std::unique_ptr<level::world::World>> MineV2WorldIo::read(const ReadOptions &options) const {
        if (options.version.stage != &stages::classic)
            return lodestone::common::safety::fail<std::runtime_error>(std::format("Expected a version inside the '{}' stage, got version '{}' found inside stage '{}'",
                                                                                   stages::classic.name, options.version.id, options.version.stage->name));

        bio::stream::BinaryInputStream bis(options.input);

        const uint32_t sig = bis.readBE<uint32_t>();
        if (sig != SIGNATURE) {
            return lodestone::common::safety::fail<std::runtime_error>(std::format("Signature '0x{:08X}' does not match expected 0x{:08X}", sig, SIGNATURE));
        }

        char ver = bis.readSignedByte();
        if (ver != VERSION)
            return lodestone::common::safety::fail<std::runtime_error>(std::format("Version '0x{:02X}' does not match expected 0x{:02X}", ver, VERSION));

        const std::string name = bis.readStringWithLength<char>(bio::util::ByteOrder::BIG, bio::util::string::StringLengthEncoding::LENGTH_PREFIX);
        const std::string author = bis.readStringWithLength<char>(bio::util::ByteOrder::BIG, bio::util::string::StringLengthEncoding::LENGTH_PREFIX);
        uint64_t creationTime = bis.readBE<uint64_t>(); // todo use

        const auto *lio = this->getByRelation<&lodestone::conversion::identifiers::LEVEL_IO>();
        auto res = lio->read(CommonReadOptions<Version>{conversion::io::options::fs::file::FileReaderOptions{bis.getStream()},
                                                        conversion::io::options::versioned::VersionedOptions{options.version}});

        if (!res)
            return std::unexpected(std::move(res.error()));

        res.value()->setCreationTime(creationTime);

        return std::make_unique<MineV2World>(std::move(*res), name, author);
    }

    lodestone::common::safety::Status<> MineV2WorldIo::write(level::world::World *w, const MineV2WriteOptions &options) const {
        bio::stream::BinaryOutputStream bos(options.output);

        bos.writeBE<uint32_t>(SIGNATURE);
        bos.writeByte(1);

        bos.writeString<char>(w->getName(), bio::util::ByteOrder::BIG, bio::util::string::StringLengthEncoding::LENGTH_PREFIX);

        if (MineV2World *mv2 = dynamic_cast<MineV2World *>(w)) {
            bos.writeString<char>(mv2->getAuthor(), bio::util::ByteOrder::BIG, bio::util::string::StringLengthEncoding::LENGTH_PREFIX);
        } else {
            bos.writeString<char>("Player", bio::util::ByteOrder::BIG, bio::util::string::StringLengthEncoding::LENGTH_PREFIX);
        }

        bos.writeBE<uint64_t>(w->getCreationTime());

        const auto *lio = this->getByRelation<&conversion::identifiers::LEVEL_IO>();
        return lio->write(w->getLevel(options.level), CommonWriteOptions<Version>{conversion::io::options::fs::file::FileWriterOptions{bos.getStream()},
                                                                                  conversion::io::options::versioned::VersionedOptions{options.version}}); // todo: VERSION STUFF
    }
} // namespace lodestone::minecraft::java::support::classic::minev2::io
