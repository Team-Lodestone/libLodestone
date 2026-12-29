//
// Created by DexrnZacAttack on 11/17/25 using zPc-i2.
//
#ifndef LODESTONE_MATH_H
#define LODESTONE_MATH_H
#include "Lodestone.Common/Defines.h"
#include "Lodestone.Common/util/Util.h"

#include <cstring>
#include <random>
#include <numbers>

namespace lodestone::common::util {
    class Math {//TODO move to namespace instead of class
    private:
        // https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function#FNV-1a_hash
        template <typename I>
        requires std::is_integral_v<I>
        static constexpr I _fnv1a(const char *s, const size_t l, const I hash, const I prime) {
            // set init value to our hash so we can pass into loop directly and
            // recurse
            uint64_t h = hash;

            for (int i = 0; i < l; i++) {
                h = (h ^ s[i]) * prime;
            }

            return h;
        }

    public:
        Math() = delete;

        static std::random_device s_randomDevice;
        static std::mt19937_64 s_random;

        static constexpr size_t FNV1A_64_HASH = 0xcbf29ce484222325;
        static constexpr size_t FNV1A_64_PRIME = 0x00000100000001b3;

        static constexpr uint32_t FNV1A_32_HASH = 0x811c9dc5;
        static constexpr uint32_t FNV1A_32_PRIME = 0x01000193;

        static constexpr auto BASE36 = "0123456789abcdefghijklmnopqrstuvwxyz";

        static constexpr int ceilDiv(const int x, const int y) {
            return (x + y - 1) / y;
        };

        static constexpr uint64_t fnv1a64(const char *s, const size_t l) {
            return _fnv1a<uint64_t>(s, l, FNV1A_64_HASH, FNV1A_64_PRIME);
        }

        static constexpr uint32_t fnv1a32(const char *s, const size_t l) {
            return _fnv1a<uint32_t>(s, l, FNV1A_32_HASH, FNV1A_32_PRIME);
        }

        static constexpr uint64_t fnv1a64(const std::string_view &s) {
            return fnv1a64(s.data(), s.length());
        }

        static constexpr uint64_t fnv1a64(const char *s) {
            return fnv1a64(s, Util::strlenConstexpr(s));
        }

        static constexpr uint32_t fnv1a32(const std::string_view &s) {
            return fnv1a32(s.data(), s.length());
        }

        static constexpr uint32_t fnv1a32(const char *s) {
            return fnv1a32(s, Util::strlenConstexpr(s));
        }

        static consteval size_t constevalLog(size_t value, const size_t base) {
            if (value <= 1) return 0;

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
        static unsigned long random();

        /** Converts an integer to two's complement Base36
         *
         * @param value Integer value
         * @return String of base36 of value
         */
        static std::string encodeBase36(signed_size_t value);

        static signed_size_t decodeBase36(const std::string_view &input) {
            return std::stoull(input.data(), nullptr, 36);
        }

        static constexpr float degreesToRadians(const float deg) {
            return deg * (std::numbers::pi / 180.0);
        }

        static constexpr float radiansToDegrees(const float deg) {
            return deg * (180.0 / std::numbers::pi);
        }
    };

    namespace string {
        template <typename TChar>
        static constexpr std::array<TChar, 7> g_whitespaceChars {
            TChar(' '), TChar('\t'), TChar('\n'), TChar('\r'), TChar('\v'), TChar('\f'), TChar('\0')
        };

        template <typename TChar>
        static constexpr std::basic_string<TChar> g_whitespace(g_whitespaceChars<TChar>.data(), 7);

        /** constexpr compatible string */
        template <typename TChar, std::size_t Size>
        struct BasicFixedString {
            TChar data[Size]{};

            constexpr BasicFixedString(const TChar (&str)[Size]) {
                std::copy_n(str, Size, data);
            }

            constexpr operator const TChar*() const { return data; }
        };

        template <std::size_t Size>
        using FixedString = BasicFixedString<char, Size>;

        template <typename TString = std::string_view>
        constexpr static TString trimLeft(const TString &s, const std::type_identity_t<TString> &chars)
        {
            const auto pos = s.find_first_not_of(chars);
            return pos == TString::npos ? TString{} : s.substr(pos);
        }

        template <typename TString = std::string_view>
        constexpr static TString trimLeft(const TString &s) { return trimLeft(s, g_whitespace<typename TString::value_type>); }

        template <typename TString = std::string_view>
        constexpr static TString trimRight(const TString &s, const std::type_identity_t<TString> &chars)
        {
            const auto pos = s.find_last_not_of(chars);
            return pos == TString::npos ? TString{} : s.substr(0, pos + 1);
        }

        template <typename TString = std::string_view>
        constexpr static TString trimRight(const TString &s) { return trimRight(s, g_whitespace<typename TString::value_type>); }

        template <typename TString = std::string_view>
        constexpr static TString trim(const TString &s, const std::type_identity_t<TString> &chars)
        {
            return trimLeft(trimRight(s, chars), chars);
        }

        template <typename TString = std::string_view>
        constexpr static TString trim(const TString &s) { return trim(s, g_whitespace<typename TString::value_type>); }

        static constexpr bool isEmptyOrWhitespace(const std::string_view &sv) {
            return sv.find_first_not_of(" \t\n\r\f\v") == std::string_view::npos;
        }
    };

} // namespace lodestone::common::util

constexpr uint64_t operator""_hash(const char *s, const size_t l) {
    return lodestone::common::util::Math::fnv1a64(s, l);
}

#endif // LODESTONE_MATH_H