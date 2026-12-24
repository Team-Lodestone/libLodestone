//
// Created by zach on 12/20/26.
//

#ifndef LODESTONE_CONVERSIONTESTS_H
#define LODESTONE_CONVERSIONTESTS_H

#include <TestFramework/test/suite/ITestSuite.h>

namespace lodestone::tests::tests {
    class ConversionTests : public tfw::test::suite::ITestSuite {
      public:
        void registerSubSuites(tfw::test::ITestSuiteRegistrar &reg) override;
    };
} // namespace lodestone::tests::tests

#endif // LODESTONE_CONVERSIONTESTS_H
