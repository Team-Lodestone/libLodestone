//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INDEVTESTS_H
#define LODESTONE_INDEVTESTS_H
#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class IndevTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readHugeFloatingWorld);
        DEFINE_STATIC_TEST_FUNC(writeClassicWorldZero);
    };
} // lodestone::tests::test

#endif //LODESTONE_INDEVTESTS_H
