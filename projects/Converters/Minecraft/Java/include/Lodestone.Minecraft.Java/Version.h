//
// Created by DexrnZacAttack on 10/25/25 using zPc-i2.
//
#ifndef LODESTONE_JAVA_VERSION_H
#define LODESTONE_JAVA_VERSION_H

#include "BinaryIO/container/FixedArray.h"

#include <Lodestone.Conversion/pipeline/ConversionPipeline.h>

#include <compare>
#include <cstdint>
#include <functional>
#include <string_view>

namespace lodestone::minecraft::java {
    struct Stage {
        uint32_t ordinal;
        std::string_view name;

        //todo I think this should contain range of version but dunno how yet...

        constexpr std::strong_ordering operator<=>(const Stage& o) const noexcept { return ordinal <=> o.ordinal; }
        constexpr bool operator==(const Stage& o) const noexcept { return ordinal == o.ordinal; }
    };

    struct Version {
        const Stage* stage;

        uint32_t ordinal;
        std::string_view name;
        /** -1 for versions that dont have it (todo we will have to add more version fields later since they started versioning more than just data) */
        int32_t dataVersion = -1;
        /** -1 for versions that dont have it */
        int32_t saveFormatVersion = -1;

        const bio::container::FixedArray<std::string_view> aliases = {};

        constexpr bool isIn(const Stage& s) const noexcept {
            return stage != nullptr && *stage == s;
        }

        template <Stage &Stage>
        constexpr bool isIn() const noexcept {
            return isIn(Stage);
        }

        constexpr std::strong_ordering operator<=>(const Version& o) const noexcept {
            if (const auto c = stage->ordinal <=> o.stage->ordinal; c != 0) return c;
            return ordinal <=> o.ordinal;
        }

        constexpr bool operator==(const Version& o) const noexcept {
            return stage->ordinal == o.stage->ordinal && ordinal == o.ordinal;
        }
    };

    namespace stages {
        inline constexpr Stage pre_classic { .ordinal = 1, .name = "Pre-Classic" };
        inline constexpr Stage classic     { .ordinal = 2, .name = "Classic" };
        inline constexpr Stage indev       { .ordinal = 3, .name = "Indev" };
        inline constexpr Stage infdev      { .ordinal = 4, .name = "Infdev" };
        inline constexpr Stage alpha       { .ordinal = 5, .name = "Alpha" };
        inline constexpr Stage beta        { .ordinal = 6, .name = "Beta" };
        inline constexpr Stage release     { .ordinal = 7, .name = "Release" };
        inline constexpr Stage flattened   { .ordinal = 8, .name = "Flattened" };
        inline constexpr Stage gamma       { .ordinal = 9, .name = "Gamma" }; // when they switched to yy.m version numbering
    }

    namespace versions {

        namespace pre_classic {
            inline constexpr Version rd131655   { .stage = &stages::pre_classic, .ordinal = 1, .name = "rd-131655" };
            inline constexpr Version rd132211   { .stage = &stages::pre_classic, .ordinal = 2, .name = "rd-132211" };
            inline constexpr Version rd132328   { .stage = &stages::pre_classic, .ordinal = 3, .name = "rd-132328" };
            inline constexpr Version rd20090515 { .stage = &stages::pre_classic, .ordinal = 4, .name = "rd-20090515" };
            inline constexpr Version rd160052   { .stage = &stages::pre_classic, .ordinal = 5, .name = "rd-160052" };
            inline constexpr Version rd161348   { .stage = &stages::pre_classic, .ordinal = 6, .name = "rd-161348" };
        } // namespace pre_classic

