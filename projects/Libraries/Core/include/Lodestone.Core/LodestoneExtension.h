//
// Created by DexrnZacAttack on 11/19/25 using zPc-i2.
//
#ifndef LODESTONE_LODESTONEEXTENSION_H
#define LODESTONE_LODESTONEEXTENSION_H

#include <Lodestone.Common/registry/Identifier.h>
#include <semver.hpp>

namespace lodestone::core {
    class LodestoneExtension {
      public:
        virtual ~LodestoneExtension() = default;

        // CHANGING VTABLE ORDER MAY BREAK OLDER LIBRARY BUILDS.
        virtual constexpr common::registry::Identifier getIdentifier() const = 0;
        virtual constexpr semver::version<> getVersion() const = 0;

        virtual void initialize() = 0;
    };
} // namespace lodestone::core

#endif // LODESTONE_LODESTONEEXTENSION_H
