//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_BETATESTS_H
#define LODESTONE_BETATESTS_H

#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class BetaTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readBetaServerWorld);
        DEFINE_STATIC_TEST_FUNC(writeSuperflatWorld);
    };
} // lodestone::tests::test

#endif //LODESTONE_BETATESTS_H
