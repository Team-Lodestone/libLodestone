//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/PreClassicTests.h"

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"

#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Minecraft.Java/Identifiers.h>
#include <Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>

namespace lodestone::tests::test {
    PreClassicTests::PreClassicTests() : tfw::test::suite::TestSuite("PreClassicTests") {
        addTest<READ_PRECLASSIC_WORLD_ZERO,
                tests::ConversionTests::readLevelTest<minecraft::java::identifiers::MINEV1_LEVEL_IO, minecraft::java::support::classic::minev1::io::MineV1LevelIo>>(
            "Read Preclassic World (Zero)", minecraft::java::versions::pre_classic::rd132211, "worlds/PreclassicWorldZero.dat", true);
    }
} // namespace lodestone::tests::test
