//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/suites/conversion/IndevTests.h"

#include "Lodestone.Tests/LodestoneTests.h"

#include <Lodestone.Conversion/registry/Registries.h>

#include <Lodestone.Minecraft.Java/support/indev/io/McLevelLevelIo.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>
#include <TestFramework/TestFramework.h>
#include <filesystem>

#include <Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h>

#include <Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h>

#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Visualizer/Visualizer.h>
#include <libnbt++/io/izlibstream.h>

namespace lodestone::tests::test {
    IndevTests::IndevTests() : tfw::test::suite::TestSuite("IndevTests") {
        addTest<READ_INDEV_HUGE_FLOATING, readHugeFloatingWorld>("Read Indev Huge Floating World (Zero)");
        addTest<WRITE_CLASSIC_WORLD_ZERO, writeClassicWorldZero>("Write Classic World (Zero)");
    }

    tfw::test::result::TestResult IndevTests::readHugeFloatingWorld(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name = "huge_floating";
        const std::filesystem::path inputFile = util::pathForVersion(INPUT_FOLDER, minecraft::java::versions::indev::in20100223, "worlds/" + name + ".mclevel");
        logger << inputFile << std::endl;

        std::ifstream strm(inputFile, std::ios::binary);
        zlib::izlibstream zstrm(strm);

        const auto *inputIo =
            conversion::registry::LevelIORegistry::getInstance().getAs<const minecraft::java::support::indev::io::McLevelLevelIo>(minecraft::java::identifiers::MCLEVEL_LEVEL_IO);

        auto lvl = inputIo->read(minecraft::common::conversion::io::options::presets::CommonReadOptions{
            conversion::io::options::fs::file::FileReaderOptions{zstrm}, conversion::io::options::versioned::VersionedOptions{minecraft::java::versions::indev::in20100223}});

        if (!lvl)
            return util::constructResult(lvl);

        auto wld = new level::world::World();
        wld->addLevel(level::world::World::LevelIdentifiers::PRIMARY, std::move(*lvl));

        const conversion::registry::WorldIORegistry &r = conversion::registry::WorldIORegistry::getInstance();

        const auto io = r.getAs<const minecraft::java::support::mcregion::io::McRegionWorldIo>(minecraft::java::identifiers::MCREGION_WORLD_IO);
        const std::filesystem::path outputFolder = util::pathForVersion(OUTPUT_FOLDER, minecraft::java::versions::indev::in20100219, "worlds/" + name);

        std::filesystem::create_directories(outputFolder);

        auto res = io->write(wld, minecraft::java::support::mcregion::io::McRegionWorldIo::WriteOptions{
                                      conversion::io::options::fs::FilesystemPathOptions{outputFolder},
                                      conversion::io::options::versioned::VersionedOptions{minecraft::java::versions::beta::b1_3}});
        if (!res)
            return util::constructResult(res);

        if (res.has_value()) {
            visualizer::Visualizer visualizer;
            visualizer.createMap(outputFolder, wld);
        }

        return tfw::test::result::TestResult(true, wld->toString());
    }

    tfw::test::result::TestResult IndevTests::writeClassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name = "ClassicWorldZero.dat";
        const std::filesystem::path inputFile = util::pathForVersion(INPUT_FOLDER, minecraft::java::versions::classic::c0_0_11a, "worlds/" + name);

        logger << "garbage" << std::endl;

        if (!std::filesystem::exists(inputFile)) {
            return tfw::test::result::TestResult(false, "Input file does not exist: " + std::string(inputFile));
        }

        logger << inputFile << std::endl;
        logger << "Reading..." << std::endl;

        std::ifstream strm(inputFile, std::ios::binary);

        logger << "Opening decompressor" << std::endl;
        zlib::izlibstream zstrm(strm);

        const auto *inputIo = conversion::registry::LevelIORegistry::getInstance().getAs<const minecraft::java::support::classic::minev1::io::MineV1LevelIo>(
            minecraft::java::identifiers::MINEV1_LEVEL_IO);

        logger << "Reading..." << std::endl;
        auto lvl = inputIo->read(minecraft::java::support::classic::minev1::io::MineV1LevelIo::ReadOptions{
            conversion::io::options::fs::file::FileReaderOptions{zstrm}, conversion::io::options::versioned::VersionedOptions{minecraft::java::versions::classic::c0_0_11a}});

        if (!lvl)
            return util::constructResult(lvl);

        const conversion::registry::LevelIORegistry &r = conversion::registry::LevelIORegistry::getInstance();

        const auto io = r.getAs<const minecraft::java::support::indev::io::McLevelLevelIo>(minecraft::java::identifiers::MCLEVEL_LEVEL_IO);
        const std::filesystem::path outputFolder = util::pathForVersion(OUTPUT_FOLDER, minecraft::java::versions::indev::in20100223, "worlds");

        std::filesystem::create_directories(outputFolder);

        logger << "Opening output..." << std::endl;
        std::ofstream ofstrm(outputFolder / name, std::ios::binary);

        logger << "Writing..." << std::endl;
        auto res = io->write(lvl->get(), minecraft::java::support::indev::io::McLevelLevelIo::WriteOptions{
                                             conversion::io::options::fs::file::FileWriterOptions{ofstrm},
                                             conversion::io::options::versioned::VersionedOptions{minecraft::java::versions::indev::in20100223}});

        logger << "Done!" << std::endl;

        if (!res)
            return util::constructResult(res);

        return tfw::test::result::TestResult(true, (*lvl)->toString());
    }
} // namespace lodestone::tests::test
