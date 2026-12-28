/** @file Version.Definitions.inl
 *
 * @author DexrnZacAttack
 * @date 12/24/26
 *
 * @device pyrite
 */

#ifndef LODESTONE_VERSION_VERSIONS_H
#define LODESTONE_VERSION_VERSIONS_H

// TODO we can codegen this with a couple meta json files and a C# single file applets

#define LODESTONE_STAGE_PRECLASSIC(X)                                                                                                                                              \
    X(rd131655, .name = "rd-131655")                                                                                                                                               \
    X(rd132211, .name = "rd-132211")                                                                                                                                               \
    X(rd132328, .name = "rd-132328")                                                                                                                                               \
    X(rd20090515, .name = "rd-20090515")                                                                                                                                           \
    X(rd160052, .name = "rd-160052")                                                                                                                                               \
    X(rd161348, .name = "rd-161348")

#define LODESTONE_STAGE_CLASSIC(X)                                                                                                                                                 \
    X(c0_0_2a, .name = "c0.0.2a")                                                                                                                                                  \
    X(c0_0_3a, .name = "c0.0.3a")                                                                                                                                                  \
    X(c0_0_9a, .name = "c0.0.9a")                                                                                                                                                  \
    X(c0_0_10a, .name = "c0.0.10a")                                                                                                                                                \
    X(c0_0_11a, .name = "c0.0.11a")                                                                                                                                                \
    X(c0_0_12a, .name = "c0.0.12a")                                                                                                                                                \
    X(c0_0_12a_01, .name = "c0.0.12a_01")                                                                                                                                          \
    X(c0_0_12a_02, .name = "c0.0.12a_02")                                                                                                                                          \
    X(c0_0_12a_03, .name = "c0.0.12a_03")                                                                                                                                          \
    X(c0_0_13a, .name = "c0.0.13a")                                                                                                                                                \
    X(c0_0_13a_03, .name = "c0.0.13a_03")                                                                                                                                          \
    X(c0_0_14a, .name = "c0.0.14a")                                                                                                                                                \
    X(c0_0_14a_01, .name = "c0.0.14a_01")                                                                                                                                          \
    X(c0_0_14a_03, .name = "c0.0.14a_03")                                                                                                                                          \
    X(c0_0_14a_04, .name = "c0.0.14a_04")                                                                                                                                          \
    X(c0_0_14a_05, .name = "c0.0.14a_05")                                                                                                                                          \
    X(c0_0_14a_06, .name = "c0.0.14a_06")                                                                                                                                          \
    X(c0_0_14a_07, .name = "c0.0.14a_07")                                                                                                                                          \
    X(c0_0_14a_08, .name = "c0.0.14a_08")                                                                                                                                          \
    X(c0_0_15a, .name = "c0.0.15a")                                                                                                                                                \
    X(c0_0_15a_mp2, .name = "c0.0.15a-mp2") /* mp test 2 */                                                                                                                        \
    X(c0_0_15a_mp3, .name = "c0.0.15a-mp3") /* mp test 3 */                                                                                                                        \
    X(c0_0_15a_mp4, .name = "c0.0.15a-mp4") /* mp test 4 */                                                                                                                        \
    X(c0_0_15a_mp5, .name = "c0.0.15a-mp5") /* mp test 5 */                                                                                                                        \
    X(c0_0_15a_mp6, .name = "c0.0.15a-mp6") /* mp test 6 */                                                                                                                        \
    X(c0_0_15a_mp7, .name = "c0.0.15a-mp7") /* mp test 7 */                                                                                                                        \
    X(c0_0_15a_mp8, .name = "c0.0.15a-mp8") /* mp test 8 */                                                                                                                        \
    X(c0_0_15a_01, .name = "c0.0.15a_01")                                                                                                                                          \
    X(c0_0_15a_02, .name = "c0.0.15a_02")                                                                                                                                          \
    X(c0_0_15a_03, .name = "c0.0.15a_03")                                                                                                                                          \
    X(c0_0_16a, .name = "c0.0.16a")                                                                                                                                                \
    X(c0_0_16a_01, .name = "c0.0.16a_01")                                                                                                                                          \
    X(c0_0_16a_02, .name = "c0.0.16a_02")                                                                                                                                          \
    X(c0_0_17a, .name = "c0.0.17a")                                                                                                                                                \
    X(c0_0_18a, .name = "c0.0.18a")                                                                                                                                                \
    X(c0_0_18a_01, .name = "c0.0.18a_01")                                                                                                                                          \
    X(c0_0_18a_02, .name = "c0.0.18a_02")                                                                                                                                          \
    X(c0_0_19a, .name = "c0.0.19a")                                                                                                                                                \
    X(c0_0_19a_01, .name = "c0.0.19a_01") /* glass no longer semi-transparent */                                                                                                   \
    X(c0_0_19a_02, .name = "c0.0.19a_02")                                                                                                                                          \
    X(c0_0_19a_03, .name = "c0.0.19a_03")                                                                                                                                          \
    X(c0_0_19a_04, .name = "c0.0.19a_04")                                                                                                                                          \
    X(c0_0_19a_05, .name = "c0.0.19a_05")                                                                                                                                          \
    X(c0_0_19a_06, .name = "c0.0.19a_06")                                                                                                                                          \
    X(c0_0_20a, .name = "c0.0.20a")                                                                                                                                                \
    X(c0_0_20a_01, .name = "c0.0.20a_01")                                                                                                                                          \
    X(c0_0_20a_02, .name = "c0.0.20a_02")                                                                                                                                          \
    X(c0_0_21a, .name = "c0.0.21a")                                                                                                                                                \
    X(c0_0_21a_01, .name = "c0.0.21a_01")                                                                                                                                          \
    X(c0_0_22a, .name = "c0.0.22a")                                                                                                                                                \
    X(c0_0_22a_01, .name = "c0.0.22a_01")                                                                                                                                          \
    X(c0_0_22a_02, .name = "c0.0.22a_02")                                                                                                                                          \
    X(c0_0_22a_03, .name = "c0.0.22a_03")                                                                                                                                          \
    X(c0_0_22a_04, .name = "c0.0.22a_04")                                                                                                                                          \
    X(c0_0_22a_05, .name = "c0.0.22a_05")                                                                                                                                          \
    X(c0_0_23a, .name = "c0.0.23a")                                                                                                                                                \
    X(c0_0_23a_01, .name = "c0.0.23a_01")                                                                                                                                          \
    X(c0_24st, .name = "c0.24st") /* survival test */                                                                                                                              \
    X(c0_24st_01, .name = "c0.24st_01")                                                                                                                                            \
    X(c0_24st_02, .name = "c0.24st_02")                                                                                                                                            \
    X(c0_24st_03, .name = "c0.24st_03")                                                                                                                                            \
    X(c0_25st, .name = "c0.25st")                                                                                                                                                  \
    X(c0_25st_02, .name = "c0.25st_02")                                                                                                                                            \
    X(c0_25st_03, .name = "c0.25st_03")                                                                                                                                            \
    X(c0_25st_04, .name = "c0.25st_04")                                                                                                                                            \
    X(c0_25st_05, .name = "c0.25st_05")                                                                                                                                            \
    X(c0_26st, .name = "c0.26st")                                                                                                                                                  \
    X(c0_27st, .name = "c0.27st")                                                                                                                                                  \
    X(c0_28, .name = "c0.28")                                                                                                                                                      \
    X(c0_28_01, .name = "c0.28_01")                                                                                                                                                \
    X(c0_29, .name = "c0.29")                                                                                                                                                      \
    X(c0_29_01, .name = "c0.29_01")                                                                                                                                                \
    X(c0_29_02, .name = "c0.29_02")                                                                                                                                                \
    X(c0_30, .name = "c0.30")         /* survival */                                                                                                                               \
    X(c0_30_01, .name = "c0.30_01")   /* creative */                                                                                                                               \
    X(c0_30_CPE, .name = "c0.30_CPE") /*specifically for classic protocol extensions, which adds additional blocks not seen normally, TODO we should move this when classicextensions module comes. */

