/** @file Logging.cpp
 *
 * @author DexrnZacAttack
 * @date 12/28/26
 *
 * @device pyrite
 */

#include "Lodestone.Common/util/Logging.h"

#include "Lodestone.Common/Constants.h"

#include <spdlog/sinks/null_sink.h>
#include <spdlog/spdlog.h>

namespace lodestone::common::util::logging {
    std::shared_ptr<spdlog::logger> get() {
        static std::mutex mtx;
        std::lock_guard lock(mtx);
        const auto name = std::string(constants::LIBRARY_NAME);

        if (auto existing = spdlog::get(name)) {
            return existing;
        }

        const auto def = spdlog::default_logger();
        auto logger = def->sinks().empty()
            ? std::make_shared<spdlog::logger>(name, std::make_shared<spdlog::sinks::null_sink_mt>())
            : def->clone(name);

#ifndef NDEBUG
        if (def->level() == spdlog::level::info) {
            logger->set_level(static_cast<spdlog::level::level_enum>(SPDLOG_ACTIVE_LEVEL));
        }
#endif

        spdlog::register_logger(logger);
        return logger;
    }
} // namespace lodestone::common::util::logging
