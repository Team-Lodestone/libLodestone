//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//

#include "Lodestone.Minecraft.Java/LodestoneJava.h"

#include "Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2LevelIo.h"

#include <Lodestone.Core/Lodestone.h>

#include <Lodestone.Minecraft.Common/LodestoneMinecraftCommon.h>

#include "Lodestone.Minecraft.Java/support/alpha/io/AlphaPlayerIo.h"
#include "Lodestone.Minecraft.Java/support/alpha/io/AlphaWorldIo.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilChunkIo.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilRegionIo.h"
#include "Lodestone.Minecraft.Java/support/anvil/jungle/io/JungleAnvilWorldIo.h"
#include "Lodestone.Minecraft.Java/support/classic/minev1/io/MineV1LevelIo.h"
#include "Lodestone.Minecraft.Java/support/classic/minev2/io/MineV2WorldIo.h"
#include "Lodestone.Minecraft.Java/support/indev/io/McLevelLevelIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionChunkIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionPlayerIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionRegionIo.h"
#include "Lodestone.Minecraft.Java/support/mcregion/io/McRegionWorldIo.h"

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>

#include "Lodestone.Minecraft.Java/io/JavaIODelegate.h"
#include "Lodestone.Minecraft.Java/support/infdev/io/InfdevWorldIo.h"

// ReSharper disable once CppUnusedIncludeDirective
#include "Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/BetaBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/ClassicBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/IndevBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/InfdevBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/PreClassicBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/ReleaseBlockRuleRegistrar.h"
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>

namespace lodestone::minecraft::java {
#define REG_PUT(r, n) lodestone::conversion::registry::r::getInstance().put(*n::getIdentifier(), std::make_unique<n>())

    LodestoneJava::LodestoneJava() {
        // Initialize supported versions
        core::Lodestone *lodestone = core::Lodestone::getInstance();
        core::version::VersionRegistry *versionRegistry = &lodestone->getVersionRegistry();

        std::vector<std::string> allVersions;
        for (const auto stage : stages::all) {
            for (auto versions = stage->versions; auto version : versions) {
                allVersions.push_back(std::string(version.id));
            }
        }

        versionRegistry->registerEdition("java", allVersions);
    }

    LodestoneJava *LodestoneJava::getInstance() {
        static LodestoneJava s_instance;
        return &s_instance;
    }

    void LodestoneJava::initialize() {
        initBlocks();
        initItems();

        using namespace support::classic::minev1::io;
        using namespace support::classic::minev2::io;
        using namespace support::indev::io;
        using namespace support::infdev::io;
        using namespace support::alpha::io;
        using namespace support::mcregion::io;
        using namespace support::anvil::jungle::io;

        // classic
        // minev1
        REG_PUT(LevelIORegistry, MineV1LevelIo);

        // minev2
        REG_PUT(LevelIORegistry, MineV2LevelIo);
        REG_PUT(WorldIORegistry, MineV2WorldIo);

        // indev
        REG_PUT(LevelIORegistry, McLevelLevelIo);
        REG_PUT(LevelIORegistry, McLevelNbtLevelIO);

        // infdev 20100624
        REG_PUT(ChunkIORegistry, InfdevChunkIO);
        REG_PUT(LevelIORegistry, InfdevZoneIo);
        REG_PUT(WorldIORegistry, InfdevWorldIo);

        // alpha
        REG_PUT(WorldIORegistry, AlphaWorldIo);
        REG_PUT(PlayerIORegistry, AlphaPlayerIO);
        REG_PUT(PlayerIORegistry, AlphaNbtPlayerIO);

        // mcr
        REG_PUT(PlayerIORegistry, McRegionNbtPlayerIO);
        REG_PUT(PlayerIORegistry, McRegionPlayerIO);
        REG_PUT(ChunkIORegistry, McRegionChunkIO);
        REG_PUT(ChunkIORegistry, McRegionNbtChunkIO);
        REG_PUT(RegionIORegistry, McRegionRegionIO);
        REG_PUT(WorldIORegistry, McRegionWorldIo);

        // anvil
        // jungle (1.2.1-1.12.2)
        REG_PUT(ChunkIORegistry, JungleAnvilChunkIO);
        REG_PUT(ChunkIORegistry, JungleAnvilNbtChunkIO);
        REG_PUT(RegionIORegistry, JungleAnvilRegionIO);
        REG_PUT(WorldIORegistry, JungleAnvilWorldIo);
        REG_PUT(IODelegateRegistry, io::JavaIODelegate);
    }

    void LodestoneJava::initBlocks() {
        common::LodestoneMinecraftCommon::initBlocks();

        registrar::PreClassicBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::ClassicBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::IndevBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::InfdevBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::AlphaBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::BetaBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
        registrar::ReleaseBlockRuleRegistrar::doRegisterAll(m_blockPipeline);
    }

    void LodestoneJava::initItems() { common::LodestoneMinecraftCommon::initItems(); }

    lodestone::common::registry::Identifier LodestoneJava::getIdentifier() const { return *Identifiable::getIdentifier(); }

    semver::version<> LodestoneJava::getVersion() const { return VERSION; }

#ifdef LODESTONE_BUILD_SHARED_LIBS
    core::LodestoneExtension *lodestoneInit() { return LodestoneJava::getInstance(); }
#endif
} // namespace lodestone::minecraft::java
