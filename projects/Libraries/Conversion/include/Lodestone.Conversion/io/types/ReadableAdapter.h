//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_READABLEADAPTER_H
#define LODESTONE_READABLEADAPTER_H
#include <any>
#include <expected>

#include <memory>
#include <proxy/proxy.h>

#include <Lodestone.Common/safety/Safety.h>

namespace lodestone::conversion::io::types {
    class ReadableAdapter {
      public:
        constexpr virtual ~ReadableAdapter() = default;

        struct ReallyAny : pro::facade_builder::support_relocation<pro::constraint_level::nontrivial>::build {};

        virtual common::safety::Result<pro::proxy<ReallyAny>> baseRead(void *options) const = 0;
    };
} // namespace lodestone::conversion::io::types

#endif // LODESTONE_READABLEADAPTER_H
