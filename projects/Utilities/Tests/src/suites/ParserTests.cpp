/** @file ParserTests.cpp
 *
 * @author DexrnZacAttack
 * @date 12/20/26
 *
 * @device pyrite
 */

#include "Lodestone.Tests/suites/ParserTests.h"

#include <Lodestone.Minecraft.Java/block/data/FlattenedBlockData.h>
#include <TestFramework/test/TestManager.h>

namespace lodestone::tests::suites {
    ParserTests::ParserTests() : TestSuite("ParserTests") {
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string", "garbage:trash[fuck=shit, ahsdihaisd=asdhbasd]");
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse id-only block state string", "garbage:trash");
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse bad block state string", "garbage:trash[fuck==shit, ahsdihaisd=]");
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no end", "garbage:trash[fuck==shit, ahsdihaisd=");
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no start", "garbage:trashfuck==shit, ahsdihaisd=]");
        addTest<FLATTENED_BLOCKSTATE_TESTS, parseFlattenedBlockState>("Parse block state string with no start,no end", "garbage:trashfuck==shit, ahsdihaisd=");
    }

    tfw::test::result::TestResult ParserTests::parseFlattenedBlockState(tfw::test::logging::loggers::ITestLogger &logger, const std::string_view &s) {
        logger << "Got state str '" << s << "'" << std::endl;

        auto bs = minecraft::java::block::data::FlattenedBlockData::BlockState::parse(s); // bullshit

        if (!bs.has_value())
            return tfw::test::result::TestResult(false, std::to_string(std::to_underlying(bs.error())));

        logger << "success" << std::endl;

        auto v = bs.value();

        std::string r = std::format("{}\nProperties:", v.id());
        if (!v.properties().empty()) {
            for (const auto &[k, val] : v.properties()) {
                std::format_to(std::back_inserter(r), "\n  - {} = {}", k, val);
            }
        } else {
            r += " <none>";
        }

        return tfw::test::result::TestResult(true, std::move(r));
    }
} // namespace lodestone::tests::suites