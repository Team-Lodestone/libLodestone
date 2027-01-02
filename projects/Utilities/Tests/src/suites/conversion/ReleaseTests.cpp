//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/ReleaseTests.h"

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"
#include <Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h>

#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilWorldIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>

namespace lodestone::tests::test {
    ReleaseTests::ReleaseTests() : tfw::test::suite::TestSuite("ReleaseTests") {
        addTest<READ_SNOW_RELEASE_WORLD_ZERO,
                tests::ConversionTests::readWorldTest<minecraft::java::identifiers::ANVIL_JUNGLE_WORLD_IO, minecraft::java::support::anvil::jungle::io::JungleAnvilWorldIo>>(
            "Read Snow r1.2.5 World (Zero)", minecraft::java::versions::release::r1_2_5, "worlds/SnowReleaseWorldZero.zip");
        addTest<READ_LOG_BLOCKSTATE_WORLD,
                tests::ConversionTests::convertWorldTest<minecraft::java::identifiers::ANVIL_JUNGLE_WORLD_IO, minecraft::java::support::anvil::jungle::io::JungleAnvilWorldIo,
                                                         minecraft::java::identifiers::MCREGION_WORLD_IO, minecraft::java::support::mcregion::io::McRegionWorldIo>>(
            "Read Log Block State Test World (Dexrn)", minecraft::java::versions::release::r1_2_5, minecraft::java::versions::beta::b1_7_3, "worlds/trees superflat.zip",
            "worlds/trees superflat");
    }
} // namespace lodestone::tests::test
