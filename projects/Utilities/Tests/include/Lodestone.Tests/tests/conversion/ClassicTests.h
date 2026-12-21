//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_CLASSICTESTS_H
#define LODESTONE_CLASSICTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class ClassicTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        static tfw::test::result::TestResult readClassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger);
        static tfw::test::result::TestResult readMinecraftArchitectWorld(tfw::test::logging::loggers::ITestLogger &logger);
    };
} // lodestone::tests::test

#endif //LODESTONE_CLASSICTESTS_H
