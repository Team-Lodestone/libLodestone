/** @file InfdevWorldIo.h
 *
 * @author Zero_DSRS_VX
 * @date 3/29/26
 *
 * @device mac-8
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_INFDEVWORLDIO_H
#define LODESTONE_INFDEVWORLDIO_H

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/support/infdev/io/InfdevZoneIo.h"
#include <Lodestone.Conversion/Identifiers.h>
#include <Lodestone.Conversion/io/ObjectIOs.h>
#include <Lodestone.Conversion/registry/RegistryRelations.h>

namespace lodestone::minecraft::java::support::infdev::io {
    class InfdevWorldIo : public conversion::io::WorldIO<&identifiers::INF_624_WORLD_IO, const CommonFilesystemOptions<Version>, const CommonFilesystemOptions<Version>>,
                          public IORegistryRelations<
                              RegistryRelation<&conversion::identifiers::LEVEL_IO, const InfdevZoneIo, &identifiers::INF_624_ZONE_IO, conversion::registry::LevelIORegistry>> {
      public:
        lodestone::common::safety::Result<std::unique_ptr<level::world::World>> read(const CommonFilesystemOptions<Version> &options) const override;
        lodestone::common::safety::Status<> write(level::world::World *w, const CommonFilesystemOptions<Version> &options) const override;
    };

} // namespace lodestone::minecraft::java::support::infdev::io

#endif // LODESTONE_INFDEVWORLDIO_H