#define LODESTONE_STAGE_INDEV(X)                                                                                                                                                   \
    X(in20091223_1457, .name = "in-20091223-1457")                                                                                                                                 \
    X(in20100109_1939, .name = "in-20100109-1939")                                                                                                                                 \
    X(in20100114, .name = "in-20100114")                                                                                                                                           \
    X(in20100122_2251, .name = "in-20100122-2251")                                                                                                                                 \
    X(in20100124_2119, .name = "in-20100124-2119")                                                                                                                                 \
    X(in20100128_2200, .name = "in-20100128-2200")                                                                                                                                 \
    X(in20100129_2332, .name = "in-20100129-2332")                                                                                                                                 \
    X(in20100206_2034, .name = "in-20100206-2034")                                                                                                                                 \
    X(in20100219, .name = "in-20100219")

#define LODESTONE_STAGE_INFDEV(X)                                                                                                                                                  \
    X(inf20100607, .name = "inf-20100607")                                                                                                                                         \
    X(inf20100618, .name = "inf-20100618")                                                                                                                                         \
    X(inf20100624, .name = "inf-20100624")                                                                                                                                         \
    X(inf20100625_1917, .name = "inf-20100625-1917", .aliases = {"inf-20100625"})                                                                                                  \
    X(inf20100629, .name = "inf-20100629")

