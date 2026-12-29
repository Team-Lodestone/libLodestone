//
// Created by DexrnZacAttack on 11/9/25 using zPc-i2.
//

#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionRegionIo.h"

#include <BinaryIO/buffer/BinaryBuffer.h>
#include <format>
#include <iostream>
#ifdef USE_OPENMP
#include <omp.h>
#endif
#include <Lodestone.Minecraft.Common/region/RegionChunkIndice.h>
#include <Lodestone.Minecraft.Common/region/RegionCompression.h>

#include <zlib.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionChunkIo.h"
#include "Lodestone.Minecraft.Java/mcregion/McRegionChunk.h"
#include <Lodestone.Minecraft.Common/region/Region.h>

#include <BinaryIO/stream/BinaryInputStream.h>

#include <libnbt++/io/izlibstream.h>

#include "Lodestone.Minecraft.Java/mcregion/McRegionRegion.h"
#include <BinaryIO/stream/BinaryOutputStream.h>
#include <libnbt++/io/ozlibstream.h>

namespace lodestone::minecraft::java::mcregion::region {

    lodestone::common::safety::Result<std::unique_ptr<common::region::Region>>
    McRegionRegionIO::read(const CommonChunkReadOptions &options) const {
        bio::stream::BinaryInputStream bis(options.input);

        const chunk::McRegionChunkIO *chunkIo = this->getAsByRelation<const chunk::McRegionChunkIO, &conversion::identifiers::CHUNK_IO>();

        std::unique_ptr<common::region::Region> region = std::make_unique<McRegionRegion>(options.coords);

        std::vector<common::region::RegionChunkIndice> locations;
        locations.reserve(CHUNK_COUNT);

        bio::container::FixedArray<uint8_t> locs = bio::container::FixedArray<uint8_t>(CHUNK_COUNT * 4);
        bis.readInto(locs.startPtr(), CHUNK_COUNT * 4);

        bio::container::FixedArray<uint8_t> timestamps = bio::container::FixedArray<uint8_t>(CHUNK_COUNT * 4);
        bis.readInto(timestamps.startPtr(), CHUNK_COUNT * 4);

        bio::buffer::BinaryBuffer locBuf(locs);
        bio::buffer::BinaryBuffer timeBuf(timestamps);
        for (int i = 0; i < CHUNK_COUNT; i++) {
            const uint32_t offset = locBuf.readUint24(bio::util::ByteOrder::BIG);
            const uint8_t sz = locBuf.readByte();

            const int32_t timestamp = timeBuf.readBE<int32_t>();

            if (sz != 0 && offset != 0)
                locations.push_back({.offset = offset, .size = sz, .timestamp = timestamp});
        }

        for (const auto loc : locations) {
            bis.seek(loc.offset * SECTOR_SIZE);

            uint32_t len = bis.readBE<uint32_t>();
            common::region::RegionCompression compression = static_cast<common::region::RegionCompression>(bis.readByte());

            if (compression == 0)
                continue;

            switch (compression) {
            case common::region::GZIP:
            case common::region::ZLIB: {
                zlib::izlibstream strm(bis.getStream());

                auto c = chunkIo->read(chunk::McRegionChunkIO::ReadOptions{strm, options.version});
                if (!c) {
                    continue;
                }

                std::unique_ptr<chunk::McRegionChunk> cc = lodestone::common::util::casts::dynamic_unique_pointer_cast<chunk::McRegionChunk>(std::move(*c));
                region->addChunk(std::move(cc));

                break;
            }
            default:
                std::cerr << std::format("Unsupported compression type '{}'", static_cast<int>(compression)) << std::endl;
                continue;
            }
        }

        return region;
    }

    lodestone::common::safety::Status<> McRegionRegionIO::write(lodestone::level::Level *c, const CommonChunkWriteOptions &options) const {
        bio::stream::BinaryOutputStream bos(options.output);

        auto *chunkIo = this->getAsByRelation<const chunk::McRegionChunkIO, &lodestone::conversion::identifiers::CHUNK_IO>();

        bos.fill(0, (4 * 1024) * 2);

        // since this is such pain with a stream
        // although doing it like this is messy, I would like to refactor this
        // sometime. TODO
        for (char x = 0; x < 32; x++) {
            for (char z = 0; z < 32; z++) {
                // get chunk coords
                int cx = options.coords.x * 32 + x;
                int cz = options.coords.y * 32 + z;

                const size_t idx = ((cx & 31) + (cz & 31) * 32) * 4;

                // get our chunk
                level::chunk::Chunk *ch = c->getChunk(cx, cz);
                if (!ch)
                    continue;

                // get the position BEFORE we write the chunk
                const size_t s = bos.getOffset();

                bos.writeLE<int32_t>(0);             // size (temp)
                bos.writeByte(common::region::ZLIB); // compression

                // create z stream
                zlib::ozlibstream zs(bos.getStream());
                const auto res = chunkIo->write(ch, chunk::McRegionChunkIO::WriteOptions{common::conversion::io::options::ChunkOptions{{cx, cz}}, CommonWriteOptions {zs,
                                                                                   options.version}}); // write w/ zlib
                zs.close();

                if (!res) {
                    continue;
                }

                // get it after, and get total bytes written
                const size_t se = bos.getOffset();
                const size_t sz = se - s;

                // and then we calculate some sector shit,
                // specifically how many sectors it will take up
                const size_t sc = (sz + SECTOR_SIZE - 1) / SECTOR_SIZE;

                // write sector padding
                bos.fill(0, sc * SECTOR_SIZE - sz);

                // get last position (needed to continue writing)
                const size_t sa = bos.getOffset();

                // write compressed size
                bos.seek(s);
                bos.writeBE<int32_t>(sz - 5);

                // now we seek back and write location
                bos.seek(idx);

                bos.writeInt24(s / 4096, bio::util::ByteOrder::BIG); // offset
                bos.writeByte(sc);                                   // size

                // write timestamp
                bos.seek(idx + SECTOR_SIZE);
                bos.writeBE<int32_t>(lodestone::common::util::Util::getCurrentTimeMillis());

                // seek back and write next one
                bos.seek(sa);
            }
        }

        return {}; // TODO error handling
    }
} // namespace lodestone::minecraft::java::mcregion::region
