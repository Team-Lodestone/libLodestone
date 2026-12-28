//
// Created by zero on 11/27/26.
//

#ifndef LODESTONE_JAVA_IO_VERSION_RESOLVER_H
#define LODESTONE_JAVA_IO_VERSION_RESOLVER_H

#include <functional>
#include <memory>
#include <stdexcept>
#include <vector>
#include <filesystem>
#include <fstream>

#include <libnbt++/io/izlibstream.h>
#include <Lodestone.Level/world/World.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/conversion/alpha/AlphaWorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilWorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h"
#include "Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2LevelIo.h"
#include "Lodestone.Minecraft.Java/conversion/indev/McLevelLevelIo.h"
#include "Lodestone.Minecraft.Java/conversion/infdev/InfdevWorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionWorldIo.h"
#include "Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/versioning/Version.h"

namespace lodestone::minecraft::java::io {
    namespace options {
        struct JavaReadOptions {
            std::filesystem::path path;
            Version version;
        };

        struct JavaWriteOptions {
            std::filesystem::path path;
            Version version;
        };
    }

    struct VersionRange {
        Version first;
        Version last;

        [[nodiscard]]
        constexpr bool contains(const Version &version) const {
            return version >= first && version <= last;
        }
    };

    struct WorldIoDescriptor {
        const lodestone::common::registry::Identifier *identifier;

        std::vector<VersionRange> ranges;

        conversion::io::interfaces::SaveType type;

        std::function<
            lodestone::common::safety::Result<std::unique_ptr<level::world::World> >(
                const options::JavaReadOptions &
            )
        > read;

        std::function<lodestone::common::safety::Status<>(
            const options::JavaWriteOptions &,
            level::world::World &
        )> write;

        [[nodiscard]]
        bool supports(const Version version) const {
            for (const auto &range: ranges) {
                if (range.contains(version))
                    return true;
            }

            return false;
        }
    };

    struct LevelIoDescriptor {
        const lodestone::common::registry::Identifier *identifier;

        std::vector<VersionRange> ranges;

        conversion::io::interfaces::SaveType type;

        std::function<
            lodestone::common::safety::Result<std::unique_ptr<level::Level> >(
                const options::JavaReadOptions &
            )
        > read;

        std::function<lodestone::common::safety::Status<>(
            const options::JavaWriteOptions &,
            level::Level &
        )> write;

        [[nodiscard]]
        bool supports(const Version version) const {
            for (const auto &range: ranges) {
                if (range.contains(version))
                    return true;
            }

            return false;
        }
    };

