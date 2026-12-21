/** @file ParserTests.cpp
 *
 * @author DexrnZacAttack
 * @date 12/20/26
 *
 * @device pyrite
 */

#include "Lodestone.Tests/tests/ParserTests.h"

#include <Lodestone.Minecraft.Common/block/data/FlattenedBlockData.h>
#include <TestFramework/test/TestManager.h>

namespace lodestone::tests::suites {
    void ParserTests::registerMethods(tfw::test::ITestRegistrar &reg) {
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse block state string", &parseFlattenedBlockState, "garbage:trash[fuck=shit, ahsdihaisd=asdhbasd]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse id-only block state string", &parseFlattenedBlockState, "garbage:trash");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse bad block state string", &parseFlattenedBlockState, "garbage:trash[fuck==shit, ahsdihaisd=]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse block state string with no end", &parseFlattenedBlockState, "garbage:trash[fuck==shit, ahsdihaisd=");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse block state string with no start", &parseFlattenedBlockState, "garbage:trashfuck==shit, ahsdihaisd=]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS>("Parse block state string with no start,no end", &parseFlattenedBlockState, "garbage:trashfuck==shit, ahsdihaisd=");
    }

    tfw::test::result::TestResult ParserTests::parseFlattenedBlockState(tfw::test::logging::loggers::ITestLogger &logger, const std::string_view &s) {
        logger << "Got state str '" << s << "'" << std::endl;

        auto bs = minecraft::common::block::data::FlattenedBlockData::BlockState::parse(s); // bullshit

        if (!bs.has_value())
            return tfw::test::result::TestResult(false, std::to_string(std::to_underlying(bs.error())));

        logger << "success" << std::endl;

        auto v = bs.value();
        std::string r;

        r += v.id();
        r += "\nProperties:\n";
        for (auto [k, val] : v.properties()) {
            r += std::format("  - {} = {}\n", k, val);
        }

        return tfw::test::result::TestResult(true, std::move(r));
    }
} // namespace lodestone::tests::suites