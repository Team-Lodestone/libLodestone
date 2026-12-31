/** @file Materials.h
 *
 * @author DexrnZacAttack
 * @date 4/8/26
 *
 * @device zPc-i2
 */
#ifndef LODESTONE_MINECRAFT_COMMON_MATERIALS_H
#define LODESTONE_MINECRAFT_COMMON_MATERIALS_H
#include <Lodestone.Level/material/Material.h>

namespace lodestone::minecraft::common::materials {
    namespace colors {
        inline constexpr auto NONE = level::types::Color(0, 0, 0, 0);
        inline constexpr auto GRASS = level::types::Color(127, 178, 56);
        inline constexpr auto SAND = level::types::Color(247, 233, 163);
        inline constexpr auto WOOL = level::types::Color(199, 199, 199);
        inline constexpr auto FIRE = level::types::Color(255, 0, 0);
        inline constexpr auto ICE = level::types::Color(160, 160, 255);
        inline constexpr auto METAL = level::types::Color(167, 167, 167);
        inline constexpr auto PLANT = level::types::Color(0, 124, 0);
        inline constexpr auto SNOW = level::types::Color(255, 255, 255);
        inline constexpr auto CLAY = level::types::Color(164, 168, 184);
        inline constexpr auto DIRT = level::types::Color(151, 109, 77);
        inline constexpr auto STONE = level::types::Color(112, 112, 112);
        inline constexpr auto WATER = level::types::Color(64, 64, 255);
        inline constexpr auto WOOD = level::types::Color(143, 119, 72);
        inline constexpr auto QUARTZ = level::types::Color(255, 252, 245);
        inline constexpr auto COLOR_ORANGE = level::types::Color(216, 127, 51);
        inline constexpr auto COLOR_MAGENTA = level::types::Color(178, 76, 216);
        inline constexpr auto COLOR_LIGHT_BLUE = level::types::Color(102, 153, 216);
        inline constexpr auto COLOR_YELLOW = level::types::Color(229, 229, 51);
        inline constexpr auto COLOR_LIGHT_GREEN = level::types::Color(127, 204, 25);
        inline constexpr auto COLOR_PINK = level::types::Color(242, 127, 165);
        inline constexpr auto COLOR_GRAY = level::types::Color(76, 76, 76);
        inline constexpr auto COLOR_LIGHT_GRAY = level::types::Color(153, 153, 153);
        inline constexpr auto COLOR_CYAN = level::types::Color(76, 127, 153);
        inline constexpr auto COLOR_PURPLE = level::types::Color(127, 63, 178);
        inline constexpr auto COLOR_BLUE = level::types::Color(51, 76, 178);
        inline constexpr auto COLOR_BROWN = level::types::Color(102, 76, 51);
        inline constexpr auto COLOR_GREEN = level::types::Color(102, 127, 51);
        inline constexpr auto COLOR_RED = level::types::Color(153, 51, 51);
        inline constexpr auto COLOR_BLACK = level::types::Color(25, 25, 25);
        inline constexpr auto GOLD = level::types::Color(250, 238, 77);
        inline constexpr auto DIAMOND = level::types::Color(92, 219, 213);
        inline constexpr auto LAPIS = level::types::Color(74, 128, 255);
        inline constexpr auto EMERALD = level::types::Color(0, 217, 58);
        inline constexpr auto PODZOL = level::types::Color(129, 86, 49);
        inline constexpr auto NETHER = level::types::Color(112, 2, 0);
        inline constexpr auto TERRACOTTA_WHITE = level::types::Color(209, 177, 161);
        inline constexpr auto TERRACOTTA_ORANGE = level::types::Color(159, 82, 36);
        inline constexpr auto TERRACOTTA_MAGENTA = level::types::Color(149, 87, 108);
        inline constexpr auto TERRACOTTA_LIGHT_BLUE = level::types::Color(112, 108, 138);
        inline constexpr auto TERRACOTTA_YELLOW = level::types::Color(186, 133, 36);
        inline constexpr auto TERRACOTTA_LIGHT_GREEN = level::types::Color(103, 117, 53);
        inline constexpr auto TERRACOTTA_PINK = level::types::Color(160, 77, 78);
        inline constexpr auto TERRACOTTA_GRAY = level::types::Color(57, 41, 35);
        inline constexpr auto TERRACOTTA_LIGHT_GRAY = level::types::Color(135, 107, 98);
        inline constexpr auto TERRACOTTA_CYAN = level::types::Color(87, 92, 92);
        inline constexpr auto TERRACOTTA_PURPLE = level::types::Color(122, 73, 88);
        inline constexpr auto TERRACOTTA_BLUE = level::types::Color(76, 62, 92);
        inline constexpr auto TERRACOTTA_BROWN = level::types::Color(76, 50, 35);
        inline constexpr auto TERRACOTTA_GREEN = level::types::Color(76, 82, 42);
        inline constexpr auto TERRACOTTA_RED = level::types::Color(142, 60, 46);
        inline constexpr auto TERRACOTTA_BLACK = level::types::Color(37, 22, 16);
        inline constexpr auto CRIMSON_NYLIUM = level::types::Color(189, 48, 49);
        inline constexpr auto CRIMSON_STEM = level::types::Color(148, 63, 97);
        inline constexpr auto CRIMSON_HYPHAE = level::types::Color(92, 25, 29);
        inline constexpr auto WARPED_NYLIUM = level::types::Color(22, 126, 134);
        inline constexpr auto WARPED_STEM = level::types::Color(58, 142, 140);
        inline constexpr auto WARPED_HYPHAE = level::types::Color(86, 44, 62);
        inline constexpr auto WARPED_WART_BLOCK = level::types::Color(20, 180, 133);
        inline constexpr auto DEEPSLATE = level::types::Color(100, 100, 100);
        inline constexpr auto RAW_IRON = level::types::Color(216, 175, 147);
        inline constexpr auto GLOW_LICHEN = level::types::Color(127, 167, 150);
    } // namespace colors

