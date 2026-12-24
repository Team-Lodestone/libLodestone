//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_CLASSICTESTS_H
#define LODESTONE_CLASSICTESTS_H

#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class ClassicTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readClassicWorldZero);
        DEFINE_STATIC_TEST_FUNC(readMinecraftArchitectWorld);
    };
} // lodestone::tests::test

#endif //LODESTONE_CLASSICTESTS_H
