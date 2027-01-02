/** @file InfdevZoneIo.h
 *
 * @author Zero_DSRS_VX
 * @date 3/29/26
 *
 * @device mac-8
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_INFDEVZONEIO_H
#define LODESTONE_INFDEVZONEIO_H
#include <Lodestone.Conversion/registry/RegistryRelationTypes.h>

#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/infdev/io/InfdevChunkIo.h"
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

namespace lodestone::minecraft::java::support::infdev::io {
    constexpr uint32_t EXPECTED_MAGIC = 0x13737000;
    constexpr uint16_t EXPECTED_VERSION = 0;

    using conversion::registry::IORegistryRelations;
    using conversion::registry::RegistryRelation;

    class InfdevZoneIo : public conversion::io::LevelIO<&identifiers::INF_624_ZONE_IO, const CommonChunkReadOptions<Version>, const CommonChunkWriteOptions<Version>>,
                         public IORegistryRelations<
                             RegistryRelation<&conversion::identifiers::CHUNK_IO, const InfdevChunkIO, &identifiers::INF_624_CHUNK_IO, conversion::registry::ChunkIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::Level>> read(const ReadOptions &options) const override;

        lodestone::common::safety::Status<> write(level::Level *c, const WriteOptions &options) const override;
    };
} // namespace lodestone::minecraft::java::support::infdev::io

#endif // LODESTONE_INFDEVZONEIO_H