#define LODESTONE_STAGE_ALPHA(X)                                                                                                                                                   \
    X(a1_0_1, .name = "a1.0.1")                                                                                                                                                    \
    X(a1_0_1_01, .name = "a1.0.1_01")                                                                                                                                              \
    X(a1_0_2, .name = "a1.0.2")                                                                                                                                                    \
    X(a1_0_2_01, .name = "a1.0.2_01")                                                                                                                                              \
    X(a1_0_2_02, .name = "a1.0.2_02")                                                                                                                                              \
    X(a1_0_3, .name = "a1.0.3")                                                                                                                                                    \
    X(a1_0_4, .name = "a1.0.4")                                                                                                                                                    \
    X(a1_0_5, .name = "a1.0.5")                                                                                                                                                    \
    X(a1_0_5_01, .name = "a1.0.5_01")                                                                                                                                              \
    X(a1_0_6, .name = "a1.0.6")                                                                                                                                                    \
    X(a1_0_6_01, .name = "a1.0.6_01")                                                                                                                                              \
    X(a1_0_6_02, .name = "a1.0.6_02")                                                                                                                                              \
    X(a1_0_6_03, .name = "a1.0.6_03")                                                                                                                                              \
    X(a1_0_7, .name = "a1.0.7")                                                                                                                                                    \
    X(a1_0_8, .name = "a1.0.8")                                                                                                                                                    \
    X(a1_0_8_01, .name = "a1.0.8_01")                                                                                                                                              \
    X(a1_0_9, .name = "a1.0.9")                                                                                                                                                    \
    X(a1_0_10, .name = "a1.0.10")                                                                                                                                                  \
    X(a1_0_11, .name = "a1.0.11")                                                                                                                                                  \
    X(a1_0_12, .name = "a1.0.12")                                                                                                                                                  \
    X(a1_0_13, .name = "a1.0.13")                                                                                                                                                  \
    X(a1_0_13_01, .name = "a1.0.13_01")                                                                                                                                            \
    X(a1_0_14, .name = "a1.0.14")                                                                                                                                                  \
    X(a1_0_15, .name = "a1.0.15")                                                                                                                                                  \
    X(a1_0_16, .name = "a1.0.16")                                                                                                                                                  \
    X(a1_0_16_01, .name = "a1.0.16_01")                                                                                                                                            \
    X(a1_0_16_02, .name = "a1.0.16_02")                                                                                                                                            \
    X(a1_0_17, .name = "a1.0.17")                                                                                                                                                  \
    X(a1_0_17_01, .name = "a1.0.17_01")                                                                                                                                            \
    X(a1_0_17_02, .name = "a1.0.17_02")                                                                                                                                            \
    X(a1_0_17_03, .name = "a1.0.17_03")                                                                                                                                            \
    X(a1_0_17_04, .name = "a1.0.17_04")                                                                                                                                            \
    X(a1_1_0, .name = "a1.1.0")                                                                                                                                                    \
    X(a1_1_1, .name = "a1.1.1")                                                                                                                                                    \
    X(a1_1_2, .name = "a1.1.2")                                                                                                                                                    \
    X(a1_1_2_01, .name = "a1.1.2_01")                                                                                                                                              \
    X(a1_2_0, .name = "a1.2.0")                                                                                                                                                    \
    X(a1_2_0_01, .name = "a1.2.0_01")                                                                                                                                              \
    X(a1_2_0_02, .name = "a1.2.0_02")                                                                                                                                              \
    X(a1_2_1, .name = "a1.2.1")                                                                                                                                                    \
    X(a1_2_1_01, .name = "a1.2.1_01")                                                                                                                                              \
    X(a1_2_2, .name = "a1.2.2")                                                                                                                                                    \
    X(a1_2_3, .name = "a1.2.3")                                                                                                                                                    \
    X(a1_2_3_01, .name = "a1.2.3_01")                                                                                                                                              \
    X(a1_2_3_02, .name = "a1.2.3_02")                                                                                                                                              \
    X(a1_2_3_04, .name = "a1.2.3_04") /*"No information is known about any version titled Alpha v1.2.3_03."*/                                                                      \
    X(a1_2_3_05, .name = "a1.2.3_05")                                                                                                                                              \
    X(a1_2_4_01, .name = "a1.2.4_01")                                                                                                                                              \
    X(a1_2_5, .name = "a1.2.5")                                                                                                                                                    \
    X(a1_2_6, .name = "a1.2.6")

