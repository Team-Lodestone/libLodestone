//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_VERSIONEDREADFOLDEROPTIONS_H
#define LODESTONE_VERSIONEDREADFOLDEROPTIONS_H
#include "Lodestone.Conversion/io/options/OptionsBuilder.h"

#include <type_traits>
#include <utility>

namespace lodestone::conversion::io::options::versioned {
    template <typename T>
        requires std::three_way_comparable<std::remove_cvref_t<T>>
    struct VersionedOptions : IOptions {
        T version;

        explicit(false) VersionedOptions(T version) : version(std::move(version)) {}
    };
} // namespace lodestone::conversion::io::options::versioned

#endif // LODESTONE_VERSIONEDREADFOLDEROPTIONS_H
