/** @file ParserTests.h
 *
 * @author DexrnZacAttack
 * @date 12/20/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_PARSERTESTS_H
#define LODESTONE_PARSERTESTS_H
#include "Lodestone.Tests/util.h"
#include <TestFramework/test/logging/loggers/ITestLogger.h>
#include <TestFramework/test/suite/ITestSuite.h>

namespace lodestone::tests::suites {
    class ParserTests : public tfw::test::suite::ITestSuite {
    public:
        void registerMethods(tfw::test::ITestRegistrar &reg) override;

        DEFINE_STATIC_TEST_FUNC(parseFlattenedBlockState, const std::string_view &s);
    };
} // namespace lodestone::tests::suites

#endif // LODESTONE_PARSERTESTS_H
