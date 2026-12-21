//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INDEVTESTS_H
#define LODESTONE_INDEVTESTS_H
#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class IndevTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        static tfw::test::result::TestResult readHugeFloatingWorld(tfw::test::logging::loggers::ITestLogger &logger);

        static tfw::test::result::TestResult writeClassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
    };
} // lodestone::tests::test

#endif //LODESTONE_INDEVTESTS_H
