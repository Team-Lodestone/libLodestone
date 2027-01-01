//
// Created by zero on 6/4/26.
//

#ifndef LODESTONE_RELEASETESTS_H
#define LODESTONE_RELEASETESTS_H

#include <TestFramework/TestFramework.h>

namespace lodestone::tests::test {
    class ReleaseTests final : public tfw::test::suite::TestSuite {
      public:
        ReleaseTests();
    };
} // namespace lodestone::tests::test

#endif // LODESTONE_RELEASETESTS_H
