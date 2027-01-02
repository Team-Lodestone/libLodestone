//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/AlphaTests.h"

#include <filesystem>

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"
#include <Lodestone.Minecraft.Java/support/alpha/io/AlphaWorldIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>
#include <TestFramework/test/result/TestResult.h>

namespace lodestone::tests::test {
    AlphaTests::AlphaTests() : TestSuite("AlphaTests") {
        addTest<READ_SNOW_WORLD_ZERO, tests::ConversionTests::readWorldTest<minecraft::java::identifiers::ALPHA_WORLD_IO, minecraft::java::support::alpha::io::AlphaWorldIo>>(
            "Read Snow World (Zero)", minecraft::java::versions::alpha::a1_1_2_01, "worlds/SnowWorldZero.zip");

        addTest<READ_NETHER_WORLD_ZERO, tests::ConversionTests::readWorldTest<minecraft::java::identifiers::ALPHA_WORLD_IO, minecraft::java::support::alpha::io::AlphaWorldIo>>(
            "Read Nether World (Zero)", minecraft::java::versions::alpha::a1_2_6, "worlds/NetherWorldZero.zip");
    }
} // namespace lodestone::tests::test
