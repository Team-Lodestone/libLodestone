//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_BETATESTS_H
#define LODESTONE_BETATESTS_H

#include "Lodestone.Tests/util/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class BetaTests final : public tfw::test::suite::TestSuite {
      public:
        BetaTests();

        DEFINE_STATIC_TEST_FUNC(writeSuperflatWorld);
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_BETATESTS_H
