//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_ALPHATESTS_H
#define LODESTONE_ALPHATESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class AlphaTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        static tfw::test::result::TestResult readSnowWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
        static tfw::test::result::TestResult readNetherWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
    };
} // lodestone::tests::test

#endif //LODESTONE_ALPHATESTS_H
