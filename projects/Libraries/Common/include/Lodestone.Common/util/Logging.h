//
// Created by DexrnZacAttack on 11/19/25 using zPc-i2.
//
#ifndef LODESTONE_LOGGING_H
#define LODESTONE_LOGGING_H

#include <memory>

#include <spdlog/fmt/std.h> //dont remove adds formatting for std types
#include <spdlog/spdlog.h>

namespace spdlog {
    class logger;
}

namespace lodestone::common::util::logging {
    std::shared_ptr<spdlog::logger> get();

#if SPDLOG_ACTIVE_LEVEL <= SPDLOG_LEVEL_DEBUG
#define SPDLOG_LOGGER_DEBUG_WARN(logger, ...) SPDLOG_LOGGER_CALL(logger, spdlog::level::warn, __VA_ARGS__)
#define SPDLOG_DEBUG_WARN(...) SPDLOG_LOGGER_DEBUG_WARN(spdlog::default_logger_raw(), __VA_ARGS__)
#else
#define SPDLOG_LOGGER_DEBUG_WARN(logger, ...) (void)0
#define SPDLOG_DEBUG_WARN(...) (void)0
#endif

#define LODESTONE_TRACE(...) SPDLOG_LOGGER_TRACE(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_DEBUG(...) SPDLOG_LOGGER_DEBUG(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_DEBUG_WARN(...) SPDLOG_LOGGER_DEBUG_WARN(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_INFO(...) SPDLOG_LOGGER_INFO(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_WARN(...) SPDLOG_LOGGER_WARN(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_ERROR(...) SPDLOG_LOGGER_ERROR(::lodestone::common::util::logging::get(), __VA_ARGS__)
#define LODESTONE_CRITICAL(...) SPDLOG_LOGGER_CRITICAL(::lodestone::common::util::logging::get(), __VA_ARGS__)

} // namespace lodestone::common::util::logging

#endif // LODESTONE_LOGGING_H