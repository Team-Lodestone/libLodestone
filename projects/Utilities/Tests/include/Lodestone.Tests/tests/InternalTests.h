//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INTERNALTESTS_H
#define LODESTONE_INTERNALTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class InternalTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;
    };
} // lodestone::tests::test

#endif //LODESTONE_INTERNALTESTS_H
