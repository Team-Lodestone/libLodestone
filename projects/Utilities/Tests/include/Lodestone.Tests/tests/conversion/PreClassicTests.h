//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_PRECLASSICTESTS_H
#define LODESTONE_PRECLASSICTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class PreClassicTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        static tfw::test::result::TestResult readPreclassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
    };
} // lodestone::tests::test

#endif //LODESTONE_PRECLASSICTESTS_H
