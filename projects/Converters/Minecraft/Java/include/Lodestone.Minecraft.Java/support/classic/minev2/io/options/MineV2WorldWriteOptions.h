//
// Created by DexrnZacAttack on 11/20/25 using zPc-i2.
//
#ifndef LODESTONE_MINEV2WORLDWRITEOPTIONS_H
#define LODESTONE_MINEV2WORLDWRITEOPTIONS_H
#include <Lodestone.Common/registry/Identifier.h>
#include <Lodestone.Level/FiniteLevel.h>
#include <Lodestone.Level/world/World.h>

#include <Lodestone.Conversion/io/options/OptionsBuilder.h>

namespace lodestone::minecraft::java::support::classic::minev2::io::options {
    struct MineV2WorldWriteOptions : virtual conversion::io::options::IOptions {
        lodestone::common::registry::Identifier level = lodestone::level::world::World::LevelIdentifiers::PRIMARY;

        explicit MineV2WorldWriteOptions(const lodestone::common::registry::Identifier &level);
    };
} // namespace lodestone::minecraft::java::support::classic::minev2::io::options

#endif // LODESTONE_MINEV2WORLDWRITEOPTIONS_H