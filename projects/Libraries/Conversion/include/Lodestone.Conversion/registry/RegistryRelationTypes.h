/** @file RegistryRelationTypes.h
 *
 * @author DexrnZacAttack
 * @date 12/27/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_REGISTRYRELATIONTYPES_H
#define LODESTONE_REGISTRYRELATIONTYPES_H

#include "Lodestone.Conversion/io/IObjectIo.h"
#include "Lodestone.Conversion/registry/RegistryRelations.h"

namespace lodestone::conversion::registry {
    template<typename... Relations>
    using IORegistryRelations = RegistryRelations<io::IObjectIO, Relations...>;
}

#endif // LODESTONE_REGISTRYRELATIONTYPES_H
