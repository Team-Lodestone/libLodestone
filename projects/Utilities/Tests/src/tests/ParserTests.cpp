/** @file ParserTests.cpp
 *
 * @author DexrnZacAttack
 * @date 12/20/26
 *
 * @device pyrite
 */

#include "Lodestone.Tests/tests/ParserTests.h"

#include <Lodestone.Minecraft.Java/block/data/FlattenedBlockData.h>
#include <TestFramework/test/TestManager.h>

namespace lodestone::tests::suites {
    void ParserTests::registerMethods(tfw::test::ITestRegistrar &reg) {
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string", "garbage:trash[fuck=shit, ahsdihaisd=asdhbasd]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse id-only block state string", "garbage:trash");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse bad block state string", "garbage:trash[fuck==shit, ahsdihaisd=]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no end", "garbage:trash[fuck==shit, ahsdihaisd=");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no start", "garbage:trashfuck==shit, ahsdihaisd=]");
        reg.addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no start,no end", "garbage:trashfuck==shit, ahsdihaisd=");
    }

    tfw::test::result::TestResult ParserTests::parseFlattenedBlockState(tfw::test::logging::loggers::ITestLogger &logger, const std::string_view &s) {
        logger << "Got state str '" << s << "'" << std::endl;

        auto bs = minecraft::java::block::data::FlattenedBlockData::BlockState::parse(s); // bullshit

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