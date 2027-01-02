//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/ClassicTests.h"

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"

#include <Lodestone.Minecraft.Java/Identifiers.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>

#include <Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h>

#include <Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2WorldIo.h>

#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h>

namespace lodestone::tests::test {
    ClassicTests::ClassicTests() : TestSuite("ClassicTests") {
        addTest<READ_CLASSIC_WORLD_ZERO,
                tests::ConversionTests::readLevelTest<minecraft::java::identifiers::MINEV1_LEVEL_IO, minecraft::java::support::classic::minev1::io::MineV1LevelIo>>(
            "Read Classic World (Zero)", minecraft::java::versions::classic::c0_0_11a, "worlds/ClassicWorldZero.dat", true);

        addTest<READ_CLASSIC_WORLD_MCA,
                tests::ConversionTests::convertWorldFileTest<minecraft::java::identifiers::MINEV2_WORLD_IO, minecraft::java::support::classic::minev2::io::MineV2WorldIo,
                                                             minecraft::java::identifiers::MCREGION_WORLD_IO, minecraft::java::support::mcregion::io::McRegionWorldIo>>(
            "Read Classic World (The Minecraft Architect)", minecraft::java::versions::classic::c0_0_14a, minecraft::java::versions::beta::b1_7_3, "worlds/mca_server_level-mv2",
            "worlds/mca_server_level", false);
    }
} // namespace lodestone::tests::test
