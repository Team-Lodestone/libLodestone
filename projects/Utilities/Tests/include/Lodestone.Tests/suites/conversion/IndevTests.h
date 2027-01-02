//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_INDEVTESTS_H
#define LODESTONE_INDEVTESTS_H
#include "Lodestone.Tests/util/util.h"

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class IndevTests final : public tfw::test::suite::TestSuite {
      public:
        IndevTests();

        DEFINE_STATIC_TEST_FUNC(readHugeFloatingWorld);
        DEFINE_STATIC_TEST_FUNC(writeClassicWorldZero);
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_INDEVTESTS_H
