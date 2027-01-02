/** @file LodestoneLce.h
 *
 * @author DexrnZacAttack
 * @date 3/12/26
 *
 * @device zPc-i2
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_LODESTONELCE_H
#define LODESTONE_LODESTONELCE_H
#include <Lodestone.Common/Defines.h>
#include <Lodestone.Common/registry/Identifiable.h>
#include <Lodestone.Common/registry/Identifier.h>
#include <Lodestone.Core/LodestoneExtension.h>

namespace lodestone::minecraft::console {
    inline constexpr lodestone::common::registry::Identifier IDENTIFIER = {"lodestone", "minecraft/legacy_console"};

    class LODESTONE_API LodestoneLCE : public core::LodestoneExtension, public common::registry::Identifiable<&IDENTIFIER> {
      private:
        LodestoneLCE();

      public:
        static constexpr semver::version<> VERSION{LODESTONE_MINECRAFT_CONSOLE_MAJOR_VERSION, LODESTONE_MINECRAFT_CONSOLE_MINOR_VERSION, LODESTONE_MINECRAFT_CONSOLE_PATCH_VERSION,
                                                   LODESTONE_MINECRAFT_CONSOLE_DEV_VERSION_STR, LODESTONE_MINECRAFT_CONSOLE_GIT_HASH};

        static LodestoneLCE *getInstance();

        void initialize() override;

        lodestone::common::registry::Identifier getIdentifier() const override;
        semver::version<> getVersion() const override;
    };

#ifdef LODESTONE_BUILD_SHARED_LIBS
    extern "C" {
    core::LodestoneExtension *lodestoneInit();
    }
#endif
} // namespace lodestone::minecraft::console

#endif // LODESTONE_LODESTONELCE_H