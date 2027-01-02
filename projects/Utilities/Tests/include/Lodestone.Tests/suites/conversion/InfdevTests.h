//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INFDEVTESTS_H
#define LODESTONE_INFDEVTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class InfdevTests final : public tfw::test::suite::TestSuite {
      public:
        InfdevTests();
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_INFDEVTESTS_H
