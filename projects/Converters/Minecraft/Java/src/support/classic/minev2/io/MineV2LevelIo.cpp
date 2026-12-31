//
// Created by DexrnZacAttack on 10/16/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2LevelIo.h"

#include <algorithm>
#include <climits>
#include <vector>

#include <BinaryIO/stream/BinaryInputStream.h>
#include <BinaryIO/stream/BinaryOutputStream.h>
#include <Lodestone.Common/util/Math.h>
#include "Lodestone.Minecraft.Java/block/data/ClassicBlockData.h"

#include "Lodestone.Level/FiniteLevel.h"
#include "Lodestone.Level/chunk/ImmutableChunk.h"
#include "Lodestone.Minecraft.Java/LodestoneJava.h"

namespace lodestone::minecraft::java::classic::minev2 {

    lodestone::common::safety::Result<std::unique_ptr<level::Level>>
    MineV2LevelIo::read(const ReadOptions &options) const {
        bio::stream::BinaryInputStream bis(options.input);

        const int width = bis.readBE<uint16_t>();
        const int depth = bis.readBE<uint16_t>();
        const int height = bis.readBE<uint16_t>();

        const int chunksX = lodestone::common::util::math::ceilDiv(width, lodestone::common::constants::CHUNK_WIDTH);
        const int chunksZ = lodestone::common::util::math::ceilDiv(depth, lodestone::common::constants::CHUNK_DEPTH);

        auto l = std::make_unique<level::FiniteLevel>(level::types::Bounds2i{
            {0, 0},
            {std::max(0, chunksX - 1), std::max(0, chunksZ - 1)}
        });

        const size_t total = static_cast<size_t>(width) * depth * height;//total blocks
        const size_t totalSlice = static_cast<size_t>(width) * depth;//total blocks in slice
        if (total == 0) {
            return l;
        }

        std::vector<level::chunk::Chunk *> chunks(static_cast<size_t>(chunksX) * chunksZ);
        for (int cz = 0; cz < chunksZ; ++cz) {
            for (int cx = 0; cx < chunksX; ++cx) {
                chunks[cz * chunksX + cx] = l->getChunkCreate(cx, cz, height);//allocate chunks for whole level size
            }
        }

        const auto pipeline = LodestoneJava::getInstance()->getBlockPipeline().createScoped(options.version);

        const std::vector<uint8_t> blocks = bis.readOfSizeVec(total);
        std::vector<int16_t> heightmap(totalSlice, 0);

        size_t idx = 0;
        for (int y = 0; y < height; ++y) {
            for (int z = 0; z < depth; ++z) {
                const int cz = z >> 4;
                const int lz = z & 15;

                level::chunk::Chunk *const *rc = &chunks[cz * chunksX];
                int16_t *rh = &heightmap[static_cast<size_t>(z) * width];

                for (int x = 0; x < width; ++x) {
                    const uint8_t bb = blocks[idx++];

#ifdef USE_RISKY_OPTIMIZATIONS
                    if (bb == 0)
                        continue;
#endif

                    level::block::instance::BlockInstance b =
                        pipeline->convertTo(java::block::data::ClassicBlockData(bb));

                    if (b.getBlock() != level::block::BlockRegistry::s_defaultBlock) {
                        rc[x >> 4]->setBlockRaw(std::move(b), x & 15, y, lz);
                        rh[x] = static_cast<int16_t>(y + 1);
                    }
                }
            }
        }

        for (int z = 0; z < depth; ++z) {
            const int cz = z >> 4;
            const int lz = z & 15;

            level::chunk::Chunk *const *rc = &chunks[cz * chunksX];
            const int16_t *rh = &heightmap[static_cast<size_t>(z) * width];

            for (int x = 0; x < width; ++x) {
                if (rh[x] != 0) {
                    rc[x >> 4]->setHeightAt(rh[x], x & 15, lz);
                }
            }
        }

        return l;
    }

    lodestone::common::safety::Status<> MineV2LevelIo::write(
        level::Level *l,
        const WriteOptions &options
    ) const {
        bio::stream::BinaryOutputStream bos(options.output);
        const auto pipeline = LodestoneJava::getInstance()->getBlockPipeline().createScoped(options.version);

        auto [min, max] = l->getBlockBounds();

        const int w = max.x - min.x + 1;
        const int h = max.y - min.y;
        const int d = max.z - min.z + 1;

        bos.writeBE<uint16_t>(w);
        bos.writeBE<uint16_t>(d);
        bos.writeBE<uint16_t>(h);

        const level::chunk::Chunk *const emptyChunk = level::chunk::ImmutableChunk::getInstance();

        std::vector<uint8_t> rb(static_cast<size_t>(w) * d);

        for (int y = 0; y < h; ++y) {
            size_t idx = 0;
            for (int z = 0; z < d; ++z) {
                const int worldZ = z + min.z;
                const int cz = level::coords::ChunkCoordinates::blockToChunkCoord(worldZ);
                const int lz = level::coords::ChunkCoordinates::blockToLocalChunkZ(worldZ);

                int lcx = INT_MIN;
                const level::chunk::Chunk *chunk = emptyChunk;

                for (int x = 0; x < w; ++x) {
                    const int gx = x + min.x;

                    const int cx = level::coords::ChunkCoordinates::blockToChunkCoord(gx);
                    if (cx != lcx) {
                        lcx = cx;
                        const auto *f = l->getChunk(cx, cz);
                        chunk = f ? f : emptyChunk;
                    }

                    const level::block::instance::BlockInstance &b =
                        chunk->getBlock(level::coords::ChunkCoordinates::blockToLocalChunkX(gx), y + min.y, lz);

                    uint8_t v = 0;
                    if (b.getBlock() != level::block::BlockRegistry::s_defaultBlock) {
                        if (const auto data = pipeline->convertFrom(b)) {
                            v = data->as<java::block::data::ClassicBlockData>()->getId();
                        }
                    }

                    rb[idx++] = v;
                }
            }

            options.output.write(reinterpret_cast<const char *>(rb.data()), static_cast<std::streamsize>(rb.size()));
        }

        return {};
    }
} // namespace lodestone::minecraft::java::classic::minev2