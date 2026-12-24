//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_MCREGIONPLAYERIO_H
#define LODESTONE_MCREGIONPLAYERIO_H

#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>
#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/conversion/alpha/AlphaPlayerIo.h"

#include <libnbt++/tag_compound.h>

#include <Lodestone.Level/world/World.h>

namespace lodestone::minecraft::java::mcregion::player {
    using namespace common::conversion::io::options::presets;
    using namespace conversion::io::options;
    using namespace lodestone::common::safety;
    using namespace conversion::registry;

    class McRegionNbtPlayerIO;

    class McRegionPlayerIO : public conversion::io::PlayerIO<&identifiers::MCREGION_PLAYER_IO, const CommonPlayerReadOptions, const CommonWriteOptions>,
    RegistryIdentifierRelations<
        RegistryIdentifierRelation<&identifiers::NBT_PLAYER_IO, const McRegionNbtPlayerIO, &identifiers::MCREGION_NBT_PLAYER_IO, PlayerIORegistry>
        >
    {
      public:
        Result<std::unique_ptr<level::entity::Player>> read(const CommonPlayerReadOptions &options) const override;
        Status<> write(level::entity::Player *p, const CommonWriteOptions &options) const override;
    };

    class McRegionNbtPlayerIO : public common::conversion::io::NbtPlayerIO<&identifiers::MCREGION_NBT_PLAYER_IO, const CommonNbtFilesystemReadOptions, const EmptyOptions>,
    RegistryIdentifierRelations<
    RegistryIdentifierRelation<&conversion::identifiers::PLAYER_IO, const McRegionPlayerIO, &identifiers::MCREGION_PLAYER_IO, PlayerIORegistry>
    > {
    public:
        Result<std::unique_ptr<level::entity::Player>> read(const CommonNbtFilesystemReadOptions &options) const override;
        Status<> write(level::entity::Player *c, const NbtOutputWriteOptions<const EmptyOptions> &options) const override;
    };
} // namespace lodestone::minecraft::java::mcregion::player

#endif // LODESTONE_MCREGIONPLAYERIO_H
