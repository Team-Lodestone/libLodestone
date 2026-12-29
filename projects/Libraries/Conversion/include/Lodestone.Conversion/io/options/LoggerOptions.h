/** @file LoggerOptions.h
 *
 * @author DexrnZacAttack
 * @date 12/28/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_LOGGEROPTIONS_H
#define LODESTONE_LOGGEROPTIONS_H

#include <Lodestone.Common/util/Logging.h>
#include "Lodestone.Conversion/io/options/OptionsBuilder.h"

#include <spdlog/spdlog.h>

#include <memory>

namespace lodestone::conversion::io::options {
    struct LoggerOptions : IOptions {
        std::shared_ptr<spdlog::logger> logger;

        LoggerOptions() : LoggerOptions(common::util::logging::get()) {}
        explicit(false) LoggerOptions(const std::shared_ptr<spdlog::logger> &logger) : logger(logger ? std::move(logger) : common::util::logging::get()) {}
    };
} // namespace lodestone::conversion::io::options

#endif // LODESTONE_LOGGEROPTIONS_H
