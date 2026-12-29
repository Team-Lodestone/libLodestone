/** @file AlphaLevelDataIo.h
 *
 * @author DexrnZacAttack
 * @date 4/3/26
 * 
 * @device zPc-i2
 */
#ifndef LODESTONE_ALPHALEVELDATAIO_H
#define LODESTONE_ALPHALEVELDATAIO_H
#include <Lodestone.Conversion/registry/RegistryRelations.h>
#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/Version.h"
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

namespace lodestone::minecraft::java::conversion::alpha {
    using namespace common::conversion::io::options::presets;

    class AlphaNbtLevelDataIO;

    class AlphaLevelDataIO : public common::conversion::io::LevelDataIO<&identifiers::io::levelData::ALPHA_LEVEL_DATA_IO, const CommonReadOptions, const CommonWriteOptions>,
    public lodestone::conversion::registry::RegistryIdentifierRelations<
        lodestone::conversion::registry::RegistryIdentifierRelation<&identifiers::NBT_LEVEL_DATA_IO, const AlphaNbtLevelDataIO, &identifiers::io::levelData::nbt::ALPHA_NBT_LEVEL_DATA_IO, lodestone::conversion::registry::LevelDataIORegistry>
    >
    {
    public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const CommonReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld, const CommonWriteOptions &options) const override;
    };

    class AlphaNbtLevelDataIO : public common::conversion::io::NbtLevelDataIO<&identifiers::io::levelData::nbt::ALPHA_NBT_LEVEL_DATA_IO, const CommonNbtReadOptions, const lodestone::conversion::io::options::EmptyOptions>,
    public lodestone::conversion::registry::RegistryIdentifierRelations<
        lodestone::conversion::registry::RegistryIdentifierRelation<&identifiers::LEVEL_DATA_IO, const AlphaLevelDataIO, &identifiers::io::levelData::ALPHA_LEVEL_DATA_IO, lodestone::conversion::registry::LevelDataIORegistry>
    > {
    public:
        lodestone::common::safety::Result<std::unique_ptr<common::world::data::LevelData>> read(const CommonNbtReadOptions &options) const override;
        lodestone::common::safety::Status<> write(common::world::data::LevelData *ld,const NbtOutputWriteOptions<const lodestone::conversion::io::options::EmptyOptions> &options) const override;
    };
}

#endif // LODESTONE_ALPHALEVELDATAIO_H