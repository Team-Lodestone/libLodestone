//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_RELEASETESTS_H
#define LODESTONE_RELEASETESTS_H

#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class ReleaseTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readSnowReleaseWorldZero);
    };
} // lodestone::tests::test

#endif //LODESTONE_RELEASETESTS_H
