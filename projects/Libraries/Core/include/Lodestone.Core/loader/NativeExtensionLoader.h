/** @file NativeExtensionLoader.h
 *
 * @author DexrnZacAttack
 * @date 3/12/26
 *
 * @device zPc-i2
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */
#ifndef LODESTONE_NATIVEPLUGINLOADER_H
#define LODESTONE_NATIVEPLUGINLOADER_H
#include <utility>

#include "Lodestone.Core/loader/ExtensionLoader.h"

namespace lodestone::core::loader {
    class NativeExtensionLoader : public ExtensionLoader {
      public:
        static constexpr std::array<std::string_view, 3> VALID_EXTENSIONS = {".so", ".dylib", ".dll"};

        explicit NativeExtensionLoader(std::filesystem::path extensionsDirectory, Lodestone *core) : ExtensionLoader(core), m_extensionsDirectory(std::move(extensionsDirectory)) {}

        void load() override;

      private:
        std::filesystem::path m_extensionsDirectory;
    };
} // namespace lodestone::core::loader

#endif // LODESTONE_NATIVEPLUGINLOADER_H