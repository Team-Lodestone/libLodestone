//
// Created by zach on 12/20/26.
//

#include "Lodestone.Tests/tests/conversion/ConversionTests.h"

#include "Lodestone.Tests/tests/conversion/AlphaTests.h"
#include "Lodestone.Tests/tests/conversion/BetaTests.h"
#include "Lodestone.Tests/tests/conversion/ClassicTests.h"
#include "Lodestone.Tests/tests/conversion/IndevTests.h"
#include "Lodestone.Tests/tests/conversion/Infdev624Tests.h"
#include "Lodestone.Tests/tests/conversion/InfdevTests.h"
#include "Lodestone.Tests/tests/conversion/PreClassicTests.h"
#include "Lodestone.Tests/tests/conversion/ReleaseTests.h"

namespace lodestone::tests::tests {
    void ConversionTests::registerSubSuites(tfw::test::ITestSuiteRegistrar &reg) {
        reg.addSuite<RUN_PRECLASSIC_TESTS, lodestone::tests::test::PreClassicTests>();
        reg.addSuite<RUN_CLASSIC_TESTS, lodestone::tests::test::ClassicTests>();
        reg.addSuite<RUN_INDEV_TESTS, lodestone::tests::test::IndevTests>();
        reg.addSuite<RUN_INFDEV_TESTS, lodestone::tests::test::InfdevTests>();
        reg.addSuite<RUN_INFDEV624_TESTS, lodestone::tests::test::Infdev624Tests>();
        reg.addSuite<RUN_ALPHA_TESTS, lodestone::tests::test::AlphaTests>();
        reg.addSuite<RUN_BETA_TESTS, lodestone::tests::test::BetaTests>();
        reg.addSuite<RUN_RELEASE_TESTS, lodestone::tests::test::ReleaseTests>();
    }
} // namespace lodestone::tests::tests