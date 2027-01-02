//
// Created by DexrnZacAttack on 2/13/26 using zPc-i2.
//
#ifndef LODESTONE_BLOCKDEFINITION_H
#define LODESTONE_BLOCKDEFINITION_H
#include "Lodestone.Level/properties/AbstractProperty.h"
#include <Lodestone.Common/Defines.h>
#include <Lodestone.Common/registry/Identifier.h>

namespace lodestone::level::properties::definition {
    class ObjectDefinition {
      public:
        explicit(false) ObjectDefinition(const common::registry::Identifier *id,
                                         const std::initializer_list<std::pair<const common::registry::Identifier, std::shared_ptr<const properties::AbstractProperty>>> props = {})
            : identifier(id), defaultProperties(props) {}

        ObjectDefinition(const common::registry::Identifier *identifier,
                         const map_t<common::registry::Identifier, std::shared_ptr<const properties::AbstractProperty>> &defaultProperties);

        const common::registry::Identifier *identifier;
        const map_t<common::registry::Identifier, std::shared_ptr<const properties::AbstractProperty>> defaultProperties;
    };
} // namespace lodestone::level::properties::definition

#endif // LODESTONE_BLOCKDEFINITION_H
