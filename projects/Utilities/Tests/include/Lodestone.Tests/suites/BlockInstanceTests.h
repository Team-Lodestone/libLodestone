/** @file BlockInstanceTests.h
 *
 * @author DexrnZacAttack
 * @date 12/31/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_BLOCKINSTANCETESTS_H
#define LODESTONE_BLOCKINSTANCETESTS_H
#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Level/block/Block.h>
#include <Lodestone.Level/properties/TemplatedProperty.h>
#include <Lodestone.Minecraft.Common/material/Materials.h>
#include <TestFramework/test/suite/ITestSuite.h>

namespace lodestone::tests::suites {
    class BlockInstanceTests final : public tfw::test::suite::TestSuite {
      public:
        constexpr static common::registry::Identifier TEST_BLOCK_ID = {"lodestone", "tests/test_block"};

        constexpr static common::registry::Identifier TEST_PROPERTY = {"lodestone", "tests/test_prop"};

        inline static const auto TEST_BLOCK_DEFINITION =
            level::properties::definition::ObjectDefinition(&TEST_PROPERTY, {
                                                                                {TEST_PROPERTY, std::make_unique<level::properties::TemplatedProperty<int>>(0)},
                                                                            });

        inline static level::block::Block TEST_BLOCK = {&TEST_BLOCK_ID, minecraft::common::materials::WATER, &TEST_BLOCK_DEFINITION};

        BlockInstanceTests();

        DEFINE_STATIC_TEST_FUNC(createBlockInstanceWithProperties);
        DEFINE_STATIC_TEST_FUNC(createBlockInstanceWithPropertiesMutate);
    };
} // namespace lodestone::tests::suites

#endif // LODESTONE_BLOCKINSTANCETESTS_H
