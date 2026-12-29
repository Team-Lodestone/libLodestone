//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_OPTIONPRESETS_H
#define LODESTONE_OPTIONPRESETS_H
#include <Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h>
#include <Lodestone.Conversion/io/options/fs/file/FileReaderOptions.h>
#include <Lodestone.Conversion/io/options/fs/file/FileWriterOptions.h>
#include "Lodestone.Minecraft.Common/conversion/io/options/ChunkOptions.h"
#include "Lodestone.Minecraft.Common/conversion/io/options/NbtOutputOptions.h"
#include "Lodestone.Minecraft.Common/conversion/io/options/NbtReaderOptions.h"

#include <Lodestone.Conversion/io/options/OptionsBuilder.h>
#include <Lodestone.Conversion/io/options/versioned/VersionedOptions.h>

namespace lodestone::minecraft::common::conversion::io::options {
    using lodestone::conversion::io::options::OptionsBuilder;

    namespace presets {
        // I/O
        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonReadOptions = OptionsBuilder<
            lodestone::conversion::io::options::fs::file::FileReaderOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonWriteOptions = OptionsBuilder<
            lodestone::conversion::io::options::fs::file::FileWriterOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        // FS
        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonFilesystemOptions = OptionsBuilder<
            lodestone::conversion::io::options::fs::FilesystemPathOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        // NBT
        template <typename TVersion>
    requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonNbtReadOptions = OptionsBuilder<
            NbtReaderOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonNbtFilesystemReadOptions = OptionsBuilder<
            NbtReaderOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>,
            lodestone::conversion::io::options::fs::FilesystemPathOptions
        >;

        template <typename WO>
        requires std::is_base_of_v<lodestone::conversion::io::options::IOptions, WO>
        using NbtOutputWriteOptions = OptionsBuilder<
            WO,
            NbtOutputOptions
        >;

        // Chunk
        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonChunkOptions = OptionsBuilder<
            ChunkOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonChunkWriteOptions = OptionsBuilder<
            ChunkOptions,
            lodestone::conversion::io::options::fs::file::FileWriterOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonChunkReadOptions = OptionsBuilder<
            ChunkOptions,
            lodestone::conversion::io::options::fs::file::FileReaderOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>
        >;

        // Player
        template <typename TVersion>
        requires std::three_way_comparable<std::remove_cvref_t<TVersion>>
        using CommonPlayerReadOptions = OptionsBuilder<
            lodestone::conversion::io::options::fs::file::FileReaderOptions,
            lodestone::conversion::io::options::versioned::VersionedOptions<TVersion>,
            lodestone::conversion::io::options::fs::FilesystemPathOptions
        >;
    }
}

#endif // LODESTONE_OPTIONPRESETS_H
