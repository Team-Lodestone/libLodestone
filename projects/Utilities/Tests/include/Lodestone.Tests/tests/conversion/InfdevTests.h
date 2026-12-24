//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INFDEVTESTS_H
#define LODESTONE_INFDEVTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class InfdevTests : public tfw::test::suite::ITestSuite {
      public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_INFDEVTESTS_H
