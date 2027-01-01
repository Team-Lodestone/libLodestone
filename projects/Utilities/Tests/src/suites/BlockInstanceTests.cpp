/** @file BlockInstanceTests.cpp
 *
 * @author DexrnZacAttack
 * @date 12/31/26
 *
 * @device pyrite
 */

#include "Lodestone.Tests/suites/BlockInstanceTests.h"

#include <Lodestone.Level/block/instance/BlockInstance.h>

namespace lodestone::tests::suites {
    BlockInstanceTests::BlockInstanceTests() {
        addTest<CREATE_WITH_PROPERTIES, createBlockInstanceWithProperties>("Create block instance with properties");
        addTest<CREATE_WITH_PROPERTIES_MUTATE, createBlockInstanceWithPropertiesMutate>("Create block instance with properties and mutate");
    }

    tfw::test::result::TestResult BlockInstanceTests::createBlockInstanceWithProperties(tfw::test::logging::loggers::ITestLogger &logger) {
        const level::block::instance::BlockInstance instance{&TEST_BLOCK};

        for (auto [k, v] : instance.properties()) {
            logger << k << " -> " << *v->getTypeName() << std::endl;
        }

        return tfw::test::result::TestResult(true, instance.toString());
    }

    tfw::test::result::TestResult BlockInstanceTests::createBlockInstanceWithPropertiesMutate(tfw::test::logging::loggers::ITestLogger &logger) {
        level::block::instance::BlockInstance instance{&TEST_BLOCK};
        instance.setProperty({"shit", "fuck"}, 0);

        for (auto [k, v] : instance.properties()) {
            logger << k << " -> " << *v->getTypeName() << std::endl;
        }

        return tfw::test::result::TestResult(true, instance.toString());
    }
} // namespace lodestone::tests::suites