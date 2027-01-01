//
// Created by zach on 12/20/26.
//

#ifndef LODESTONE_CONVERSIONTESTS_H
#define LODESTONE_CONVERSIONTESTS_H

#include "Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h"
#include "Lodestone.Conversion/io/options/fs/file/FileReaderOptions.h"
#include "Lodestone.Conversion/io/options/fs/file/FileWriterOptions.h"
#include "Lodestone.Conversion/io/options/versioned/VersionedOptions.h"
#include "Lodestone.Conversion/registry/Registries.h"
#include "Lodestone.Tests/LodestoneTests.h"
#include "Lodestone.Tests/util/util.h"
#include <Lodestone.Level/world/World.h>
#include <Lodestone.Minecraft.Java/versioning/History.h>
#include <Lodestone.Visualizer/Visualizer.h>
#include <libnbt++/io/izlibstream.h>

#include <TestFramework/test/suite/ITestSuite.h>
#include <filesystem>

namespace lodestone::tests::tests {
    class ConversionTests final : public tfw::test::suite::TestSuite {
      public:
        ConversionTests();

        // HELPERS
        template <const common::registry::Identifier &Identifier, typename TIo, typename TOptions = conversion::io::options::OptionsBuilder<>>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TIo>>
        static common::safety::Result<std::unique_ptr<level::world::World>> readWorld(const minecraft::java::Version &version, const std::filesystem::path &p,
                                                                                      const TOptions &opts = {}) {
            const auto path = util::pathForVersion(INPUT_FOLDER, version, p);
            if (!std::filesystem::exists(path))
                return common::safety::fail(std::errc::no_such_file_or_directory);

            std::filesystem::path in = path;
            if (path.extension() == ".zip") { // TODO better way
                in = std::filesystem::temp_directory_path() / path.stem();
                std::filesystem::remove_all(in);
                util::extractAll(path, in);
            }

            const auto *io = conversion::registry::WorldIORegistry::getInstance().getAs<const TIo>(Identifier);
            // clang-format off
            return io->read(opts.withIfNotPresent(
                conversion::io::options::fs::FilesystemPathOptions { in },
                conversion::io::options::versioned::VersionedOptions { version }
            ));
            // clang-format on
        }

        template <const common::registry::Identifier &Identifier, typename TIo, typename TOptions = conversion::io::options::OptionsBuilder<>>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TIo>>
        static common::safety::Status<> writeWorld(level::world::World *world, const minecraft::java::Version &version, const std::filesystem::path &p, const TOptions &opts = {}) {
            const auto out = util::pathForVersion(OUTPUT_FOLDER, version, p);

            std::error_code ec;
            std::filesystem::create_directories(out, ec);

            // clang-format off
            if (ec) return common::safety::fail(ec);
            // clang-format on

            const auto *io = conversion::registry::WorldIORegistry::getInstance().getAs<const TIo>(Identifier);
            // clang-format off
            return io->write(world, opts.withIfNotPresent(
                conversion::io::options::fs::FilesystemPathOptions { out },
                conversion::io::options::versioned::VersionedOptions { version }
            ));
            // clang-format on
        }

        template <const common::registry::Identifier &Identifier, typename TIo, typename TOptions = conversion::io::options::OptionsBuilder<>>
            requires std::is_base_of_v<conversion::io::interfaces::ILevelIO, std::remove_cvref_t<TIo>>
        static common::safety::Result<std::unique_ptr<level::Level>> readLevel(const minecraft::java::Version &version, const std::filesystem::path &p, bool compressed = true,
                                                                               const TOptions &opts = {}) {
            const auto file = util::pathForVersion(INPUT_FOLDER, version, p);
            if (!std::filesystem::exists(file))
                return common::safety::fail(std::errc::no_such_file_or_directory);

            std::ifstream strm(file, std::ios::binary);
            const auto *io = conversion::registry::LevelIORegistry::getInstance().getAs<const TIo>(Identifier);

            if (compressed) {
                zlib::izlibstream zstrm(strm);
                // clang-format off
                return io->read(opts.withIfNotPresent(
                        conversion::io::options::fs::file::FileReaderOptions { zstrm },
                        conversion::io::options::versioned::VersionedOptions { version }
                ));
                // clang-format on
            }

            // clang-format off
            return io->read(opts.withIfNotPresent(
                conversion::io::options::fs::file::FileReaderOptions { strm },
                conversion::io::options::versioned::VersionedOptions { version }
            ));
            // clang-format on
        }

