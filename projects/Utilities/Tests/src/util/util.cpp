/** @file util.cpp
 *
 * @author DexrnZacAttack
 * @date 12/25/26
 *
 * @device pyrite
 */
#include "Lodestone.Tests/util/util.h"

#include "Lodestone.Tests/util/ZipUtils.h"

namespace lodestone::tests::util {
    void extractAll(const std::filesystem::path &input_path, const std::filesystem::path &output_path) { ZipUtils::extractAll(input_path, output_path); }
} // namespace lodestone::tests::util