        namespace classic {
            inline constexpr Version c0_0_2a      { .stage = &stages::classic, .ordinal = 1,  .name = "c0.0.2a" };
            inline constexpr Version c0_0_3a      { .stage = &stages::classic, .ordinal = 2,  .name = "c0.0.3a" };
            inline constexpr Version c0_0_9a      { .stage = &stages::classic, .ordinal = 3,  .name = "c0.0.9a" };
            inline constexpr Version c0_0_10a     { .stage = &stages::classic, .ordinal = 4,  .name = "c0.0.10a" };
            inline constexpr Version c0_0_11a     { .stage = &stages::classic, .ordinal = 5,  .name = "c0.0.11a" };
            inline constexpr Version c0_0_12a     { .stage = &stages::classic, .ordinal = 6,  .name = "c0.0.12a" };
            inline constexpr Version c0_0_12a_01  { .stage = &stages::classic, .ordinal = 7,  .name = "c0.0.12a_01" };
            inline constexpr Version c0_0_12a_02  { .stage = &stages::classic, .ordinal = 8,  .name = "c0.0.12a_02" };
            inline constexpr Version c0_0_12a_03  { .stage = &stages::classic, .ordinal = 9,  .name = "c0.0.12a_03" };
            inline constexpr Version c0_0_13a     { .stage = &stages::classic, .ordinal = 10, .name = "c0.0.13a" };
            inline constexpr Version c0_0_13a_03  { .stage = &stages::classic, .ordinal = 11, .name = "c0.0.13a_03" };
            inline constexpr Version c0_0_14a     { .stage = &stages::classic, .ordinal = 12, .name = "c0.0.14a" };
            inline constexpr Version c0_0_14a_01  { .stage = &stages::classic, .ordinal = 13, .name = "c0.0.14a_01" };
            inline constexpr Version c0_0_14a_03  { .stage = &stages::classic, .ordinal = 14, .name = "c0.0.14a_03" };
            inline constexpr Version c0_0_14a_04  { .stage = &stages::classic, .ordinal = 15, .name = "c0.0.14a_04" };
            inline constexpr Version c0_0_14a_05  { .stage = &stages::classic, .ordinal = 16, .name = "c0.0.14a_05" };
            inline constexpr Version c0_0_14a_06  { .stage = &stages::classic, .ordinal = 17, .name = "c0.0.14a_06" };
            inline constexpr Version c0_0_14a_07  { .stage = &stages::classic, .ordinal = 18, .name = "c0.0.14a_07" };
            inline constexpr Version c0_0_14a_08  { .stage = &stages::classic, .ordinal = 19, .name = "c0.0.14a_08" };
            inline constexpr Version c0_0_15a     { .stage = &stages::classic, .ordinal = 20, .name = "c0.0.15a" };
            inline constexpr Version c0_0_15a_mp2 { .stage = &stages::classic, .ordinal = 21, .name = "c0.0.15a-mp2" }; /* mp test 2 */
            inline constexpr Version c0_0_15a_mp3 { .stage = &stages::classic, .ordinal = 22, .name = "c0.0.15a-mp3" }; /* mp test 3 */
            inline constexpr Version c0_0_15a_mp4 { .stage = &stages::classic, .ordinal = 23, .name = "c0.0.15a-mp4" }; /* mp test 4 */
            inline constexpr Version c0_0_15a_mp5 { .stage = &stages::classic, .ordinal = 24, .name = "c0.0.15a-mp5" }; /* mp test 5 */
            inline constexpr Version c0_0_15a_mp6 { .stage = &stages::classic, .ordinal = 25, .name = "c0.0.15a-mp6" }; /* mp test 6 */
            inline constexpr Version c0_0_15a_mp7 { .stage = &stages::classic, .ordinal = 26, .name = "c0.0.15a-mp7" }; /* mp test 7 */
            inline constexpr Version c0_0_15a_mp8 { .stage = &stages::classic, .ordinal = 27, .name = "c0.0.15a-mp8" }; /* mp test 8 */
            inline constexpr Version c0_0_15a_01  { .stage = &stages::classic, .ordinal = 28, .name = "c0.0.15a_01" };
            inline constexpr Version c0_0_15a_02  { .stage = &stages::classic, .ordinal = 29, .name = "c0.0.15a_02" };
            inline constexpr Version c0_0_15a_03  { .stage = &stages::classic, .ordinal = 30, .name = "c0.0.15a_03" };
            inline constexpr Version c0_0_16a     { .stage = &stages::classic, .ordinal = 31, .name = "c0.0.16a" };
            inline constexpr Version c0_0_16a_01  { .stage = &stages::classic, .ordinal = 32, .name = "c0.0.16a_01" };
            inline constexpr Version c0_0_16a_02  { .stage = &stages::classic, .ordinal = 33, .name = "c0.0.16a_02" };
            inline constexpr Version c0_0_17a     { .stage = &stages::classic, .ordinal = 34, .name = "c0.0.17a" };
            inline constexpr Version c0_0_18a     { .stage = &stages::classic, .ordinal = 35, .name = "c0.0.18a" };
            inline constexpr Version c0_0_18a_01  { .stage = &stages::classic, .ordinal = 36, .name = "c0.0.18a_01" };
            inline constexpr Version c0_0_18a_02  { .stage = &stages::classic, .ordinal = 37, .name = "c0.0.18a_02" };
            inline constexpr Version c0_0_19a     { .stage = &stages::classic, .ordinal = 38, .name = "c0.0.19a" };
            inline constexpr Version c0_0_19a_01  { .stage = &stages::classic, .ordinal = 39, .name = "c0.0.19a_01" }; /* glass no longer semi-transparent */
            inline constexpr Version c0_0_19a_02  { .stage = &stages::classic, .ordinal = 40, .name = "c0.0.19a_02" };
            inline constexpr Version c0_0_19a_03  { .stage = &stages::classic, .ordinal = 41, .name = "c0.0.19a_03" };
            inline constexpr Version c0_0_19a_04  { .stage = &stages::classic, .ordinal = 42, .name = "c0.0.19a_04" };
            inline constexpr Version c0_0_19a_05  { .stage = &stages::classic, .ordinal = 43, .name = "c0.0.19a_05" };
            inline constexpr Version c0_0_19a_06  { .stage = &stages::classic, .ordinal = 44, .name = "c0.0.19a_06" };
            inline constexpr Version c0_0_20a     { .stage = &stages::classic, .ordinal = 45, .name = "c0.0.20a" };
            inline constexpr Version c0_0_20a_01  { .stage = &stages::classic, .ordinal = 46, .name = "c0.0.20a_01" };
            inline constexpr Version c0_0_20a_02  { .stage = &stages::classic, .ordinal = 47, .name = "c0.0.20a_02" };
            inline constexpr Version c0_0_21a     { .stage = &stages::classic, .ordinal = 48, .name = "c0.0.21a" };
            inline constexpr Version c0_0_21a_01  { .stage = &stages::classic, .ordinal = 49, .name = "c0.0.21a_01" };
            inline constexpr Version c0_0_22a     { .stage = &stages::classic, .ordinal = 50, .name = "c0.0.22a" };
            inline constexpr Version c0_0_22a_01  { .stage = &stages::classic, .ordinal = 51, .name = "c0.0.22a_01" };
            inline constexpr Version c0_0_22a_02  { .stage = &stages::classic, .ordinal = 52, .name = "c0.0.22a_02" };
            inline constexpr Version c0_0_22a_03  { .stage = &stages::classic, .ordinal = 53, .name = "c0.0.22a_03" };
            inline constexpr Version c0_0_22a_04  { .stage = &stages::classic, .ordinal = 54, .name = "c0.0.22a_04" };
            inline constexpr Version c0_0_22a_05  { .stage = &stages::classic, .ordinal = 55, .name = "c0.0.22a_05" };
            inline constexpr Version c0_0_23a     { .stage = &stages::classic, .ordinal = 56, .name = "c0.0.23a" };
            inline constexpr Version c0_0_23a_01  { .stage = &stages::classic, .ordinal = 57, .name = "c0.0.23a_01" };
            inline constexpr Version c0_24st      { .stage = &stages::classic, .ordinal = 58, .name = "c0.24st" }; /* survival test */
            inline constexpr Version c0_24st_01   { .stage = &stages::classic, .ordinal = 59, .name = "c0.24st_01" };
            inline constexpr Version c0_24st_02   { .stage = &stages::classic, .ordinal = 60, .name = "c0.24st_02" };
            inline constexpr Version c0_24st_03   { .stage = &stages::classic, .ordinal = 61, .name = "c0.24st_03" };
            inline constexpr Version c0_25st      { .stage = &stages::classic, .ordinal = 62, .name = "c0.25st" };
            inline constexpr Version c0_25st_02   { .stage = &stages::classic, .ordinal = 63, .name = "c0.25st_02" };
            inline constexpr Version c0_25st_03   { .stage = &stages::classic, .ordinal = 64, .name = "c0.25st_03" };
            inline constexpr Version c0_25st_04   { .stage = &stages::classic, .ordinal = 65, .name = "c0.25st_04" };
            inline constexpr Version c0_25st_05   { .stage = &stages::classic, .ordinal = 66, .name = "c0.25st_05" };
            inline constexpr Version c0_26st      { .stage = &stages::classic, .ordinal = 67, .name = "c0.26st" };
            inline constexpr Version c0_27st      { .stage = &stages::classic, .ordinal = 68, .name = "c0.27st" };
            inline constexpr Version c0_28        { .stage = &stages::classic, .ordinal = 69, .name = "c0.28" };
            inline constexpr Version c0_28_01     { .stage = &stages::classic, .ordinal = 70, .name = "c0.28_01" };
            inline constexpr Version c0_29        { .stage = &stages::classic, .ordinal = 71, .name = "c0.29" };
            inline constexpr Version c0_29_01     { .stage = &stages::classic, .ordinal = 72, .name = "c0.29_01" };
            inline constexpr Version c0_29_02     { .stage = &stages::classic, .ordinal = 73, .name = "c0.29_02" };
            inline constexpr Version c0_30        { .stage = &stages::classic, .ordinal = 74, .name = "c0.30" }; /* survival */
            inline constexpr Version c0_30_01     { .stage = &stages::classic, .ordinal = 75, .name = "c0.30_01" }; /* creative */
            inline constexpr Version c0_30_CPE    { .stage = &stages::classic, .ordinal = 76, .name = "c0.30_CPE" }; /*specifically for classic protocol extensions, which adds additional blocks not seen normally, TODO we should move this when classicextensions module comes. */
        } // namespace classic

