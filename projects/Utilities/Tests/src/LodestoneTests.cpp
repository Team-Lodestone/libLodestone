//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//

#include <TestFramework/ui/headless/HeadlessUserInterface.h>
#include <TestFramework/ui/tui/TerminalUserInterface.h>

#include <Lodestone.Common/util/Logging.h>

#include <BinaryIO/Exports.h>
#include <Lodestone.Common/LodestoneCommon.h>
#include <Lodestone.Core/loader/NativeExtensionLoader.h>
#include <Lodestone.Level/chunk/Chunk.h>
#include <Lodestone.Minecraft.Java/LodestoneJava.h>
#include <filesystem>
#include <iostream>
#include <ostream>
#include <print>

#include "Lodestone.Tests/tests/ParserTests.h"
#include "Lodestone.Tests/tests/conversion/ConversionTests.h"
#include "Lodestone.Tests/util.h"
#include <TestFramework/TestFramework.h>

int main(const int argc, char **argv) {
    using lodestone::tests::util::LOGGER;

    LOGGER->info(lodestone::common::lodestone_get_library_string());
    LOGGER->info(bio::bio_get_library_string());

    lodestone::core::loader::NativeExtensionLoader l("./extensions", lodestone::core::Lodestone::getInstance());
    l.extensionLoadedEvent += [](const lodestone::core::LodestoneExtension *ext) {
        LOGGER->info("Initialized extension '{}' {}\n", ext->getIdentifier(), ext->getVersion().to_string());
    };

    l.loadExtension(lodestone::minecraft::java::lodestoneInit);

    std::filesystem::create_directories(lodestone::tests::util::INPUT_FOLDER);
    std::filesystem::create_directories(lodestone::tests::util::OUTPUT_FOLDER);

    tfw::ui::util::UserInterfaceRegistry registry;
    registry.addDefault<tfw::ui::headless::HeadlessUserInterface>();
    registry.add<tfw::ui::tui::TerminalUserInterface>();

    const auto tfw = tfw::TestFramework::initFromArgs(argc, argv, registry);
    auto &mgr = tfw->testManager();

    mgr.addSuite<lodestone::tests::tests::ConversionTests>();
    mgr.addSuite<PARSER_TEST_SUITE, lodestone::tests::suites::ParserTests>();

    tfw->run();

    return 0;
};