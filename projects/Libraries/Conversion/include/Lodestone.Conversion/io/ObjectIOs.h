//
// Created by DexrnZacAttack on 2/15/26 using zPc-i2.
//
#ifndef LODESTONE_OBJECTIOS_H
#define LODESTONE_OBJECTIOS_H
#include "Lodestone.Conversion/io/AbstractObjectIo.h"
#include <Lodestone.Common/registry/Identifier.h>
#include <Lodestone.Common/util/Concepts.h>

#include "Lodestone.Conversion/io/interfaces/IChunkIo.h"
#include "Lodestone.Conversion/io/interfaces/ILevelIo.h"
#include "Lodestone.Conversion/io/interfaces/IPlayerIo.h"
#include "Lodestone.Conversion/io/interfaces/IWorldIo.h"

#include <Lodestone.Level/chunk/Chunk.h>
#include <Lodestone.Level/world/World.h>

namespace lodestone::conversion::io {
    template <const common::registry::Identifier *I, typename RO = void, typename WO = void, typename WR = void>
        requires lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, RO> &&
                     lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, WO>
    class PlayerIO : public interfaces::IPlayerIO, public AbstractObjectIO<I, std::unique_ptr<level::entity::Player>, level::entity::Player *, RO, WO, WR> {};

    template <const common::registry::Identifier *I, typename RO = void, typename WO = void, typename WR = void>
        requires lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, RO> &&
                     lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, WO>
    class LevelIO : public interfaces::ILevelIO, public AbstractObjectIO<I, std::unique_ptr<level::Level>, level::Level *, RO, WO, WR> {};

    template <const common::registry::Identifier *I, typename RO = void, typename WO = void, typename WR = void>
        requires lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, RO> &&
                     lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, WO>
    class WorldIO : public interfaces::IWorldIO, public AbstractObjectIO<I, std::unique_ptr<level::world::World>, level::world::World *, RO, WO, WR> {};

    template <const common::registry::Identifier *I, typename RO = void, typename WO = void, typename WR = void>
        requires lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, RO> &&
                     lodestone::common::util::concepts::void_or_derived_from_v<options::IOptions, WO>
    class ChunkIO : public interfaces::IChunkIO, public AbstractObjectIO<I, std::unique_ptr<level::chunk::Chunk>, level::chunk::Chunk *, RO, WO, WR> {};
} // namespace lodestone::conversion::io

#endif // LODESTONE_OBJECTIOS_H