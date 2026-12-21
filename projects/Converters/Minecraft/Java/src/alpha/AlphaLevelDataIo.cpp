/** @file AlphaLevelDataIo.cpp
 *
 * @author DexrnZacAttack
 * @date 4/3/26
 * 
 * @device zPc-i2
 */
#include "Lodestone.Minecraft.Java/conversion/alpha/AlphaLevelDataIo.h"

#include <libnbt++/io/stream_reader.h>
#include <stdexcept>

namespace lodestone::minecraft::java::conversion::alpha {
    lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> AlphaLevelDataIO::read(
        const CommonReadOptions &options) const {
        auto streamReader = nbt::io::stream_reader(options.input, endian::big);

        auto [name, root] = streamReader.read_compound();
        nbt::tag_compound &level = root.get()->at("Level").as<nbt::tag_compound>();

        const AlphaNbtLevelDataIO *io = this->getAsByRelation<const AlphaNbtLevelDataIO, &identifiers::NBT_LEVEL_DATA_IO>();

        return io->read(CommonNbtReadOptions {common::conversion::io::options::NbtReaderOptions {
                level
            },
            lodestone::conversion::io::options::versioned::VersionedOptions {
                options.version
            }
        });
    }

    lodestone::common::safety::Status<> AlphaLevelDataIO::write(common::world::data::LevelData *ld,
        const
        CommonWriteOptions &options) const {
        return lodestone::common::safety::fail<lodestone::common::safety::NotImplementedException>();
    }

    lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> AlphaNbtLevelDataIO::read(
        const
        CommonNbtReadOptions &options) const {
        return lodestone::common::safety::fail<lodestone::common::safety::NotImplementedException>();
    }

    lodestone::common::safety::Status<> AlphaNbtLevelDataIO::write(common::world::data::LevelData *ld,
        const
        NbtOutputWriteOptions<const lodestone::conversion::io::options::
        EmptyOptions> &options) const {
        return lodestone::common::safety::fail<lodestone::common::safety::NotImplementedException>();
    }
}