        namespace indev {
            inline constexpr Version in20091223_1457 { .stage = &stages::indev, .ordinal = 1, .name = "in-20091223-1457" };
            inline constexpr Version in20100109_1939 { .stage = &stages::indev, .ordinal = 2, .name = "in-20100109-1939" };
            inline constexpr Version in20100114      { .stage = &stages::indev, .ordinal = 3, .name = "in-20100114" };
            inline constexpr Version in20100122_2251 { .stage = &stages::indev, .ordinal = 4, .name = "in-20100122-2251" };
            inline constexpr Version in20100124_2119 { .stage = &stages::indev, .ordinal = 5, .name = "in-20100124-2119" };
            inline constexpr Version in20100128_22 { .stage = &stages::indev, .ordinal = 6, .name = "in-20100128-2200" };
            inline constexpr Version in20100129_2332 { .stage = &stages::indev, .ordinal = 7, .name = "in-20100129-2332" };
            inline constexpr Version in20100206_2034 { .stage = &stages::indev, .ordinal = 8, .name = "in-20100206-2034" };
            inline constexpr Version in20100219      { .stage = &stages::indev, .ordinal = 9, .name = "in-20100219" };
        } // namespace indev

        namespace infdev {
            inline constexpr Version inf20100607      { .stage = &stages::infdev, .ordinal = 1, .name = "inf-20100607" };
            inline constexpr Version inf20100618      { .stage = &stages::infdev, .ordinal = 2, .name = "inf-20100618" };
            inline constexpr Version inf20100624      { .stage = &stages::infdev, .ordinal = 3, .name = "inf-20100624" };
            inline constexpr Version inf20100625_1917 { .stage = &stages::infdev, .ordinal = 4, .name = "inf-20100625-1917", .aliases = { "inf-20100625" } };
            inline constexpr Version inf20100629      { .stage = &stages::infdev, .ordinal = 5, .name = "inf-20100629" };
        } // namespace infdev