    namespace WorldIOs {
        inline const std::vector<WorldIoDescriptor> DESCRIPTORS = {

            // Infdev 20100607 - 20100618
            {
                .identifier = &identifiers::ALPHA_WORLD_IO,
                .ranges = {
                    {.first = versions::infdev::inf20100607, .last = versions::infdev::inf20100618},
                    {.first = versions::infdev::inf20100625_1917, .last = versions::infdev::inf20100629}
                },
                .type = conversion::io::interfaces::SaveType::World,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const alpha::world::AlphaWorldIo>(
                                identifiers::ALPHA_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Infdev/Alpha WorldIO unavailable");

                    return io->read(
                        CommonFilesystemOptions{
                            conversion::io::options::fs::FilesystemPathOptions{
                                options.path
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },
                .write = [](const options::JavaWriteOptions &options, level::world::World &wld) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const alpha::world::AlphaWorldIo>(
                                identifiers::ALPHA_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Infdev/Alpha WorldIO unavailable");

                    return io->write(&wld,
                                     CommonFilesystemOptions{
                                         conversion::io::options::fs::FilesystemPathOptions{
                                             options.path
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            },

            // Infdev 20100624
            {
                .identifier = &identifiers::INF_624_WORLD_IO,
                .ranges = {
                    {.first = versions::infdev::inf20100624, .last = versions::infdev::inf20100624}
                },
                .type = conversion::io::interfaces::SaveType::World,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const infdev::world::InfdevWorldIo>(
                                identifiers::INF_624_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Infdev 20100624 WorldIO unavailable");

                    return io->read(
                        common::conversion::io::options::presets::CommonFilesystemOptions{
                            conversion::io::options::fs::FilesystemPathOptions{
                                options.path
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },
                .write = [](const options::JavaWriteOptions &options, level::world::World &wld) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const infdev::world::InfdevWorldIo>(
                                identifiers::INF_624_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Infdev 20100624 WorldIO unavailable");

                    return io->write(&wld,
                                     common::conversion::io::options::presets::CommonFilesystemOptions{
                                         conversion::io::options::fs::FilesystemPathOptions{
                                             options.path
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            },

            // Alpha
            {
                .identifier = &identifiers::ALPHA_WORLD_IO,
                .ranges = {
                    {.first = versions::alpha::a1_0_1, .last = versions::alpha::a1_2_0}
                },
                .type = conversion::io::interfaces::SaveType::World,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const alpha::world::AlphaWorldIo>(
                                identifiers::ALPHA_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Alpha WorldIO unavailable");

                    return io->read(
                        common::conversion::io::options::presets::CommonFilesystemOptions{
                            conversion::io::options::fs::FilesystemPathOptions{
                                options.path
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },

                .write = [](const options::JavaWriteOptions &options, level::world::World &wld) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const alpha::world::AlphaWorldIo>(
                                identifiers::ALPHA_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Alpha WorldIO unavailable");

                    return io->write(&wld,
                                     common::conversion::io::options::presets::CommonFilesystemOptions{
                                         conversion::io::options::fs::FilesystemPathOptions{
                                             options.path
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            },

            // McRegion
            {
                .identifier = &identifiers::MCREGION_WORLD_IO,
                .ranges = {
                    {.first = versions::beta::b1_3, .last = versions::release::r1_1}
                },
                .type = conversion::io::interfaces::SaveType::World,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const mcregion::world::McRegionWorldIo>(
                                identifiers::MCREGION_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("McRegion WorldIO unavailable");

                    return io->read(
                        common::conversion::io::options::presets::CommonFilesystemOptions{
                            conversion::io::options::fs::FilesystemPathOptions{
                                options.path
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },

                .write = [](const options::JavaWriteOptions &options, level::world::World &wld) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const mcregion::world::McRegionWorldIo>(
                                identifiers::MCREGION_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("McRegion WorldIO unavailable");

                    return io->write(&wld,
                                     common::conversion::io::options::presets::CommonFilesystemOptions{
                                         conversion::io::options::fs::FilesystemPathOptions{
                                             options.path
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            },
            // Anvil Jungle (r1.1+)
            {
                .identifier = &identifiers::ANVIL_JUNGLE_WORLD_IO,
                .ranges = {
                    {.first = versions::release::r1_1, .last = versions::release::r1_2_5}
                },
                .type = conversion::io::interfaces::SaveType::World,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const anvil::jungle::world::JungleAnvilWorldIo>(
                                identifiers::ANVIL_JUNGLE_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Anvil WorldIO unavailable");

                    return io->read(
                        common::conversion::io::options::presets::CommonFilesystemOptions{
                            conversion::io::options::fs::FilesystemPathOptions{
                                options.path
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },

                .write = [](const options::JavaWriteOptions &options, level::world::World &wld) {
                    const auto *io =
                            conversion::registry::WorldIORegistry::getInstance()
                            .getAs<const anvil::jungle::world::JungleAnvilWorldIo>(
                                identifiers::ANVIL_JUNGLE_WORLD_IO
                            );

                    if (!io)
                        throw std::runtime_error("Anvil WorldIO unavailable");

                    return io->write(&wld,
                                     CommonFilesystemOptions{
                                         conversion::io::options::fs::FilesystemPathOptions{
                                             options.path
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            }
        };

        [[nodiscard]]
        inline const WorldIoDescriptor *resolve(const Version &version) {
            for (const auto &descriptor: DESCRIPTORS) {
                if (descriptor.supports(version))
                    return &descriptor;
            }

            return nullptr;
        }
    }

    namespace LevelIOs {
        inline const std::vector<LevelIoDescriptor> DESCRIPTORS = {

            // Mine v1
            {
                .identifier = &identifiers::MINEV1_LEVEL_IO,
                .ranges = {
                    {.first = versions::pre_classic::rd132211, .last = versions::classic::c0_0_12a_03}
                },
                .type = conversion::io::interfaces::SaveType::Level,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::LevelIORegistry::getInstance()
                            .getAs<const classic::minev1::MineV1LevelIo>(
                                identifiers::MINEV1_LEVEL_IO
                            );

                    if (!io)
                        throw std::runtime_error("Mine V1 LevelIO unavailable");

                    std::ifstream strm(options.path, std::ios::binary);
                    zlib::izlibstream zstrm(strm);

                    return io->read(
                        common::conversion::io::options::presets::CommonReadOptions{
                            conversion::io::options::fs::file::FileReaderOptions{
                                zstrm
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },
                .write = [](const options::JavaWriteOptions &options, level::Level &level) {
                    const auto *io =
                            conversion::registry::LevelIORegistry::getInstance()
                            .getAs<const classic::minev1::MineV1LevelIo>(
                                identifiers::MINEV1_LEVEL_IO
                            );

                    std::ofstream os(options.path, std::ios::binary);
                    return io->write(&level, common::conversion::io::options::presets::CommonWriteOptions{
                                         conversion::io::options::fs::file::FileWriterOptions{
                                             os
                                         },
                                         conversion::io::options::versioned::VersionedOptions{
                                             static_cast<int>(options.version.ordinal)
                                         }
                                     });
                }
            },

            // Mine v2
            {
                .identifier = &identifiers::MINEV2_LEVEL_IO,
                .ranges = {
                    {.first = versions::classic::c0_0_13a, .last = versions::classic::c0_0_13a_03}
                },
                .type = conversion::io::interfaces::SaveType::Level,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::LevelIORegistry::getInstance()
                            .getAs<const classic::minev2::MineV2LevelIo>(
                                identifiers::MINEV2_LEVEL_IO
                            );

                    if (!io)
                        throw std::runtime_error("Mine V2 LevelIO unavailable");

                    std::ifstream strm(options.path, std::ios::binary);
                    zlib::izlibstream zstrm(strm);

                    return io->read(
                        CommonReadOptions{
                            conversion::io::options::fs::file::FileReaderOptions{
                                zstrm
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },
                .write = [](const options::JavaWriteOptions &options, level::Level &level)
                    -> lodestone::common::safety::Status<> {
                    throw std::runtime_error("Not implemented!");
                }
            },

            // Mine v3
            // TODO: Enable when Mine v3 support is finalized.
            /*
            {
                .identifier = &identifiers::MINEV3_LEVEL_IO,
                .ranges = {
                    {Version::c0_0_14a, Version::c0_30_CPE}
                }
            },
            */

            // Indev
            {
                .identifier = &identifiers::MCLEVEL_LEVEL_IO,
                .ranges = {
                    {.first = versions::indev::in20091223_1457, .last = versions::indev::in20100219}
                },
                .type = conversion::io::interfaces::SaveType::Level,

                .read = [](const options::JavaReadOptions &options) {
                    const auto *io =
                            conversion::registry::LevelIORegistry::getInstance()
                            .getAs<const indev::McLevelLevelIo>(
                                identifiers::MCLEVEL_LEVEL_IO
                            );

                    if (!io)
                        throw std::runtime_error("McLevel LevelIO unavailable");

                    std::ifstream strm(options.path, std::ios::binary);
                    zlib::izlibstream zstrm(strm);

                    return io->read(
                        CommonReadOptions{
                            conversion::io::options::fs::file::FileReaderOptions{
                                zstrm
                            },
                            conversion::io::options::versioned::VersionedOptions{
                                static_cast<int>(options.version.ordinal)
                            }
                        }
                    );
                },
                .write = [](const options::JavaWriteOptions &options,
                            level::Level &level)-> lodestone::common::safety::Status<> {
                    throw new std::runtime_error("McLevel LevelIO unavailable");
                }
            }
        };

        [[nodiscard]]
        inline const LevelIoDescriptor *resolve(const Version &version) {
            for (const auto &descriptor: DESCRIPTORS) {
                if (descriptor.supports(version))
                    return &descriptor;
            }

            return nullptr;
        }
    }

    [[nodiscard]]
    inline const WorldIoDescriptor *resolveWorldIo(const Version &version) {
        return WorldIOs::resolve(version);
    }

    [[nodiscard]]
    inline const LevelIoDescriptor *resolveLevelIo(const Version &version) {
        return LevelIOs::resolve(version);
    }
}

#endif // LODESTONE_JAVA_IO_VERSION_RESOLVER_H
