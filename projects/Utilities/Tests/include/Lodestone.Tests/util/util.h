//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_TESTS_UTIL_H
#define LODESTONE_TESTS_UTIL_H

#include <Lodestone.Minecraft.Java/versioning/History.h>

#include <filesystem>
#include <functional>

#include <Lodestone.Common/safety/Safety.h>

#include <Lodestone.Common/string/StringSerializable.h>
#include <TestFramework/test/result/TestResult.h>

namespace lodestone::tests::util {
    // inline so to not compile unused tests into the final exec
#define DEFINE_TEST_FUNC(name, ...) inline tfw::test::result::TestResult name(tfw::test::logging::loggers::ITestLogger &logger __VA_OPT__(, ) __VA_ARGS__)
#define DEFINE_STATIC_TEST_FUNC(name, ...) static DEFINE_TEST_FUNC(name, __VA_ARGS__)

    static std::filesystem::path pathForVersion(const std::filesystem::path &base, const minecraft::java::Version &version, const std::filesystem::path &rel) {
        if (!version.stage)
            throw std::runtime_error("Version has no stage??? -> " + std::string(version.id));

        return base / version.stage->name / version.id / rel;
    }

    /** So we dont have to include ziputils header elsewhere */
    void extractAll(const std::filesystem::path &input_path, const std::filesystem::path &output_path);

    template <typename T, typename E>
    inline tfw::test::result::TestResult constructResult(const std::expected<T, E> &result, const std::function<std::string()> &onSuccess = {},
                                                         const std::function<std::string()> &onFailure = {}) {
        if (result) {
            if (onSuccess)
                return tfw::test::result::TestResult(true, onSuccess());

            if constexpr (!std::is_void_v<T>) {
                if constexpr (std::derived_from<std::remove_cvref_t<T>, lodestone::common::string::StringSerializable>)
                    return tfw::test::result::TestResult(true, result->toString());
            }

            return tfw::test::result::TestResult(true);
        }

        if (onFailure)
            return tfw::test::result::TestResult(false, onFailure());

        if constexpr (requires { result.error()->what(); }) {
            if (result.error())
                return tfw::test::result::TestResult(false, result.error()->what());
        }

        return tfw::test::result::TestResult(false);
    }
} // namespace lodestone::tests::util

#endif // LODESTONE_TESTS_UTIL_H