        template <const common::registry::Identifier &Identifier, typename TIo, typename TOptions = conversion::io::options::OptionsBuilder<>>
            requires std::is_base_of_v<conversion::io::interfaces::ILevelIO, std::remove_cvref_t<TIo>>
        static common::safety::Status<> writeLevel(level::Level *level, const minecraft::java::Version &version, const std::filesystem::path &p, const TOptions &opts = {}) {
            const auto file = util::pathForVersion(OUTPUT_FOLDER, version, p);
            if (const auto parent = file.parent_path(); !parent.empty()) {
                std::error_code ec;
                std::filesystem::create_directories(parent, ec);
                // clang-format off
                if (ec) return common::safety::fail(ec);
                // clang-format on
            }

            std::ofstream strm(file, std::ios::binary);
            const auto *io = conversion::registry::LevelIORegistry::getInstance().getAs<const TIo>(Identifier);
            // clang-format off
            return io->write(level, opts.withIfNotPresent(
                conversion::io::options::fs::file::FileWriterOptions { strm },
                conversion::io::options::versioned::VersionedOptions { version }
            ));
            // clang-format on
        }

        // TODO I can make like FileOpenBehavior or whatever for these
        template <const common::registry::Identifier &Identifier, typename TIo, typename TOptions = conversion::io::options::OptionsBuilder<>>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TIo>>
        static common::safety::Result<std::unique_ptr<level::world::World>> readWorldFile(const minecraft::java::Version &version, const std::filesystem::path &p,
                                                                                          const bool compressed = false, const TOptions &opts = {}) {
            const auto file = util::pathForVersion(INPUT_FOLDER, version, p);
            if (!std::filesystem::exists(file))
                return common::safety::fail(std::errc::no_such_file_or_directory);

            std::ifstream strm(file, std::ios::binary);
            const auto *io = conversion::registry::WorldIORegistry::getInstance().getAs<const TIo>(Identifier);

            if (compressed) {
                zlib::izlibstream zstrm(strm);
                // clang-format off
                return io->read(opts.withIfNotPresent(
                    conversion::io::options::fs::file::FileReaderOptions { zstrm },
                    conversion::io::options::versioned::VersionedOptions { version }
                ));
                // clang-format on
            }

            // clang-format off
            return io->read(opts.withIfNotPresent(
                conversion::io::options::fs::file::FileReaderOptions { strm },
                conversion::io::options::versioned::VersionedOptions { version }
            ));
            // clang-format on
        }