#define LODESTONE_STAGE_BETA(X)                                                                                                                                                    \
    X(b1_0, .name = "b1.0")                                                                                                                                                        \
    X(b1_0_01, .name = "b1.0_01")                                                                                                                                                  \
    X(b1_0_2, .name = "b1.0.2")                                                                                                                                                    \
    X(b1_1, .name = "b1.1")                                                                                                                                                        \
    X(b1_1_01, .name = "b1.1_01")                                                                                                                                                  \
    X(b1_1_02, .name = "b1.1_02")                                                                                                                                                  \
    X(b1_2, .name = "b1.2")                                                                                                                                                        \
    X(b1_2_01, .name = "b1.2_01")                                                                                                                                                  \
    X(b1_2_02, .name = "b1.2_02")                                                                                                                                                  \
    X(b1_2_02_20110517, .name = "b1.2_02-20110517")                    /* HAS ZONE FILE FORMAT AND AFS */                                                                          \
    X(b1_3, .name = "b1.3", .saveFormatVersion = MCRSaveFormatVersion) /* FORMAT CHANGE */                                                                                         \
    X(b1_3_01, .name = "b1.3_01", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                       \
    X(b1_3_01_pcgamer, .name = "b1.3_01-pcgamer", .saveFormatVersion = MCRSaveFormatVersion) /*PC gamer demo */                                                                    \
    X(b1_4, .name = "b1.4", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                             \
    X(b1_4_01, .name = "b1.4_01", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                       \
    X(b1_5, .name = "b1.5", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                             \
    X(b1_5_01, .name = "b1.5_01", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                       \
    X(b1_5_02, .name = "b1.5_02", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                       \
    X(b1_6, .name = "b1.6", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                             \
    X(b1_6_1, .name = "b1.6.1", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_6_2, .name = "b1.6.2", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_6_3, .name = "b1.6.3", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_6_4, .name = "b1.6.4", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_6_5, .name = "b1.6.5", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_6_6, .name = "b1.6.6", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_7, .name = "b1.7", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                             \
    X(b1_7_01, .name = "b1.7_01", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                       \
    X(b1_7_2, .name = "b1.7.2", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_7_3, .name = "b1.7.3", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_8, .name = "b1.8", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                             \
    X(b1_8_1, .name = "b1.8.1", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                         \
    X(b1_9_pre1, .name = "b1.9-pre1", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                   \
    X(b1_9_pre2, .name = "b1.9-pre2", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                   \
    X(b1_9_pre3, .name = "b1.9-pre3", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                   \
    X(b1_9_pre4, .name = "b1.9-pre4", .saveFormatVersion = MCRSaveFormatVersion)                                                                                                   \
    X(b1_9_pre6, .name = "b1.9-pre6", .saveFormatVersion = MCRSaveFormatVersion)

#define LODESTONE_STAGE_RELEASE(X)                                                                                                                                                 \
    X(r1_0_0, .name = "1.0.0", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                                    \
    X(r1_0_1, .name = "1.0.1", .saveFormatVersion = beta::MCRSaveFormatVersion) /* SERVER-ONLY */                                                                                  \
    X(snap_11w47a, .name = "11w47a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_11w48a, .name = "11w48a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_11w49a, .name = "11w49a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_11w50a, .name = "11w50a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w01a, .name = "12w01a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(r1_1, .name = "1.1", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                                        \
    X(snap_12w03a, .name = "12w03a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w04a, .name = "12w04a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w05a, .name = "12w05a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w05b, .name = "12w05b", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w06a, .name = "12w06a", .saveFormatVersion = beta::MCRSaveFormatVersion)                                                                                              \
    X(snap_12w07a, .name = "12w07a", .saveFormatVersion = AnvilSaveFormatVersion) /* FORMAT CHANGE */                                                                              \
    X(snap_12w07b, .name = "12w07b", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                  \
    X(snap_12w08a, .name = "12w08a", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                  \
    X(r1_2, .name = "1.2", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                            \
    X(r1_2_1, .name = "1.2.1", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_2_2, .name = "1.2.2", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_2_3, .name = "1.2.3", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_2_4, .name = "1.2.4", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_2_5, .name = "1.2.5", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_3_1, .name = "1.3.1", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_3_2, .name = "1.3.2", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_4_2, .name = "1.4.2", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_4_4, .name = "1.4.4", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_4_5, .name = "1.4.5", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_4_6, .name = "1.4.6", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_4_7, .name = "1.4.7", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_5, .name = "1.5", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                            \
    X(r1_5_1, .name = "1.5.1", .saveFormatVersion = AnvilSaveFormatVersion)                                                                                                        \
    X(r1_5_2, .name = "1.5.2", .saveFormatVersion = AnvilSaveFormatVersion)

#define LODESTONE_STAGE_FLATTENED(X)                                                                                                                                               \
    X(snap_17w47a, .name = "17w47a", .dataVersion = 1451, .saveFormatVersion = release::AnvilSaveFormatVersion)                                                                    \
    X(r1_13, .name = "1.13", .dataVersion = 1519, .saveFormatVersion = release::AnvilSaveFormatVersion)

#define LODESTONE_STAGE_GAMMA(X)                                                                                                                                               \
    X(r26_1, .name = "26.1", .dataVersion = 4786, .saveFormatVersion = release::AnvilSaveFormatVersion)

#endif // LODESTONE_VERSION_VERSIONS_H
