//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_LODESTONETESTS_H
#define LODESTONE_LODESTONETESTS_H

#include <spdlog/logger.h>
#include <Lodestone.Common/util/Logging.h>

namespace lodestone::tests {
    inline const std::shared_ptr<spdlog::logger> LOGGER = lodestone::common::util::logging::get()->clone("Lodestone.Tests");

    const std::filesystem::path INPUT_FOLDER = std::filesystem::weakly_canonical(LODESTONE_TESTS_INPUT_FOLDER);
    const std::filesystem::path OUTPUT_FOLDER = std::filesystem::weakly_canonical(LODESTONE_TESTS_OUTPUT_FOLDER);
}

#endif // LODESTONE_LODESTONETESTS_H