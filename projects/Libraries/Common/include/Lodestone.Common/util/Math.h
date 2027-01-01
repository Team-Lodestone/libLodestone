//
// Created by DexrnZacAttack on 11/17/25 using zPc-i2.
//
#ifndef LODESTONE_MATH_H
#define LODESTONE_MATH_H
#include "Lodestone.Common/util/Concepts.h"
#include "Lodestone.Common/Defines.h"
#include "Lodestone.Common/util/Util.h"

#include <numbers>
#include <random>

namespace lodestone::common::util {
    namespace math {
        inline constexpr __uint128_t GOLDEN_RATIO_128 = (static_cast<__uint128_t>(0x9e3779b97f4a7c15ULL) << 64) | 0x5cedc835ULL | (static_cast<__uint128_t>(0xf39cc060ULL) << 32);

        template <std::size_t Bits>
            requires(Bits >= 1 && Bits <= 128)
        constexpr auto goldenRatio() {
            using TRet = std::conditional_t<(Bits <= 8),  uint8_t,
                         std::conditional_t<(Bits <= 16), uint16_t,
                         std::conditional_t<(Bits <= 32), uint32_t,
                         std::conditional_t<(Bits <= 64), uint64_t, __uint128_t>>>>;

            constexpr __uint128_t res = GOLDEN_RATIO_128 >> (128 - Bits);
            return static_cast<TRet>(res | 1);
        }

        template <std::unsigned_integral T> inline constexpr T GOLDEN_RATIO = goldenRatio<sizeof(T) * 8>();

        namespace detail {
            // https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function#FNV-1a_hash
            template <typename I>
                requires std::is_integral_v<I>
            constexpr I _fnv1a(const char *s, const size_t l, const I hash, const I prime) {
                // set init value to our hash so we can pass into loop directly and
                // recurse
                uint64_t h = hash;

                for (int i = 0; i < l; i++) {
                    h = (h ^ s[i]) * prime;
                }

                return h;
            }

            // https://stackoverflow.com/a/2595226
            inline constexpr void combineHash(std::size_t &seed, const std::size_t hash) { seed ^= hash + GOLDEN_RATIO<size_t> + (seed << 6) + (seed >> 2); }
        } // namespace detail

        inline std::random_device s_randomDevice;
        inline std::mt19937_64 s_random(s_randomDevice());

        inline constexpr size_t FNV1A_64_HASH = 0xcbf29ce484222325;
        inline constexpr size_t FNV1A_64_PRIME = 0x00000100000001b3;

        inline constexpr uint32_t FNV1A_32_HASH = 0x811c9dc5;
        inline constexpr uint32_t FNV1A_32_PRIME = 0x01000193;

        inline constexpr auto BASE36 = "0123456789abcdefghijklmnopqrstuvwxyz";

        constexpr int ceilDiv(const int x, const int y) { return (x + y - 1) / y; };

        constexpr uint64_t fnv1a64(const char *s, const size_t l) { return detail::_fnv1a<uint64_t>(s, l, FNV1A_64_HASH, FNV1A_64_PRIME); }

        constexpr uint32_t fnv1a32(const char *s, const size_t l) { return detail::_fnv1a<uint32_t>(s, l, FNV1A_32_HASH, FNV1A_32_PRIME); }

        constexpr uint64_t fnv1a64(const std::string_view &s) { return fnv1a64(s.data(), s.length()); }

        constexpr uint64_t fnv1a64(const char *s) { return fnv1a64(s, strlenConstexpr(s)); }

        constexpr uint32_t fnv1a32(const std::string_view &s) { return fnv1a32(s.data(), s.length()); }

        constexpr uint32_t fnv1a32(const char *s) { return fnv1a32(s, strlenConstexpr(s)); }

        inline constexpr std::size_t combineHashes(std::size_t h1, const std::size_t h2) {
            detail::combineHash(h1, h2);

            return h1;
        }

        consteval size_t constevalLog(size_t value, const size_t base) {
            if (value <= 1)
                return 0;

            size_t l = 0;
            while (value >= base) {
                value /= base;
                l++;
            }

            return l;
        }

        /** Gets a random number
         *
         * @return A random number
         */
        inline unsigned long random();

        /** Converts an integer to two's complement Base36
         *
         * @param value Integer value
         * @return String of base36 of value
         */
        std::string encodeBase36(signed_size_t value);

        inline signed_size_t decodeBase36(const std::string_view &input) { return std::stoull(input.data(), nullptr, 36); }

        constexpr float degreesToRadians(const float deg) { return deg * (std::numbers::pi / 180.0); }

        constexpr float radiansToDegrees(const float deg) { return deg * (180.0 / std::numbers::pi); }

        namespace indexing {
            template <typename I1, typename I2, typename S1> constexpr auto index2d(I1 i1, I2 i2, S1 s1) noexcept { return i2 * s1 + i1; }

            template <typename I1, typename I2, typename I3, typename S1, typename S2> constexpr auto index3d(I1 i1, I2 i2, I3 i3, S1 s1, S2 s2) noexcept {
                return (i3 * s2 + i2) * s1 + i1;
            }

