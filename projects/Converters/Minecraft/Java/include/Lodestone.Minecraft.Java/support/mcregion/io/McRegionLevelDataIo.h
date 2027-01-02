/** @file McRegionLevelDataIo.h
 *
 * @author DexrnZacAttack
 * @date 3/11/26
 *
 * @device zPc-i2
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_MCREGIONLEVELDATAIO_H
#define LODESTONE_MCREGIONLEVELDATAIO_H
#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>
#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/versioning/Version.h"

#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

namespace lodestone::minecraft::java::support::mcregion::io {
    using namespace common::conversion::io::options::presets;

    using lodestone::conversion::registry::IORegistryRelations;
    using lodestone::conversion::registry::RegistryRelation;

    class McRegionNbtLevelDataIO;

    class McRegionLevelDataIO
        : public common::conversion::io::LevelDataIO<&identifiers::MCREGION_LEVEL_DATA_IO, const CommonPlayerReadOptions<Version>, const CommonWriteOptions<Version>>,
          public IORegistryRelations<RegistryRelation<&identifiers::NBT_LEVEL_DATA_IO, const McRegionNbtLevelDataIO, &identifiers::MCREGION_NBT_PLAYER_IO,
                                                      lodestone::conversion::registry::LevelDataIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld, const WriteOptions &options) const override;
    };

    class McRegionNbtLevelDataIO : public common::conversion::io::NbtLevelDataIO<&identifiers::MCREGION_NBT_LEVEL_DATA_IO, const CommonNbtFilesystemReadOptions<Version>,
                                                                                 const lodestone::conversion::io::options::EmptyOptions>,
                                   public IORegistryRelations<RegistryRelation<&identifiers::LEVEL_DATA_IO, const McRegionLevelDataIO, &identifiers::MCREGION_LEVEL_DATA_IO,
                                                                               lodestone::conversion::registry::LevelDataIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const ReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::mcregion::io

#endif // LODESTONE_MCREGIONLEVELDATAIO_H