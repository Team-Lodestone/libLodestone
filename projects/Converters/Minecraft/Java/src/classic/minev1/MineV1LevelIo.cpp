//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//

#include "Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h"

#include <ranges>

#include "Lodestone.Level/FiniteLevel.h"
#include "Lodestone.Minecraft.Java/LodestoneJava.h"
#include <Lodestone.Common/Indexing.h>
#include <Lodestone.Conversion/block/BlockIO.h>
#include <Lodestone.Conversion/block/data/ClassicBlockData.h>

#include <BinaryIO/stream/BinaryInputStream.h>
#include <BinaryIO/stream/BinaryOutputStream.h>

namespace lodestone::minecraft::java::classic::minev1 {
    std::unique_ptr<level::Level>
    MineV1LevelIo::read(const common::conversion::io::options::OptionPresets::CommonReadOptions &options) const {
        bio::stream::BinaryInputStream bis(options.input);

        std::unique_ptr<level::FiniteLevel> l =
                std::make_unique<level::FiniteLevel>(level::types::Bounds2i{
                    {0, 0},
                    {
                        level::coords::ChunkCoordinates::blockToChunkCoord(WIDTH) - 1,
                        level::coords::ChunkCoordinates::blockToChunkCoord(DEPTH) - 1
                    }
                });

        const std::unique_ptr<lodestone::conversion::block::version::BlockIO>
            io = LodestoneJava::getInstance()->m_blockIo.getIo(options.version);

        for (int y = 0; y < HEIGHT; y++) {
            for (int z = 0; z < DEPTH; z++) {
                for (int x = 0; x < WIDTH; x++) {
                    const uint8_t bb = bis.readByte();

#ifdef USE_RISKY_OPTIMIZATIONS
                    if (bb == 0)  // since air is id 0
                        continue; // this skips us having to convert the block
#endif

                    level::block::instance::BlockInstance b =
                        io->convertBlockToInternal(
                            lodestone::conversion::block::data::
                                ClassicBlockData(bb));

                    if (b.getBlock() !=
                        level::block::BlockRegistry::s_defaultBlock)
                        l->setBlockCreate(std::move(b), x, y, z, HEIGHT);
                }
            }
        }

        return l;
    }

    void MineV1LevelIo::write(level::Level *l, const common::conversion::io::options::OptionPresets::CommonWriteOptions &options) const {
        bio::stream::BinaryOutputStream bos(options.output);

        const std::unique_ptr<lodestone::conversion::block::version::BlockIO>
            io = LodestoneJava::getInstance()->m_blockIo.getIo(options.version);

        for (int y = 0; y < HEIGHT; y++) {
            for (int z = 0; z < DEPTH; z++) {
                for (int x = 0; x < WIDTH; x++) {
                    const level::block::instance::BlockInstance &b =
                        l->getBlock(x, y, z);

                    uint8_t v = 0;
                    if (b.getBlock() !=
                        level::block::BlockRegistry::s_defaultBlock) {
                        const lodestone::conversion::block::data::
                            AbstractBlockData *bd =
                                io->convertBlockFromInternal(&b);
                        v = (bd->as<lodestone::conversion::block::data::
                                        ClassicBlockData>())
                                ->getId();
                    }

                    bos << v;
                }
            }
        }
    }
} // namespace lodestone::minecraft::java::classic::minev1