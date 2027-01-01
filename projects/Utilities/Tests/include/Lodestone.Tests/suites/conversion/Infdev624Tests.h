//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INFDEV624TESTS_H
#define LODESTONE_INFDEV624TESTS_H

#include "Lodestone.Tests/util/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class Infdev624Tests final : public tfw::test::suite::TestSuite {
      public:
        Infdev624Tests();

        DEFINE_STATIC_TEST_FUNC(writeSuperflatWorldZero);
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_INFDEV624TESTS_H
