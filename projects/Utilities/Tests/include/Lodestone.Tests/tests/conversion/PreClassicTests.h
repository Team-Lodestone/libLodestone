//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_PRECLASSICTESTS_H
#define LODESTONE_PRECLASSICTESTS_H

#include "Lodestone.Tests/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class PreClassicTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(readPreclassicWorldZero);
    };
} // lodestone::tests::test

#endif //LODESTONE_PRECLASSICTESTS_H
