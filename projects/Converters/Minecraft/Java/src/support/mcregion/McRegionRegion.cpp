//
// Created by DexrnZacAttack on 11/11/25 using zPc-i2.
//
#include "Lodestone.Minecraft.Java/support/mcregion/McRegionRegion.h"

#include <sstream>

namespace lodestone::minecraft::java::mcregion::region {
    std::string McRegionRegion::getFilename() const {
        return std::format("r.{}.{}.mcr", this->m_coords.x, this->m_coords.y);
    }

    level::coords::ChunkCoordinates
    McRegionRegion::getCoordsFromFilename(const std::string &name) {
        std::stringstream ss(name);
        std::string p;
        constexpr char d = '.';

        level::coords::ChunkCoordinates coords{0, 0};

        std::getline(ss, p, d);

        std::getline(ss, p, d);
        coords.x = std::stoi(p);

        std::getline(ss, p, d);
        coords.y = std::stoi(p);

        return coords;
    }
} // namespace lodestone::minecraft::java::mcregion::region