        template <const common::registry::Identifier &Identifier, typename TIo>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TIo>>
        static tfw::test::result::TestResult readWorldFileTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &version,
                                                               const std::filesystem::path &p, const bool compressed = false) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, version, p) << std::endl;
            const auto wld = readWorldFile<Identifier, TIo>(version, p, compressed);
            return util::constructResult(wld);
        }

        template <const common::registry::Identifier &InputIdentifier, typename TInputIo, const common::registry::Identifier &OutputIdentifier, typename TOutputIo>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TInputIo>> &&
                     std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TOutputIo>>
        static tfw::test::result::TestResult convertWorldFileTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &inputVersion,
                                                                  const minecraft::java::Version &outputVersion, const std::filesystem::path &inputPath,
                                                                  const std::filesystem::path &outputPath, const bool compressed = false) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, inputVersion, inputPath)
                   << " -> Output: " << util::pathForVersion(OUTPUT_FOLDER, outputVersion, outputPath) << std::endl;

            const auto wld = readWorldFile<InputIdentifier, TInputIo>(inputVersion, inputPath, compressed);
            if (!wld)
                return util::constructResult(wld);

            const auto res = writeWorld<OutputIdentifier, TOutputIo>(wld->get(), outputVersion, outputPath);
            return util::constructResult(res, [&wld] { return (*wld)->toString(); });
        }

        template <const common::registry::Identifier &Identifier, typename TIo>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TIo>>
        static tfw::test::result::TestResult readWorldTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &version,
                                                           const std::filesystem::path &p) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, version, p) << std::endl;
            const auto wld = readWorld<Identifier, TIo>(version, p);
            return util::constructResult(wld);
        }

        template <const common::registry::Identifier &Identifier, typename TIo>
        static tfw::test::result::TestResult readLevelTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &version,
                                                           const std::filesystem::path &p, const bool compressed = true) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, version, p) << std::endl;
            const auto lvl = readLevel<Identifier, TIo>(version, p, compressed);
            return util::constructResult(lvl);
        }

        template <const common::registry::Identifier &InputIdentifier, typename TInputIo, const common::registry::Identifier &OutputIdentifier, typename TOutputIo>
            requires std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TInputIo>> &&
                     std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TOutputIo>>
        static tfw::test::result::TestResult convertWorldTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &inputVersion,
                                                              const minecraft::java::Version &outputVersion, const std::filesystem::path &inputPath,
                                                              const std::filesystem::path &outputPath) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, inputVersion, inputPath)
                   << " -> Output: " << util::pathForVersion(OUTPUT_FOLDER, outputVersion, outputPath) << std::endl;

            const auto wld = readWorld<InputIdentifier, TInputIo>(inputVersion, inputPath);
            if (!wld)
                return util::constructResult(wld);

            const auto res = writeWorld<OutputIdentifier, TOutputIo>(wld->get(), outputVersion, outputPath);
            return util::constructResult(res, [&wld] { return (*wld)->toString(); });
        }

        template <const common::registry::Identifier &InputIdentifier, typename TInputIo, const common::registry::Identifier &OutputIdentifier, typename TOutputIo>
            requires std::is_base_of_v<conversion::io::interfaces::ILevelIO, std::remove_cvref_t<TInputIo>> &&
                     std::is_base_of_v<conversion::io::interfaces::ILevelIO, std::remove_cvref_t<TOutputIo>>
        static tfw::test::result::TestResult convertLevelTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &inputVersion,
                                                              const minecraft::java::Version &outputVersion, const std::filesystem::path &inputPath,
                                                              const std::filesystem::path &outputPath, const bool compressed = true) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, inputVersion, inputPath)
                   << " -> Output: " << util::pathForVersion(OUTPUT_FOLDER, outputVersion, outputPath) << std::endl;

            const auto lvl = readLevel<InputIdentifier, TInputIo>(inputVersion, inputPath, compressed);
            if (!lvl)
                return util::constructResult(lvl);

            const auto res = writeLevel<OutputIdentifier, TOutputIo>(lvl->get(), outputVersion, outputPath);
            return util::constructResult(res, [&lvl] { return (*lvl)->toString(); });
        }

        template <const common::registry::Identifier &InputIdentifier, typename TInputIo, const common::registry::Identifier &OutputIdentifier, typename TOutputIo>
            requires std::is_base_of_v<conversion::io::interfaces::ILevelIO, std::remove_cvref_t<TInputIo>> &&
                     std::is_base_of_v<conversion::io::interfaces::IWorldIO, std::remove_cvref_t<TOutputIo>>
        static tfw::test::result::TestResult convertLevelToWorldTest(tfw::test::logging::loggers::ITestLogger &logger, const minecraft::java::Version &inputVersion,
                                                                     const minecraft::java::Version &outputVersion, const std::filesystem::path &inputPath,
                                                                     const std::filesystem::path &outputPath, const bool compressed = true) {
            logger << "Input: " << util::pathForVersion(INPUT_FOLDER, inputVersion, inputPath)
                   << " -> Output: " << util::pathForVersion(OUTPUT_FOLDER, outputVersion, outputPath) << std::endl;

            auto lvl = readLevel<InputIdentifier, TInputIo>(inputVersion, inputPath, compressed);
            if (!lvl)
                return util::constructResult(lvl);

            auto wld = std::make_unique<level::world::World>();
            wld->addLevel(level::world::World::LevelIdentifiers::PRIMARY, std::move(*lvl));

            const auto res = writeWorld<OutputIdentifier, TOutputIo>(wld.get(), outputVersion, outputPath);
            return util::constructResult(res, [&wld] { return wld->toString(); });
        }
    };
} // namespace lodestone::tests::tests

#endif // LODESTONE_CONVERSIONTESTS_H
