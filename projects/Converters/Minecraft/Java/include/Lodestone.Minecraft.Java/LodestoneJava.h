//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//
#ifndef LODESTONE_MAIN_H
#define LODESTONE_MAIN_H
#include "Lodestone.Minecraft.Java/versioning/History.h"

#include <Lodestone.Common/registry/Identifiable.h>
#include <Lodestone.Common/registry/Identifier.h>

#include <Lodestone.Common/Defines.h>

#include <Lodestone.Core/LodestoneExtension.h>

#include <Lodestone.Conversion/pipeline/block/BlockConversionPipeline.h>

namespace lodestone::minecraft::java {
    inline constexpr lodestone::common::registry::Identifier IDENTIFIER = {"lodestone", "minecraft/java"};
    constexpr semver::version VERSION {
        LODESTONE_MINECRAFT_JAVA_MAJOR_VERSION,
        LODESTONE_MINECRAFT_JAVA_MINOR_VERSION,
        LODESTONE_MINECRAFT_JAVA_PATCH_VERSION,
        LODESTONE_MINECRAFT_JAVA_DEV_VERSION_STR,
        LODESTONE_MINECRAFT_JAVA_GIT_HASH
    };

    using JavaBlockConversionPipeline = conversion::pipeline::block::BlockConversionPipeline<Version>;

    class LODESTONE_API LodestoneJava : public core::LodestoneExtension,
                                        public lodestone::common::registry::Identifiable<&IDENTIFIER> {
        LodestoneJava();

        JavaBlockConversionPipeline m_blockPipeline;

    public:
        static LodestoneJava *getInstance();

        void initialize() override;

        void initBlocks();
        void initItems();

        JavaBlockConversionPipeline& getBlockPipeline() {
            return m_blockPipeline;
        }

        lodestone::common::registry::Identifier getIdentifier() const override;

        semver::version<> getVersion() const override;
    };
#ifdef LODESTONE_BUILD_SHARED_LIBS
    extern "C" {
    core::LodestoneExtension *lodestoneInit();
    }
#endif
} // namespace lodestone::minecraft::java

#endif // LODESTONE_MAIN_H