    // TODO apparently materials were replaced by individual block properties in modern MC
    // We can probably do the same here with block definitions, however the system is incomplete right now
    inline constexpr auto AIR = level::material::Material(colors::NONE);
    inline constexpr auto AMETHYST = level::material::Material(colors::COLOR_PURPLE);
    inline constexpr auto BAMBOO = level::material::Material(colors::WOOD);
    inline constexpr auto BAMBOO_SAPLING = level::material::Material(colors::WOOD);
    inline constexpr auto BARRIER = level::material::Material(colors::NONE);
    inline constexpr auto BUBBLE_COLUMN = level::material::Material(colors::WATER);
    inline constexpr auto BUILDABLE_GLASS = level::material::Material(colors::NONE);
    inline constexpr auto CACTUS = level::material::Material(colors::PLANT);
    inline constexpr auto CAKE = level::material::Material(colors::NONE);
    inline constexpr auto CLAY = level::material::Material(colors::CLAY);
    inline constexpr auto CLOTH_DECORATION = level::material::Material(colors::WOOL);
    inline constexpr auto DECORATION = level::material::Material(colors::NONE);
    inline constexpr auto DIRT = level::material::Material(colors::DIRT);
    inline constexpr auto EGG = level::material::Material(colors::PLANT);
    inline constexpr auto EXPLOSIVE = level::material::Material(colors::FIRE);
    inline constexpr auto FIRE = level::material::Material(colors::NONE);
    inline constexpr auto FROGLIGHT = level::material::Material(colors::NONE);
    inline constexpr auto FROGSPAWN = level::material::Material(colors::WATER);
    inline constexpr auto GLASS = level::material::Material(colors::NONE);
    inline constexpr auto GRASS = level::material::Material(colors::GRASS);
    inline constexpr auto HEAVY_METAL = level::material::Material(colors::METAL);
    inline constexpr auto ICE = level::material::Material(colors::ICE);
    inline constexpr auto ICE_SOLID = level::material::Material(colors::ICE);
    inline constexpr auto LAVA = level::material::Material(colors::FIRE);
    inline constexpr auto LEAVES = level::material::Material(colors::PLANT);
    inline constexpr auto METAL = level::material::Material(colors::METAL);
    inline constexpr auto MOSS = level::material::Material(colors::PLANT);
    inline constexpr auto NETHER_WOOD = level::material::Material(colors::WOOD);
    inline constexpr auto PISTON = level::material::Material(colors::STONE);
    inline constexpr auto PLANT = level::material::Material(colors::PLANT);
    inline constexpr auto PORTAL = level::material::Material(colors::NONE);
    inline constexpr auto POWDER_SNOW = level::material::Material(colors::SNOW);
    inline constexpr auto REPLACEABLE_FIREPROOF_PLANT = level::material::Material(colors::PLANT);
    inline constexpr auto REPLACEABLE_PLANT = level::material::Material(colors::PLANT);
    inline constexpr auto REPLACEABLE_WATER_PLANT = level::material::Material(colors::WATER);
    inline constexpr auto SAND = level::material::Material(colors::SAND);
    inline constexpr auto SCULK = level::material::Material(colors::COLOR_BLACK);
    inline constexpr auto SHULKER_SHELL = level::material::Material(colors::COLOR_PURPLE);
    inline constexpr auto SNOW = level::material::Material(colors::SNOW);
    inline constexpr auto SPONGE = level::material::Material(colors::COLOR_YELLOW);
    inline constexpr auto STONE = level::material::Material(colors::STONE);
    inline constexpr auto STRUCTURAL_AIR = level::material::Material(colors::NONE);
    inline constexpr auto TOP_SNOW = level::material::Material(colors::SNOW);
    inline constexpr auto VEGETABLE = level::material::Material(colors::PLANT);
    inline constexpr auto WATER = level::material::Material(colors::WATER);
    inline constexpr auto WATER_PLANT = level::material::Material(colors::WATER);
    inline constexpr auto WEB = level::material::Material(colors::WOOL);
    inline constexpr auto WOOD = level::material::Material(colors::WOOD);
    inline constexpr auto WOOL = level::material::Material(colors::WOOL);

} // namespace lodestone::minecraft::common::materials

#endif // LODESTONE_MATERIALS_Ht