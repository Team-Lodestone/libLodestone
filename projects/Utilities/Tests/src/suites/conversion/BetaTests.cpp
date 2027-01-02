//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/BetaTests.h"

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"

#include <TestFramework/TestFramework.h>
#include <filesystem>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>
#include <Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>

#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Minecraft.Common/block/Blocks.h>

namespace lodestone::tests::test {
    BetaTests::BetaTests() : TestSuite("BetaTests") {
        addTest<READ_BETA_SERVER_WORLD,
                tests::ConversionTests::readWorldTest<minecraft::java::identifiers::MCREGION_WORLD_IO, minecraft::java::support::mcregion::io::McRegionWorldIo>>(
            "Read Beta Server World (Zero)", minecraft::java::versions::beta::b1_7_3, "worlds/BetaServerWorld.zip");

        addTest<WRITE_BETA_SUPERFLAT_WORLD, writeSuperflatWorld>("Write Beta Superflat World");
    }

    tfw::test::result::TestResult BetaTests::writeSuperflatWorld(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name("SuperflatWorld");

        const std::filesystem::path outputFolder = util::pathForVersion(OUTPUT_FOLDER, minecraft::java::versions::beta::b1_7_3, "worlds/" + name);
        std::filesystem::create_directories(outputFolder.parent_path());

        const auto wld = std::make_unique<level::world::World>();
        auto defaultLvl = std::make_unique<level::Level>();

        constexpr int bounds = 512;
        for (int x = -bounds; x < bounds; x++) {
            for (int z = -bounds; z < bounds; z++) {
                for (int y = 0; y < 4; y++) {
                    if (y == 0) {
                        defaultLvl->setBlockCreate(level::block::instance::BlockInstance(&minecraft::common::block::Blocks::BEDROCK), x, y, z);
                    } else if (y < 3) {
                        defaultLvl->setBlockCreate(level::block::instance::BlockInstance(&minecraft::common::block::Blocks::DIRT), x, y, z);
                    } else {
                        defaultLvl->setBlockCreate(level::block::instance::BlockInstance(&minecraft::common::block::Blocks::GRASS_BLOCK), x, y, z);
                    }
                }
            }
        }
        wld->addLevel(level::world::World::LevelIdentifiers::PRIMARY, std::move(defaultLvl));

        const conversion::registry::WorldIORegistry &r = conversion::registry::WorldIORegistry::getInstance();

        const auto io = r.getAs<const minecraft::java::support::mcregion::io::McRegionWorldIo>(minecraft::java::identifiers::MCREGION_WORLD_IO);
        const auto res = io->write(wld.get(), minecraft::java::support::mcregion::io::McRegionWorldIo::WriteOptions{outputFolder, minecraft::java::versions::beta::b1_3});

        return util::constructResult(res);
    }
} // namespace lodestone::tests::test
