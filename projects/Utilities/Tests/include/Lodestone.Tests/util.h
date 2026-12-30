//
// Created by DexrnZacAttack on 11/8/25 using zPc-i2.
//
#ifndef LODESTONE_TESTS_UTIL_H
#define LODESTONE_TESTS_UTIL_H

#include <filesystem>
#include <functional>

#include <Lodestone.Common/safety/Safety.h>

#include <Lodestone.Common/string/StringSerializable.h>
#include <TestFramework/test/result/TestResult.h>

#include <Lodestone.Common/util/Logging.h>

namespace lodestone::tests::util {
    inline const std::shared_ptr<spdlog::logger> LOGGER = lodestone::common::util::logging::get()->clone("Lodestone.Tests");

#define _OPEN_FILE_STREAM(path, out, name)                                     \
    std::ifstream name(util::INPUT_FOLDER / path, std::ifstream::binary);      \
                                                                               \
    if (!name.is_open())                                                       \
        throw std::ios_base::failure(std::string("Failed to open file ") +     \
                                     (util::INPUT_FOLDER / path).string());

#define _OPEN_FILE(path, out, name)                                            \
    _OPEN_FILE_STREAM(path, out, name)                                         \
                                                                               \
    std::vector<uint8_t> out(                                                  \
        std::filesystem::file_size(util::INPUT_FOLDER / path));                \
    name.read(reinterpret_cast<char *>(out.data()), out.size())

#define _OPEN_WRITE_FILE_STREAM(path, name)                                    \
    std::ofstream name(util::OUTPUT_FOLDER / path, std::ios::binary);          \
                                                                               \
    if (!name)                                                                 \
        throw std::ios_base::failure("Failed to open file");

#define _WRITE_FILE(path, data, size, name)                                    \
    _OPEN_WRITE_FILE_STREAM(path, name)                                        \
                                                                               \
    name.write(data, size);                                                    \
                                                                               \
    if (!name)                                                                 \
        throw std::ios_base::failure("Failed to write");                       \
                                                                               \
    name.close()

#define OPEN_FILE(path, out) _OPEN_FILE(path, out, in)
#define OPEN_FILE_STREAM(path, out) _OPEN_FILE_STREAM(path, out, in)
#define OPEN_WRITE_FILE_STREAM(path) _OPEN_WRITE_FILE_STREAM(path, out)
#define WRITE_FILE(path, data, size) _WRITE_FILE(path, data, size, out)

    //inline so to not compile unused tests into the final exec
#define DEFINE_TEST_FUNC(name, ...) inline tfw::test::result::TestResult name(tfw::test::logging::loggers::ITestLogger &logger __VA_OPT__(,) __VA_ARGS__)
#define DEFINE_STATIC_TEST_FUNC(name, ...) static DEFINE_TEST_FUNC(name, __VA_ARGS__)

    const std::filesystem::path INPUT_FOLDER =
        std::filesystem::weakly_canonical(
            LODESTONE_TESTS_INPUT_FOLDER);
    const std::filesystem::path OUTPUT_FOLDER =
        std::filesystem::weakly_canonical(
            LODESTONE_TESTS_OUTPUT_FOLDER);

    namespace types {
        static constexpr const char *const MAIN = "main";
    } // namespace types


    inline tfw::test::result::TestResult constructResult(const common::safety::Status<> &status) {
        return tfw::test::result::TestResult(status.has_value());
    }

    inline tfw::test::result::TestResult constructResult(const common::safety::Status<> &status, const std::function<std::string()> &reasonFunc) {
        if (!status)
            return constructResult(status);

        return tfw::test::result::TestResult(status.has_value(), reasonFunc());
    };

    template <typename T>
    inline tfw::test::result::TestResult constructResult(const common::safety::Result<T> &result) {
        return tfw::test::result::TestResult(result.has_value());
    }

    template <typename T>
    inline tfw::test::result::TestResult constructResult(const common::safety::Result<T> &result, const std::function<std::string()> &reasonFunc) {
        if (!result)
            return constructResult(result);

        return tfw::test::result::TestResult(result.has_value(), reasonFunc());
    };

    template <typename T>
    requires std::derived_from<T, lodestone::common::string::StringSerializable>
    inline tfw::test::result::TestResult constructResult(const common::safety::Result<T> &result) {
        if (!result)
            return constructResult(result);

        return tfw::test::result::TestResult(result.has_value(), result->toString());
    };
} // namespace lodestone::tests::util

#endif // LODESTONE_UTIL_H