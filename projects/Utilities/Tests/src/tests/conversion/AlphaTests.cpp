//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/tests/conversion/AlphaTests.h"

#include <filesystem>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Java/conversion/alpha/AlphaWorldIo.h>
#include <TestFramework/TestFramework.h>
#include <TestFramework/test/logging/loggers/ITestLogger.h>
#include <TestFramework/test/result/TestResult.h>

#include <Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h>
#include "Lodestone.Tests/util.h"
#include "Lodestone.Tests/util/ZipUtils.h"

namespace lodestone::tests::test {
    void AlphaTests::registerMethods(tfw::test::ITestRegistrar &reg) {
        reg.addTest<READ_SNOW_WORLD_ZERO, readSnowWorldZero>("Read Snow World (Zero)");
        reg.addTest<READ_NETHER_WORLD_ZERO, readNetherWorldZero>("Read Nether World (Zero)");
    }

    tfw::test::result::TestResult AlphaTests::readSnowWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name("SnowWorldZero");
        const std::filesystem::path inputFile(util::INPUT_FOLDER / "alpha" / "a1.1.2_01" / "worlds" / (name + ".zip"));

        const std::filesystem::path temp_dir = std::filesystem::temp_directory_path() / name;

        std::filesystem::remove_all(temp_dir);

        util::ZipUtils::extractAll(inputFile, temp_dir);

        logger << "Input: " << temp_dir << std::endl;

        const auto *inputIo = conversion::registry::WorldIORegistry::getInstance().getAs<const minecraft::java::alpha::world::AlphaWorldIo>(minecraft::java::identifiers::ALPHA_WORLD_IO);
        const auto wld = inputIo->read(minecraft::java::alpha::world::AlphaWorldIo::ReadOptions {
            conversion::io::options::fs::FilesystemPathOptions { temp_dir },
conversion::io::options::versioned::VersionedOptions { static_cast<int>(minecraft::java::versions::infdev::Index::inf20100629) }
        });

        return util::constructResult(wld);
    }

    tfw::test::result::TestResult AlphaTests::readNetherWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name("NetherWorldZero");
        const std::filesystem::path inputFile(util::INPUT_FOLDER / "alpha" / "a1.2.6" / "worlds" / (name + ".zip"));

        // Remove and extract to temporary directory
        const std::filesystem::path temp_dir = std::filesystem::temp_directory_path() / name;
        std::filesystem::remove_all(temp_dir);
        util::ZipUtils::extractAll(inputFile, temp_dir);

        logger << "Input: " << temp_dir << std::endl;

        const auto *inputIo = conversion::registry::WorldIORegistry::getInstance().getAs<const minecraft::java::alpha::world::AlphaWorldIo>(minecraft::java::identifiers::ALPHA_WORLD_IO);
        const auto wld = inputIo->read(minecraft::java::alpha::world::AlphaWorldIo::ReadOptions {
            conversion::io::options::fs::FilesystemPathOptions {
                temp_dir
            },
            conversion::io::options::versioned::VersionedOptions {
                static_cast<int>(minecraft::java::versions::infdev::Index::inf20100629)
            }
        });

        return util::constructResult(wld);
    }
}
