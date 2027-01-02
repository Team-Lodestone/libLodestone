//
// Created by DexrnZacAttack on 2/15/26 using zPc-i2.
//
#ifndef LODESTONE_SINGLETONREGISTRY_H
#define LODESTONE_SINGLETONREGISTRY_H
#include "Lodestone.Conversion/registry/SimpleRegistry.h"
#include <Lodestone.Common/registry/Identifier.h>

namespace lodestone::conversion::registry {
    template <const common::registry::Identifier *Identifier, typename Type, typename Stored = std::unique_ptr<const Type>>
    class LODESTONE_API SingletonRegistry : public SimpleRegistry<Identifier, Type, Stored> {
      public:
        static LODESTONE_API SingletonRegistry &getInstance();

        SingletonRegistry(const SingletonRegistry &) = delete;
        SingletonRegistry &operator=(const SingletonRegistry &) = delete;
        SingletonRegistry(SingletonRegistry &&) = delete;
        SingletonRegistry &operator=(SingletonRegistry &&) = delete;

      protected:
        SingletonRegistry() = default;
        ~SingletonRegistry() = default;
    };
} // namespace lodestone::conversion::registry

#endif // LODESTONE_SINGLETONREGISTRY_H