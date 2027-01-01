//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//

#include "Lodestone.Tests/LodestoneTests.h"

#include "Lodestone.Tests/suites/BlockInstanceTests.h"

#include <TestFramework/ui/headless/HeadlessUserInterface.h>
#include <TestFramework/ui/tui/TerminalUserInterface.h>

#include <BinaryIO/Exports.h>
#include <Lodestone.Common/LodestoneCommon.h>
#include <Lodestone.Core/loader/NativeExtensionLoader.h>
#include <Lodestone.Level/chunk/Chunk.h>
#include <Lodestone.Minecraft.Java/LodestoneJava.h>
#include <filesystem>

#include "Lodestone.Tests/suites/ParserTests.h"
#include "Lodestone.Tests/suites/conversion/ConversionTests.h"
#include <TestFramework/TestFramework.h>

int main(const int argc, char **argv) {
    using lodestone::tests::LOGGER;

    LOGGER->info(lodestone::common::lodestone_get_library_string());
    LOGGER->info(bio::bio_get_library_string());

    lodestone::core::loader::NativeExtensionLoader l("./extensions", lodestone::core::Lodestone::getInstance());
    l.extensionLoadedEvent +=
        [](const lodestone::core::LodestoneExtension *ext) { LOGGER->info("Initialized extension '{}' {}\n", ext->getIdentifier(), ext->getVersion().to_string()); };

    l.loadExtension(lodestone::minecraft::java::lodestoneInit);

    std::filesystem::create_directories(lodestone::tests::INPUT_FOLDER);
    std::filesystem::create_directories(lodestone::tests::OUTPUT_FOLDER);

    tfw::ui::util::UserInterfaceRegistry registry;
    registry.addDefault<tfw::ui::headless::HeadlessUserInterface>();
    registry.add<tfw::ui::tui::TerminalUserInterface>();

    const auto tfw = tfw::TestFramework::initFromArgs(argc, argv, registry);
    const auto &mgr = tfw->testManager();
    auto *suite = mgr.rootSuite();

    suite->addSuite<lodestone::tests::tests::ConversionTests>();
    suite->addSuite<PARSER_TEST_SUITE, lodestone::tests::suites::ParserTests>();
    suite->addSuite<BLOCK_INSTANCE_TEST_SUITE, lodestone::tests::suites::BlockInstanceTests>();

    tfw->run();

    return 0;
};