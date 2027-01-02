//
// Created by zero on 11/27/26.
//

#include "Lodestone.Minecraft.Java/io/JavaIODelegate.h"

#include <Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h>
#include <Lodestone.Conversion/io/options/versioned/VersionedOptions.h>
#include <Lodestone.Minecraft.Common/conversion/io/options/OptionPresets.h>

#include "Lodestone.Minecraft.Java/io/JavaIOVersionResolver.h"
#include <Lodestone.Core/version/VersionRegistry.h>

// TODO: Make these detect version and return false if unsupported.
bool lodestone::minecraft::java::io::JavaIODelegate::canReadWorld(const std::filesystem::path &path) { return std::filesystem::is_directory(path); }

bool lodestone::minecraft::java::io::JavaIODelegate::canReadLevel(const std::filesystem::path &path) { return std::filesystem::is_regular_file(path); }

lodestone::common::safety::Result<std::unique_ptr<lodestone::level::world::World>>
lodestone::minecraft::java::io::JavaIODelegate::readWorld(const conversion::io::options::fs::FilesystemPathOptions &filesystem, const std::string_view &version) const {
    const auto &worldVersion = *getVersion(version);

    const auto &worldIo = resolveWorldIo(worldVersion);

    const options::JavaReadOptions readOptions = {
        .path = filesystem.path,
        .version = worldVersion,
    };

    if (!worldIo || !worldIo->read)
        throw std::runtime_error("No readable world format for version");

    return worldIo->read(readOptions);
}

lodestone::common::safety::Status<> lodestone::minecraft::java::io::JavaIODelegate::writeWorld(const conversion::io::options::fs::FilesystemPathOptions &filesystem,
                                                                                               const std::string_view &version,
                                                                                               const std::unique_ptr<level::world::World> &world) const {
    const auto &worldVersion = *getVersion(version);

    const auto &worldIo = resolveWorldIo(worldVersion);

    const options::JavaWriteOptions writeOptions = {
        .path = filesystem.path,
        .version = worldVersion,
    };

    if (!worldIo || !worldIo->read)
        throw std::runtime_error("No readable world format for version");

    return worldIo->write(writeOptions, *world);
}

lodestone::common::safety::Result<std::unique_ptr<lodestone::level::Level>>
lodestone::minecraft::java::io::JavaIODelegate::readLevel(const conversion::io::options::fs::FilesystemPathOptions &filesystem, const std::string_view &version) const {
    const auto &levelVersion = *getVersion(version);

    const auto &levelIo = resolveLevelIo(levelVersion);

    const options::JavaReadOptions readOptions = {
        .path = filesystem.path,
        .version = levelVersion,
    };

    if (!levelIo || !levelIo->read)
        throw std::runtime_error("No readable world format for version");

    return levelIo->read(readOptions);
}

lodestone::common::safety::Status<> lodestone::minecraft::java::io::JavaIODelegate::writeLevel(const conversion::io::options::fs::FilesystemPathOptions &filesystem,
                                                                                               const std::string_view &version, const std::unique_ptr<level::Level> &level) const {
    const auto &levelVersion = *getVersion(version);

    const auto &levelIo = resolveLevelIo(levelVersion);

    const options::JavaWriteOptions writeOptions = {
        .path = filesystem.path,
        .version = levelVersion,
    };

    if (!levelIo || !levelIo->read)
        throw std::runtime_error("No readable world format for version");

    return levelIo->write(writeOptions, *level);
}

lodestone::conversion::io::interfaces::SaveType lodestone::minecraft::java::io::JavaIODelegate::getSaveType(const std::string_view &version) const {
    const auto &versionIo = *getVersion(version);

    const auto &levelIo = resolveLevelIo(versionIo);

    if (const auto &worldIo = resolveWorldIo(versionIo); !worldIo) {
        return levelIo->type;
    } else {
        return worldIo->type;
    }
}

const lodestone::minecraft::java::Version *lodestone::minecraft::java::io::JavaIODelegate::getVersion(const std::string_view namespacedId) {
    const auto separator = namespacedId.find(':');

    if (separator == std::string_view::npos || separator == namespacedId.size() - 1) {
        LODESTONE_ERROR("Invalid version ID: " + std::string(namespacedId));
        return nullptr;
    }

    const auto versionName = std::string(namespacedId.substr(separator + 1));

    const auto *version = lodestone::minecraft::java::versions::byId(versionName);

    if (!version) {
        LODESTONE_ERROR("Unknown Java version: " + versionName);
        return nullptr;
    }

    return version;
}