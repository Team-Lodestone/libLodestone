/** @file InfdevZoneIo.cpp
*
* @author Zero_DSRS_VX
* @date 3/29/26
*
* @device mac-8
*
* @copyright Copyright (c) 2026 Team Lodestone
* @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
*/
#include "Lodestone.Minecraft.Java/conversion/infdev/InfdevZoneIo.h"

#include <Lodestone.Level/chunk/ImmutableChunk.h>

#include <BinaryIO/container/FixedArray.h>
#include <BinaryIO/stream/BinaryInputStream.h>
#include <Lodestone.Conversion/Identifiers.h>
#include "Lodestone.Minecraft.Java/conversion/infdev/InfdevChunkIo.h"
#include "Lodestone.Minecraft.Java/infdev/InfdevZone.h"

#include <Lodestone.Conversion/registry/RegistryRelations.h>

#include <BinaryIO/stream/BinaryOutputStream.h>
#include "Lodestone.Minecraft.Java/infdev/InfdevChunk.h"

namespace lodestone::minecraft::java::infdev::zone {
    lodestone::common::safety::Result<std::unique_ptr<level::Level>> InfdevZoneIo::read(
        const CommonChunkReadOptions &options) const {
        auto bis = bio::stream::BinaryInputStream(options.input);

        auto zone = std::make_unique<InfdevZone>(options.coords);
        const InfdevChunkIO *chunkIo = this->getAsByRelation<const InfdevChunkIO, &
                                                                    conversion::identifiers::CHUNK_IO>();

        if (const uint32_t magic = bis.readBE<uint32_t>(); magic != EXPECTED_MAGIC) {
            throw std::runtime_error{std::format("Invalid magic value! Expected: {}, read: {}", EXPECTED_MAGIC, magic)};
        }

        if (const uint16_t version = bis.readBE<uint16_t>(); version != EXPECTED_VERSION) {
            throw std::runtime_error{std::format("Unexpected world version! Expected: {}, read: {}", EXPECTED_VERSION, version)};
        }

        // Read slot indices
        const uint16_t slotCount = bis.readBE<int16_t>();
        auto slots = bio::container::FixedArray<int16_t>(slotCount);
        for (int i = 0; i < slotCount; i++) {
            slots[i] = bis.readBE<int16_t>();
        }

        for (const int16_t slot : slots) {
            if (slot == 0)
                continue;

            // TODO: Make this less jank / not reliant on seek
            const uint64_t readPos = InfdevZone::getSlotOffset(slot);
            bis.seek(readPos);

            auto res = chunkIo->read(CommonReadOptions {
                                                                                                        conversion::io::options::fs::file::FileReaderOptions {
                                                                                                            options.input,
                                                                                                        },
                                                                                                        conversion::io::options::versioned::VersionedOptions {
                                                                                                            options.version
                                                                                                        }
                                                                                                    });
            if (!res) {
                continue;//TODO we need to glob up errors
            }

            auto c = lodestone::common::util::casts::static_unique_pointer_cast<chunk::InfdevChunk>(std::move(*res));
            if (c != nullptr) {
                zone->addChunk(std::move(c));
            } else {
                throw std::runtime_error{"Failed to read chunk from InfdevZoneIo"};
            }
        }

        return zone;
    }

    lodestone::common::safety::Status<> InfdevZoneIo::write(level::Level *c,
                             const CommonChunkWriteOptions &options)
    const {
        bio::stream::BinaryOutputStream bos(options.output);
        const level::types::Vec2i zoneCoordinates = options.coords;

        // Write zone header
        bos.writeBE<uint32_t>(EXPECTED_MAGIC);
        bos.writeBE<uint16_t>(EXPECTED_VERSION);

        const int idx = bos.getOffset();

        // Write chunk data
        auto *chunkIo = this->getAsByRelation<const InfdevChunkIO, &conversion::identifiers::CHUNK_IO>();

        int slotCount = 0;
        bio::container::FixedArray<int16_t> slots(InfdevZone::CHUNKS_PER_ZONE);
        for (char x = 0; x < InfdevZone::CHUNKS_PER_ZONE_AXIS; x++) {
            for (char z = 0; z < InfdevZone::CHUNKS_PER_ZONE_AXIS; z++) {
                const int cx = zoneCoordinates.x * InfdevZone::CHUNKS_PER_ZONE_AXIS + x;
                const int cz = zoneCoordinates.y * InfdevZone::CHUNKS_PER_ZONE_AXIS + z;

                level::chunk::Chunk *ch = c->getChunk(cx, cz);
                if (ch != nullptr && !ch->instanceOf(level::chunk::ChunkType::ImmutableChunk)) {
                    // std::cout << std::format("zoneX: {}, zoneZ: {}", zoneCoordinates.x, zoneCoordinates.y) << std::endl;
                    // std::cout << std::format("chunkX: {}, chunkZ: {}", cx, cz) << std::endl;

                    const int slotIdx = InfdevZone::getSlotIndex(cx, cz);
                    slots[slotIdx] = ++slotCount;

                    const uint64_t writePos = InfdevZone::getSlotOffset(slots[slotIdx]);
                    bos.seek(writePos);
                    auto status = chunkIo->write(ch, CommonChunkWriteOptions{
                                       common::conversion::io::options::ChunkOptions{
                                           {cx, cz}
                                       },
                                       CommonWriteOptions{
                                           conversion::io::options::fs::file::FileWriterOptions{
                                               bos.getStream(),
                                           },
                                           conversion::io::options::versioned::VersionedOptions{
                                               options.version
                                           }
                                       }
                                   });

                    if (!status) {
                        LOG_ERROR(std::format("Failed to write chunk for coordinates: {}, {}", x, z));
                    }
                }
            }
        }

        // Seek back to header to write slot information
        bos.seek(idx);

        bos.writeBE<int16_t>(slotCount);
        for (const int slot : slots) {
            bos.writeBE<int16_t>(slot);
        }

        return {};
    }
}