//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/Infdev624Tests.h"

#include "Lodestone.Tests/suites/conversion/ConversionTests.h"

#include <Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h>
#include <Lodestone.Conversion/io/options/versioned/VersionedOptions.h>
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Level/world/World.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>
#include <Lodestone.Minecraft.Java/Identifiers.h>

#include <Lodestone.Minecraft.Java/support/infdev/io/InfdevWorldIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>
#include <TestFramework/TestFramework.h>
#include <filesystem>

#include <Lodestone.Minecraft.Java/support/alpha/io/AlphaWorldIo.h>

#include <Lodestone.Minecraft.Common/block/Blocks.h>

namespace lodestone::tests::test {
    Infdev624Tests::Infdev624Tests() : tfw::test::suite::TestSuite("Infdev624Tests") {
        addTest<READ_INFDEV_624_WORLD4, tests::ConversionTests::readWorldTest<minecraft::java::identifiers::INF_624_WORLD_IO, minecraft::java::support::infdev::io::InfdevWorldIo>>(
            "Read Infdev 624 World4 (Zero)", minecraft::java::versions::infdev::inf20100624, "worlds/World4.zip");
        addTest<WRITE_INFDEV_624_SUPERFLAT_WORLD_ZERO, writeSuperflatWorldZero>("Write Infdev 624 Superflat World (Zero)");
    }

    tfw::test::result::TestResult Infdev624Tests::writeSuperflatWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const auto wld = std::make_unique<level::world::World>();
        auto defaultLvl = std::make_unique<level::Level>();

        const std::filesystem::path outputFolder = util::pathForVersion(OUTPUT_FOLDER, minecraft::java::versions::infdev::inf20100624, "worlds/SuperflatWorld");

        constexpr int bounds = 1024;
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

        const auto *outputIo =
            conversion::registry::WorldIORegistry::getInstance().getAs<const minecraft::java::support::infdev::io::InfdevWorldIo>(minecraft::java::identifiers::INF_624_WORLD_IO);
        outputIo->write(wld.get(), CommonFilesystemOptions{conversion::io::options::fs::FilesystemPathOptions{outputFolder},
                                                           conversion::io::options::versioned::VersionedOptions{minecraft::java::versions::infdev::inf20100624}});

        return tfw::test::result::TestResult(true, wld->toString());
    }
} // namespace lodestone::tests::test