        namespace alpha {
            inline constexpr Version a1_0_1  { .stage = &stages::alpha, .ordinal = 1, .name = "a1.0.1" };
            inline constexpr Version a1_0_4  { .stage = &stages::alpha, .ordinal = 2, .name = "a1.0.4" };
            inline constexpr Version a1_0_5  { .stage = &stages::alpha, .ordinal = 3, .name = "a1.0.5" };
            inline constexpr Version a1_0_6  { .stage = &stages::alpha, .ordinal = 4, .name = "a1.0.6" };
            inline constexpr Version a1_0_11 { .stage = &stages::alpha, .ordinal = 5, .name = "a1.0.11" };
            inline constexpr Version a1_0_14 { .stage = &stages::alpha, .ordinal = 6, .name = "a1.0.14" };
            inline constexpr Version a1_0_17 { .stage = &stages::alpha, .ordinal = 7, .name = "a1.0.17" };
            inline constexpr Version a1_2_0  { .stage = &stages::alpha, .ordinal = 8, .name = "a1.2.0" };
        } // namespace alpha

        namespace beta {
            inline constexpr int32_t MCRSaveFormatVersion = 19132;

            inline constexpr Version b1_1     { .stage = &stages::beta, .ordinal = 1,  .name = "b1.1" };
            inline constexpr Version b1_2     { .stage = &stages::beta, .ordinal = 2,  .name = "b1.2" };
            inline constexpr Version b1_3     { .stage = &stages::beta, .ordinal = 3,  .name = "b1.3", .saveFormatVersion = MCRSaveFormatVersion }; /* FORMAT CHANGE */
            inline constexpr Version b1_4     { .stage = &stages::beta, .ordinal = 4,  .name = "b1.4", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_5     { .stage = &stages::beta, .ordinal = 5,  .name = "b1.5", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_6     { .stage = &stages::beta, .ordinal = 6,  .name = "b1.6", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_7     { .stage = &stages::beta, .ordinal = 7,  .name = "b1.7", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_8     { .stage = &stages::beta, .ordinal = 8,  .name = "b1.8", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_9_pre1 { .stage = &stages::beta, .ordinal = 9,  .name = "b1.9-pre1", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_9_pre2 { .stage = &stages::beta, .ordinal = 10, .name = "b1.9-pre2", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_9_pre3 { .stage = &stages::beta, .ordinal = 11, .name = "b1.9-pre3", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_9_pre4 { .stage = &stages::beta, .ordinal = 12, .name = "b1.9-pre4", .saveFormatVersion = MCRSaveFormatVersion };
            inline constexpr Version b1_9_pre6 { .stage = &stages::beta, .ordinal = 13, .name = "b1.9-pre6", .saveFormatVersion = MCRSaveFormatVersion };
        } // namespace beta

        namespace release {
            inline constexpr int32_t AnvilSaveFormatVersion = 19133;

            inline constexpr Version r1_2_1 { .stage = &stages::release, .ordinal = 1, .name = "1.2.1", .saveFormatVersion = AnvilSaveFormatVersion };
        } // namespace release

        namespace flattened {
        } // namespace flattened

        namespace gamma {
        } // namespace gamma

    } // namespace versions
}

template <>
struct std::hash<lodestone::minecraft::java::Version> {
    size_t operator()(const lodestone::minecraft::java::Version& v) const noexcept {
        return std::hash<uint64_t>{}((uint64_t {v.stage->ordinal} << 32) | v.ordinal);
    }
};

#endif // LODESTONE_VERSION_H
