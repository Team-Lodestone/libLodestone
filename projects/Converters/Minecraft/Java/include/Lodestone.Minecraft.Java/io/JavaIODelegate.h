//
// Created by zero on 11/27/26.
//

#ifndef LODESTONE_JAVA_IO_DELEGATE_H
#define LODESTONE_JAVA_IO_DELEGATE_H

#include <Lodestone.Conversion/io/interfaces/IDelegateIO.h>
#include <Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h>
#include <Lodestone.Conversion/io/options/versioned/VersionedOptions.h>
#include <Lodestone.Common/registry/Identifier.h>
#include <Lodestone.Common/safety/Safety.h>

#include "Lodestone.Minecraft.Java/Identifiers.h"

namespace lodestone::minecraft::java::io {
    class JavaIODelegate : public conversion::io::interfaces::IDelegateIO {
    public:
        // ReSharper disable once CppRedundantQualifier
        static const lodestone::common::registry::Identifier *getIdentifier() {
            return &identifiers::JAVA_IO_DELEGATE;
        }

        // TODO: WTF do I do with this
        lodestone::common::safety::Result<pro::proxy<ReallyAny> > baseRead(void *options) const override {
            return nullptr;
        }

        lodestone::common::safety::Status<> baseWrite(void *obj, void *options) const override {
            return lodestone::common::safety::Status<>();
        }

        bool canReadWorld(const std::filesystem::path &path) override;

        bool canReadLevel(const std::filesystem::path &path) override;

        lodestone::common::safety::Result<std::unique_ptr<lodestone::level::world::World>> readWorld(
            const conversion::io::options::fs::FilesystemPathOptions &filesystem,
            const conversion::io::options::versioned::VersionedOptions &version
        ) const override;

        lodestone::common::safety::Status<> writeWorld(const conversion::io::options::fs::FilesystemPathOptions &filesystem,
                                            const conversion::io::options::versioned::
                                            VersionedOptions &version,
                                            const std::unique_ptr<level::world::World> &world) const override;

        lodestone::common::safety::Result<std::unique_ptr<level::Level>> readLevel(
            const conversion::io::options::fs::FilesystemPathOptions &filesystem,
            const conversion::io::options::versioned::VersionedOptions &version
        ) const override;

        lodestone::common::safety::Status<> writeLevel(const conversion::io::options::fs::FilesystemPathOptions &filesystem,
                                            const conversion::io::options::versioned::
                                            VersionedOptions &version,
                                            const std::unique_ptr<level::Level> &level) const override;


        conversion::io::interfaces::SaveType getSaveType(
            const conversion::io::options::versioned::VersionedOptions &version) const override;
    };
}

#endif //LODESTONE_JAVA_IO_DELEGATE_H
