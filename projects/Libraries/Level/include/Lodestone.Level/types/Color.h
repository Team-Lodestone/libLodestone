//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//

#ifndef LODESTONE_COLOR_H
#define LODESTONE_COLOR_H

#include <Lodestone.Common/string/StringSerializable.h>
#include <cassert>
#include <format>
#include <functional>
#include <ranges>

namespace lodestone::level::types {
    struct Color : public common::string::StringSerializable {
        unsigned char r, g, b, a;

        constexpr Color(const unsigned char r, const unsigned char g,
                        const unsigned char b, const unsigned char a = 0xFF)
            : r(r), g(g), b(b), a(a) {}

        struct PixelFormat {
            enum class EPixelType {
                RED,
                GREEN,
                BLUE,
                ALPHA
            };

            EPixelType type;
            int bits;
        };

        static constexpr std::initializer_list<PixelFormat> RGB888 = {
            PixelFormat{PixelFormat::EPixelType::RED, 8},
            PixelFormat{PixelFormat::EPixelType::GREEN, 8},
            PixelFormat{PixelFormat::EPixelType::BLUE, 8}
        };

        static constexpr std::initializer_list<PixelFormat> BIG_RGB888 = {
            PixelFormat{PixelFormat::EPixelType::BLUE, 8},
            PixelFormat{PixelFormat::EPixelType::GREEN, 8},
            PixelFormat{PixelFormat::EPixelType::RED, 8}
        };

        static constexpr Color fromInteger(const size_t value, const std::initializer_list<PixelFormat> pixels)  {
            Color col(0, 0, 0, 0xFF);

            size_t read = 0;
            for (const auto [type, bits] : pixels) {
                const size_t mask = (1u << bits) - 1;
                const size_t v = value >> (read);

                col.setFromPixelType(type, v & mask);

                read += bits;
            }

            return col;
        }

        constexpr size_t toInteger(const std::initializer_list<PixelFormat> pixels) const {
            size_t value = 0;

            size_t read = 0;
            for (const auto [type, bits] : pixels) {
                const size_t mask = (1u << bits) - 1;

                value |= (this->getFromPixelType(type) & mask) << (read);

                read += bits;
            }

            return value;
        }


        constexpr uint32_t toRGB888() const {
            return this->toInteger(RGB888);
        }

        constexpr uint32_t toBigRGB888() const {
            return this->toInteger(BIG_RGB888);
        }

        static constexpr Color fromRGB888(const uint32_t value) {
            return fromInteger(value, RGB888);
        }

        static constexpr Color fromBigRGB888(const uint32_t value) {
            return fromInteger(value, BIG_RGB888);
        }

        constexpr void setFromPixelType(const PixelFormat::EPixelType type, const char value) {
            switch (type) {
            case PixelFormat::EPixelType::RED:
                this->r = value;
                return;
            case PixelFormat::EPixelType::GREEN:
                this->g = value;
                return;
            case PixelFormat::EPixelType::BLUE:
                this->b = value;
                return;
            case PixelFormat::EPixelType::ALPHA:
                this->a = value;
                return;
            }
        }

        constexpr char getFromPixelType(const PixelFormat::EPixelType type) const {
            switch (type) {
                case PixelFormat::EPixelType::RED: return this->r;
                case PixelFormat::EPixelType::GREEN: return this->g;
                case PixelFormat::EPixelType::BLUE: return this->b;
                case PixelFormat::EPixelType::ALPHA: return this->a;
            }

            assert(false && "Unknown EPixelType");
            std::unreachable();
        }

        constexpr explicit(false) operator unsigned char *() { return &r; }
        constexpr explicit(false) operator const unsigned char *() const { return &r; }

        std::string toString() const override {
            return std::format("Color[r={}, g={}, b={}, a={}]", r, g, b, a);
        };

        constexpr bool operator==(const Color &rhs) const {
            return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
        }

        constexpr Color operator+(const int v) const {
            return {static_cast<unsigned char>(r + v),
                    static_cast<unsigned char>(g + v),
                    static_cast<unsigned char>(b + v),
                    static_cast<unsigned char>(a + v)};
        }

        constexpr Color operator-(const int v) const {
            return {static_cast<unsigned char>(r - v),
                    static_cast<unsigned char>(g - v),
                    static_cast<unsigned char>(b - v),
                    static_cast<unsigned char>(a - v)};
        }

        constexpr Color operator*(const int v) const {
            return {static_cast<unsigned char>(r * v),
                    static_cast<unsigned char>(g * v),
                    static_cast<unsigned char>(b * v),
                    static_cast<unsigned char>(a * v)};
        }

        constexpr Color operator/(const int v) const {
            return {static_cast<unsigned char>(r / v),
                    static_cast<unsigned char>(g / v),
                    static_cast<unsigned char>(b / v),
                    static_cast<unsigned char>(a / v)};
        }

        constexpr Color operator+(const Color &rhs) const {
            return {static_cast<unsigned char>(r + rhs.r),
                    static_cast<unsigned char>(g + rhs.g),
                    static_cast<unsigned char>(b + rhs.b),
                    static_cast<unsigned char>(a + rhs.a)};
        }

        constexpr Color operator-(const Color &rhs) const {
            return {static_cast<unsigned char>(r - rhs.r),
                    static_cast<unsigned char>(g - rhs.g),
                    static_cast<unsigned char>(b - rhs.b),
                    static_cast<unsigned char>(a - rhs.a)};
        }

        constexpr Color operator*(const Color &rhs) const {
            return {static_cast<unsigned char>(r * rhs.r),
                    static_cast<unsigned char>(g * rhs.g),
                    static_cast<unsigned char>(b * rhs.b),
                    static_cast<unsigned char>(a * rhs.a)};
        }

        constexpr Color operator/(const Color &rhs) const {
            return {static_cast<unsigned char>(r / rhs.r),
                    static_cast<unsigned char>(g / rhs.g),
                    static_cast<unsigned char>(b / rhs.b),
                    static_cast<unsigned char>(a / rhs.a)};
        }
    };
} // namespace lodestone::level::types

template <> struct std::hash<lodestone::level::types::Color> {
    size_t operator()(const lodestone::level::types::Color &v) const noexcept {
        // we can just combine it into an int lol
        return (v.r << 24) | (v.g << 16) | (v.b << 8) | (v.a);
    }
};

#endif