//
// Created by DexrnZacAttack on 11/9/25 using zPc-i2.
//
#ifndef LODESTONE_CHUNKCONTAINER_H
#define LODESTONE_CHUNKCONTAINER_H
#include <iostream>
#include <memory>

#include <Lodestone.Common/util/Logging.h>
#include "Lodestone.Level/chunk/Chunk.h"
#include "Lodestone.Level/types/Bounds3.h"
#include "Lodestone.Level/types/Vec2.h"

namespace lodestone::level::chunk {
    /** Holds chunks */
    class LODESTONE_API ChunkContainer
        : public lodestone::common::string::StringSerializable {
      public:
        ~ChunkContainer() override = default;
        ChunkContainer() = default;
        ChunkContainer(ChunkContainer &&) = default;
        ChunkContainer &operator=(ChunkContainer &&) = default;

        std::string toString() const override {
            return std::format("ChunkContainer[chunks={}, bounds={}]", m_chunks.size(), getChunkBounds().toString());
        };

        virtual bool isChunkInBounds(const coords::ChunkCoordinates &coords) = 0;

        /** Returns true if chunk at coords exist
         *
         * @param coords The coordinates you want to check for a chunk
         * @returns @c true if a chunk at given coords exist
         */
        bool hasChunk(const coords::ChunkCoordinates &coords) const;

        /** Returns true if chunk at coords exist
         *
         * @param x The X coordinate you want to check for a chunk
         * @param z The Z coordinate you want to check for a chunk
         * @returns @c true if a chunk at given coords exist
         */
        bool hasChunk(const int x, const int z) const {
            return hasChunk({x, z});
        };

        /** Creates a chunk at the given coordinates with the given height
         *
         * @param coords The coordinates you want to create a chunk at
         * @param height The height you'd like to make the new chunk
         * @returns The new chunk
         */
        Chunk *createChunk(const coords::ChunkCoordinates &coords, int height = 256);

        /** Creates a chunk at the given coordinates with the given height
         *
         * @param x The x coordinate you want to create a chunk at
         * @param z The z coordinate you want to create a chunk at
         * @param height The height you'd like to make the new chunk
         * @returns The new chunk
         */
        Chunk *createChunk(const int x, const int z, const int height = 256) {
            return createChunk({x, z}, height);
        };

        void addChunk(std::unique_ptr<Chunk> chunk);

        void addChunk(const coords::ChunkCoordinates &coords, std::unique_ptr<Chunk> chunk);

        void addChunk(const int x, const int z, std::unique_ptr<Chunk> chunk) {
            addChunk({x, z}, std::move(chunk));
        }

        Chunk *getChunk(const coords::ChunkCoordinates &coords);

        Chunk *getChunk(const int x, const int z) { return getChunk({x, z}); };

        Chunk *getChunkFromBlockCoords(const signed_size_t blockX, const signed_size_t blockZ) {
            return getChunk(coords::ChunkCoordinates::fromBlockCoordinates(blockX, blockZ));
        };

        Chunk *getChunkCreate(const coords::ChunkCoordinates &coords, int height = 256);

        Chunk *getChunkCreate(const int x, const int z, const int height = 256) {
            return getChunkCreate({x, z}, height);
        };

        Chunk *getChunkFromBlockCoordsCreate(const int blockX, const int blockZ, const int height = 256) {
            return getChunkCreate(coords::ChunkCoordinates::fromBlockCoordinates(blockX, blockZ), height);
        };

        const Chunk *getChunk(const coords::ChunkCoordinates &coords) const;

        const Chunk *getChunk(const int x, const int z) const {
            return getChunk({x, z});
        };

        const Chunk *getChunkFromBlockCoords(const signed_size_t blockX, const signed_size_t blockZ) const {
            return getChunk(coords::ChunkCoordinates::fromBlockCoordinates(blockX, blockZ));
        };

        std::unique_ptr<Chunk> detachChunk(const coords::ChunkCoordinates &coords,
                                           bool shouldInvalidateCoords = true);

        std::unique_ptr<Chunk>
        detachChunk(const int x, const int z,
                    const bool shouldInvalidateCoords = true) {
            return detachChunk({x, z}, shouldInvalidateCoords);
        };

        void removeChunk(const coords::ChunkCoordinates &coords);

        void removeChunk(const int x, const int z) { removeChunk({x, z}); };

        void merge(const std::unique_ptr<ChunkContainer> &rhs);

        map_t<coords::ChunkCoordinates, std::unique_ptr<Chunk>> &getChunks() {
            return m_chunks;
        }

        const map_t<coords::ChunkCoordinates, std::unique_ptr<Chunk>> &getChunks() const {
            return m_chunks;
        }

        // todo replace with inbuilt bounds that gets updated
        types::Bounds3i getChunkBounds() const;

        ChunkContainer(const ChunkContainer &) = delete;
        ChunkContainer &operator=(const ChunkContainer &) = delete;

      protected:
        map_t<coords::ChunkCoordinates, std::unique_ptr<Chunk>> m_chunks;
    };
} // namespace lodestone::level::chunk

#endif // LODESTONE_CHUNKCONTAINER_H