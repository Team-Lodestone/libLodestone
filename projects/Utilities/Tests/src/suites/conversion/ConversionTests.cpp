//
// Created by zach on 12/20/26.
//

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"

#include "Lodestone.Tests/suites/conversion/AlphaTests.h"
#include "Lodestone.Tests/suites/conversion/BetaTests.h"
#include "Lodestone.Tests/suites/conversion/ClassicTests.h"
#include "Lodestone.Tests/suites/conversion/IndevTests.h"
#include "Lodestone.Tests/suites/conversion/Infdev624Tests.h"
#include "Lodestone.Tests/suites/conversion/InfdevTests.h"
#include "Lodestone.Tests/suites/conversion/PreClassicTests.h"
#include "Lodestone.Tests/suites/conversion/ReleaseTests.h"

namespace lodestone::tests::tests {
    ConversionTests::ConversionTests() : TestSuite("ConversionTests") {
        addSuite<RUN_PRECLASSIC_TESTS, lodestone::tests::test::PreClassicTests>();
        addSuite<RUN_CLASSIC_TESTS, lodestone::tests::test::ClassicTests>();
        addSuite<RUN_INDEV_TESTS, lodestone::tests::test::IndevTests>();
        addSuite<RUN_INFDEV_TESTS, lodestone::tests::test::InfdevTests>();
        addSuite<RUN_INFDEV624_TESTS, lodestone::tests::test::Infdev624Tests>();
        addSuite<RUN_ALPHA_TESTS, lodestone::tests::test::AlphaTests>();
        addSuite<RUN_BETA_TESTS, lodestone::tests::test::BetaTests>();
        addSuite<RUN_RELEASE_TESTS, lodestone::tests::test::ReleaseTests>();
    }
} // namespace lodestone::tests::tests