            template <typename X, typename Y, typename Z, typename W, typename H> constexpr auto indexZYX(X x, Y y, Z z, W w, H h) noexcept { return index3d(x, y, z, w, h); }

            template <typename X, typename Y, typename Z, typename W, typename D> constexpr auto indexYZX(X x, Y y, Z z, W w, D d) noexcept { return index3d(x, z, y, w, d); }

            template <typename X, typename Y, typename Z, typename H, typename D> constexpr auto indexXZY(X x, Y y, Z z, H h, D d) noexcept { return index3d(y, z, x, h, d); }

            template <typename X, typename Y, typename W> constexpr auto indexYX(X x, Y y, W w) noexcept { return index2d(x, y, w); }

            template <typename X, typename Y, typename H> constexpr auto indexXY(X x, Y y, H h) noexcept { return index2d(y, x, h); }

#define INDEX_ZYX(x, y, z, w, h) (::lodestone::common::util::math::indexing::indexZYX((x), (y), (z), (w), (h)))
#define INDEX_YZX(x, y, z, w, d) (::lodestone::common::util::math::indexing::indexYZX((x), (y), (z), (w), (d)))
#define INDEX_XZY(x, y, z, h, d) (::lodestone::common::util::math::indexing::indexXZY((x), (y), (z), (h), (d)))
#define INDEX_YX(x, y, w) (::lodestone::common::util::math::indexing::indexYX((x), (y), (w)))
#define INDEX_XY(x, y, h) (::lodestone::common::util::math::indexing::indexXY((x), (y), (h)))

            template <concepts::indexed TArray>
            [[nodiscard]] constexpr uint8_t getNibble(const TArray &arr, const std::size_t idx) noexcept {
                const uint8_t b = static_cast<uint8_t>(arr[idx >> 1]);

                return static_cast<uint8_t>((idx & 1) ? (b >> 4) : (b & 0x0f));
            }

            template <concepts::indexed TArray, typename T>
            constexpr void setNibble(TArray &arr, const std::size_t idx, const T val) noexcept {
                const std::size_t i = idx >> 1;

                const uint8_t b = static_cast<uint8_t>(arr[i]);
                const uint8_t v = static_cast<uint8_t>(val) & 0x0f;
                arr[i] = static_cast<std::remove_cvref_t<decltype(arr[i])>>((idx & 1) ? ((b & 0x0f) | (v << 4)) : ((b & 0xf0) | v));
            }

#define GET_NIBBLE(arr, idx) (::lodestone::common::util::math::indexing::getNibble((arr), (idx)))
#define SET_NIBBLE(arr, idx, val) (::lodestone::common::util::math::indexing::setNibble((arr), (idx), (val)))
        } // namespace indexing
    } // namespace math

    namespace string {
        template <typename TChar> inline constexpr std::array<TChar, 7> g_whitespaceChars{TChar(' '), TChar('\t'), TChar('\n'), TChar('\r'), TChar('\v'), TChar('\f'), TChar('\0')};

        template <typename TChar> inline constexpr std::basic_string<TChar> g_whitespace(g_whitespaceChars<TChar>.data(), 7);

        /** constexpr compatible string */
        template <typename TChar, std::size_t Size> struct BasicFixedString {
            TChar data[Size]{};

            constexpr explicit(false) BasicFixedString(const TChar (&str)[Size]) { std::copy_n(str, Size, data); }

            constexpr explicit(false) operator const TChar *() const { return data; }
        };

        template <std::size_t Size> using FixedString = BasicFixedString<char, Size>;

        template <typename TString = std::string_view> constexpr TString trimLeft(const TString &s, const std::type_identity_t<TString> &chars) {
            const auto pos = s.find_first_not_of(chars);
            return pos == TString::npos ? TString{} : s.substr(pos);
        }

        template <typename TString = std::string_view> constexpr TString trimLeft(const TString &s) { return trimLeft(s, g_whitespace<typename TString::value_type>); }

        template <typename TString = std::string_view> constexpr TString trimRight(const TString &s, const std::type_identity_t<TString> &chars) {
            const auto pos = s.find_last_not_of(chars);
            return pos == TString::npos ? TString{} : s.substr(0, pos + 1);
        }

        template <typename TString = std::string_view> constexpr TString trimRight(const TString &s) { return trimRight(s, g_whitespace<typename TString::value_type>); }

        template <typename TString = std::string_view> constexpr TString trim(const TString &s, const std::type_identity_t<TString> &chars) {
            return trimLeft(trimRight(s, chars), chars);
        }

        template <typename TString = std::string_view> constexpr TString trim(const TString &s) { return trim(s, g_whitespace<typename TString::value_type>); }

        constexpr bool isEmptyOrWhitespace(const std::string_view &sv) { return sv.find_first_not_of(" \t\n\r\f\v") == std::string_view::npos; }
    }; // namespace string

} // namespace lodestone::common::util

constexpr uint64_t operator""_hash(const char *s, const size_t l) { return lodestone::common::util::math::fnv1a64(s, l); }

#endif // LODESTONE_MATH_H