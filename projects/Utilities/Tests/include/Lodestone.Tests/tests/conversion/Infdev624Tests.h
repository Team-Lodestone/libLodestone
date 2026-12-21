//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INFDEV624TESTS_H
#define LODESTONE_INFDEV624TESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class Infdev624Tests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        static tfw::test::result::TestResult readWorld4(tfw::test::logging::loggers::ITestLogger &logger);

        static tfw::test::result::TestResult writeSuperflatWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
    };
} // lodestone::tests::test

#endif //LODESTONE_INFDEV624TESTS_H
