//
// Created by DexrnZacAttack on 10/15/25 using zPc-i2.
//

#include "Lodestone.Minecraft.Java/LodestoneJava.h"

#include "Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2LevelIo.h"
#include <Lodestone.Conversion/block/data/ExtendedNumericBlockData.h>

#include <Lodestone.Core/Lodestone.h>

#include <Lodestone.Minecraft.Common/LodestoneMinecraftCommon.h>

#include <Lodestone.Minecraft.Common/block/Blocks.h>

#include "Lodestone.Minecraft.Java/Version.h"
#include "Lodestone.Minecraft.Java/conversion/alpha/AlphaPlayerIo.h"
#include "Lodestone.Minecraft.Java/conversion/alpha/AlphaWorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilChunkIo.h"
#include "Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilRegionIo.h"
#include "Lodestone.Minecraft.Java/conversion/anvil/jungle/JungleAnvilWorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/classic/minev1/MineV1LevelIo.h"
#include "Lodestone.Minecraft.Java/conversion/classic/minev2/MineV2WorldIo.h"
#include "Lodestone.Minecraft.Java/conversion/indev/McLevelLevelIo.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionChunkIo.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionPlayerIo.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionRegionIo.h"
#include "Lodestone.Minecraft.Java/conversion/mcregion/McRegionWorldIo.h"
#include <Lodestone.Conversion/block/data/ClassicBlockData.h>
#include <Lodestone.Conversion/block/data/NumericBlockData.h>

#include <Lodestone.Conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Common/conversion/registry/Registries.h>
#include <Lodestone.Minecraft.Common/conversion/io/ObjectIOs.h>

#include "Lodestone.Minecraft.Java/conversion/infdev/InfdevWorldIo.h"
#include "Lodestone.Minecraft.Java/io/JavaIODelegate.h"

// ReSharper disable once CppUnusedIncludeDirective
#include <Lodestone.Minecraft.Common/registrar/BlockRuleRegistrar.h>
#include "Lodestone.Minecraft.Java/registrar/AlphaBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/BetaBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/ClassicBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/IndevBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/InfdevBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/PreClassicBlockRuleRegistrar.h"
#include "Lodestone.Minecraft.Java/registrar/ReleaseBlockRuleRegistrar.h"

namespace lodestone::minecraft::java {
#define REG_PUT(r, n) lodestone::conversion::registry::r::getInstance().put(*n::getIdentifier(), std::make_unique<n>())

    LodestoneJava::LodestoneJava() {
        // Initialize supported versions
        core::Lodestone* lodestone = core::Lodestone::getInstance();
        core::version::VersionRegistry* versionRegistry = &lodestone->getVersionRegistry();
        versionRegistry->registerEdition("java", AllVersions);

        this->m_blockIo = lodestone::conversion::block::version::VersionedBlockIO();
    }

    LodestoneJava *LodestoneJava::getInstance() {
        static LodestoneJava s_instance;
        return &s_instance;
    }

    void LodestoneJava::initialize() {
        initBlocks();
        initItems();

        // classic
        // minev1
        REG_PUT(LevelIORegistry, classic::minev1::MineV1LevelIo);

        // minev2
        REG_PUT(LevelIORegistry, classic::minev2::MineV2LevelIo);
        REG_PUT(WorldIORegistry, classic::minev2::MineV2WorldIo);

        // indev
        REG_PUT(LevelIORegistry, indev::McLevelLevelIo);
        REG_PUT(LevelIORegistry, indev::McLevelNbtLevelIO);

        // infdev 20100624
        REG_PUT(ChunkIORegistry, infdev::chunk::InfdevChunkIO);
        REG_PUT(LevelIORegistry, infdev::zone::InfdevZoneIo);
        REG_PUT(WorldIORegistry, infdev::world::InfdevWorldIo);

        // alpha
        REG_PUT(WorldIORegistry, alpha::world::AlphaWorldIo);
        REG_PUT(PlayerIORegistry, alpha::player::AlphaPlayerIO);
        REG_PUT(PlayerIORegistry, alpha::player::AlphaNbtPlayerIO);

        // mcr
        REG_PUT(PlayerIORegistry, mcregion::player::McRegionNbtPlayerIO);
        REG_PUT(PlayerIORegistry, mcregion::player::McRegionPlayerIO);
        REG_PUT(ChunkIORegistry, mcregion::chunk::McRegionChunkIO);
        REG_PUT(ChunkIORegistry, mcregion::chunk::McRegionNbtChunkIO);
        REG_PUT(RegionIORegistry, mcregion::region::McRegionRegionIO);
        REG_PUT(WorldIORegistry, mcregion::world::McRegionWorldIo);

        // anvil
        // jungle (1.2.1-1.12.2)
        REG_PUT(ChunkIORegistry, anvil::jungle::chunk::JungleAnvilChunkIO);
        REG_PUT(ChunkIORegistry, anvil::jungle::chunk::JungleAnvilNbtChunkIO);
        REG_PUT(RegionIORegistry, anvil::jungle::region::JungleAnvilRegionIO);
        REG_PUT(WorldIORegistry, anvil::jungle::world::JungleAnvilWorldIo);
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

    lodestone::common::util::Semver LodestoneJava::getVersion() const { return VERSION; }

#ifdef LODESTONE_BUILD_SHARED_LIBS
    core::LodestoneExtension *lodestoneInit() { return LodestoneJava::getInstance(); }
#endif
} // namespace lodestone::minecraft::java
