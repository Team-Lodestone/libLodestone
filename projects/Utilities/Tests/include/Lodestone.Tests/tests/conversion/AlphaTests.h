//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_ALPHATESTS_H
#define LODESTONE_ALPHATESTS_H

#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class AlphaTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readSnowWorldZero);
        DEFINE_STATIC_TEST_FUNC(readNetherWorldZero);
    };
} // lodestone::tests::test

#endif //LODESTONE_ALPHATESTS_H
