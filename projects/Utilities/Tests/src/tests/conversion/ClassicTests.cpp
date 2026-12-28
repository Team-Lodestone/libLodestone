//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/tests/conversion/ClassicTests.h"

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Java/Identifiers.h>
#include <TestFramework/TestFramework.h>
#include <libnbt++/io/izlibstream.h>

#include <Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h>

#include <Lodestone.Level/world/World.h>
#include <Lodestone.Minecraft.Java/conversion/alpha/AlphaWorldIo.h>
#include <Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2LevelIo.h>
#include <Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2WorldIo.h>

#include <Lodestone.Minecraft.Java/conversion/mcregion/McRegionWorldIo.h>

#include <Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h>
#include "Lodestone.Tests/util.h"

namespace lodestone::tests::test {
    void ClassicTests::registerMethods(tfw::test::ITestRegistrar &reg) {
        reg.addTest<READ_CLASSIC_WORLD_ZERO, readClassicWorldZero>("Read Classic World (Zero)");
        reg.addTest<READ_CLASSIC_WORLD_MCA, readMinecraftArchitectWorld>("Read Classic World (The Minecraft Architect)");
    }

    tfw::test::result::TestResult ClassicTests::readClassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name = "ClassicWorldZero.dat";
        const std::filesystem::path inputFile = util::INPUT_FOLDER / "classic" / "c0.0.11a" / "worlds" / name;

        if (!std::filesystem::exists(inputFile)) {
            throw std::runtime_error("Input file does not exist: " + std::string(inputFile));
        }

        logger << inputFile << std::endl;

        std::ifstream strm(inputFile, std::ios::binary);
        zlib::izlibstream zstrm(strm);

        const auto *inputIo = conversion::registry::LevelIORegistry::getInstance().getAs<const minecraft::java::classic::minev1::MineV1LevelIo>(minecraft::java::identifiers::MINEV1_LEVEL_IO);

        auto lvl = inputIo->read(minecraft::common::conversion::io::options::presets::CommonReadOptions {
            conversion::io::options::fs::file::FileReaderOptions{
                zstrm
            },
            conversion::io::options::versioned::VersionedOptions {
                static_cast<int>(minecraft::java::versions::classic::Index::c0_0_12a)
            }
        });

        return util::constructResult(lvl);
    }

    //todo remove am converting a world for minecraft architect
    tfw::test::result::TestResult ClassicTests::readMinecraftArchitectWorld(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name("mca_server_level");
        const std::filesystem::path inputFile = util::INPUT_FOLDER / "classic" / "c0.0.11a" / "worlds" / name;
        const std::filesystem::path outputDirectory = util::OUTPUT_FOLDER / "beta" / "worlds" / name;

        if (!std::filesystem::exists(inputFile)) {
            throw std::runtime_error("Input file does not exist: " + std::string(inputFile));
        }

        if (!std::filesystem::exists(outputDirectory)) {
            if (!std::filesystem::create_directories(outputDirectory))
                throw std::runtime_error("Failed to create output directory: " + std::string(outputDirectory));
        }


        logger << inputFile << std::endl;

        std::ifstream strm(inputFile, std::ios::binary);
        // zlib::izlibstream zstrm(strm);

        const auto *inputIo = conversion::registry::WorldIORegistry::getInstance().getAs<const minecraft::java::classic::minev2::MineV2WorldIo>(minecraft::java::identifiers::MINEV2_WORLD_IO);

        auto wld = inputIo->read(minecraft::common::conversion::io::options::presets::CommonReadOptions {
            conversion::io::options::fs::file::FileReaderOptions{
                strm
            },
            conversion::io::options::versioned::VersionedOptions {
                static_cast<int>(minecraft::java::versions::classic::Index::c0_30_CPE)
            }
        });

        if (!wld)
            return util::constructResult(wld);

        const minecraft::java::mcregion::world::McRegionWorldIo *outputIo = conversion::registry::WorldIORegistry::getInstance().getAs<const minecraft::java::mcregion::world::McRegionWorldIo>(minecraft::java::identifiers::MCREGION_WORLD_IO);

        auto res = outputIo->write(wld->get(), minecraft::common::conversion::io::options::presets::CommonFilesystemOptions {
            conversion::io::options::fs::FilesystemPathOptions { outputDirectory },
conversion::io::options::versioned::VersionedOptions { static_cast<int>(minecraft::java::versions::beta::Index::b1_7) }
        });

        return util::constructResult(wld, [&wld] { return std::format("{}: {}", (*wld)->toString(), (*wld)->getDefaultLevel()->getBlockBounds().toString()); });
    }
}
