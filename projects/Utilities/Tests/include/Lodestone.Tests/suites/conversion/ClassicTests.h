//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_CLASSICTESTS_H
#define LODESTONE_CLASSICTESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class ClassicTests final : public tfw::test::suite::TestSuite {
      public:
        ClassicTests();
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_CLASSICTESTS_H
