//
// Created by zero on 6/4/26.
//

#include "Lodestone.Tests/tests/conversion/PreClassicTests.h"

#include <TestFramework/TestFramework.h>
#include <filesystem>

#include <libnbt++/io/izlibstream.h>
#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Java/Identifiers.h>
#include <Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h>

#include <Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h>
#include "Lodestone.Tests/util.h"

namespace lodestone::tests::test {
    void PreClassicTests::registerMethods(tfw::test::ITestRegistrar &reg) {
        reg.addTest<READ_PRECLASSIC_WORLD_ZERO, readPreclassicWorldZero>("Read Preclassic World (Zero)");
    }

    tfw::test::result::TestResult PreClassicTests::readPreclassicWorldZero(tfw::test::logging::loggers::ITestLogger &logger) {
        const std::string name = "PreclassicWorldZero.dat";
        const std::filesystem::path inputFile = util::INPUT_FOLDER / "preclassic" / "rd-132211" / "worlds" / name;

        if (!std::filesystem::exists(inputFile)) {
            throw std::runtime_error("Input file does not exist: " + std::string(inputFile));
        }

        logger << inputFile << std::endl;

        std::ifstream strm(inputFile, std::ios::binary);
        zlib::izlibstream zstrm(strm);

        const auto *inputIo = conversion::registry::LevelIORegistry::getInstance().getAs<const minecraft::java::classic::minev1::MineV1LevelIo>(minecraft::java::identifiers::MINEV1_LEVEL_IO);

        auto lvl = inputIo->read(minecraft::java::classic::minev1::MineV1LevelIo::ReadOptions {
            conversion::io::options::fs::file::FileReaderOptions{
                zstrm
            },
            conversion::io::options::versioned::VersionedOptions {
                static_cast<int>(minecraft::java::versions::pre_classic::Index::rd131655)
            }
        });

        return util::constructResult(lvl);
    }
}
