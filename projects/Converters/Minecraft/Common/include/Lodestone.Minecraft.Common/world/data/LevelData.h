//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_LEVELDATA_H
#define LODESTONE_LEVELDATA_H
#include "Lodestone.Level/properties/ReflectiveProperties.h"

namespace lodestone::minecraft::common::world::data {
    struct LevelData : level::properties::ReflectiveProperties {
        std::unique_ptr<level::properties::AbstractProperty> getProperty(const std::string &name) override;

        int64_t seed = 0;
        int64_t lastPlayed = 0;
        int64_t time = 0;

        LevelData() = default;
        explicit LevelData(const int64_t seed, const int64_t lastPlayed, const int64_t time) : seed(seed), lastPlayed(lastPlayed), time(time) {}
    };
} // namespace lodestone::minecraft::common::world::data

#endif // LODESTONE_LEVELDATA_H
