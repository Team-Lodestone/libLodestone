//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INTERNALTESTS_H
#define LODESTONE_INTERNALTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class InternalTests final : public tfw::test::suite::TestSuite {
      public:
        InternalTests();
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_INTERNALTESTS_H
