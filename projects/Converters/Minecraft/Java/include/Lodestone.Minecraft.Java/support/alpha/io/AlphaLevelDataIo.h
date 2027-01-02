/** @file AlphaLevelDataIo.h
 *
 * @author DexrnZacAttack
 * @date 4/3/26
 *
 * @device zPc-i2
 */
#ifndef LODESTONE_ALPHALEVELDATAIO_H
#define LODESTONE_ALPHALEVELDATAIO_H
#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/History.h"
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

namespace lodestone::minecraft::java::conversion::alpha {
    using namespace common::conversion::io::options::presets;

    using lodestone::conversion::registry::IORegistryRelations;
    using lodestone::conversion::registry::RegistryRelation;

    class AlphaNbtLevelDataIO;

    class AlphaLevelDataIO
        : public common::conversion::io::LevelDataIO<&identifiers::io::levelData::ALPHA_LEVEL_DATA_IO, const CommonReadOptions<Version>, const CommonWriteOptions<Version>>,
          public IORegistryRelations<RegistryRelation<&identifiers::NBT_LEVEL_DATA_IO, const AlphaNbtLevelDataIO, &identifiers::io::levelData::nbt::ALPHA_NBT_LEVEL_DATA_IO,
                                                      lodestone::conversion::registry::LevelDataIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld, const WriteOptions &options) const override;
    };

    class AlphaNbtLevelDataIO : public common::conversion::io::NbtLevelDataIO<&identifiers::io::levelData::nbt::ALPHA_NBT_LEVEL_DATA_IO, const CommonNbtReadOptions<Version>,
                                                                              const lodestone::conversion::io::options::EmptyOptions>,
                                public IORegistryRelations<RegistryRelation<&identifiers::LEVEL_DATA_IO, const AlphaLevelDataIO, &identifiers::io::levelData::ALPHA_LEVEL_DATA_IO,
                                                                            lodestone::conversion::registry::LevelDataIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::conversion::alpha

#endif // LODESTONE_ALPHALEVELDATAIO_H