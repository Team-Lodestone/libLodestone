//
// Created by DexrnZacAttack on 10/14/25 using zPc-i2.
//
#ifndef LODESTONE_INDEXING_H
#define LODESTONE_INDEXING_H

namespace lodestone::common::indexing {
    template <typename I1, typename I2, typename S1>
    constexpr auto index2d(I1 i1, I2 i2, S1 s1) noexcept {
        return i2 * s1 + i1;
    }

    template <typename I1, typename I2, typename I3, typename S1, typename S2>
    constexpr auto index3d(I1 i1, I2 i2, I3 i3, S1 s1, S2 s2) noexcept {
        return (i3 * s2 + i2) * s1 + i1;
    }

    template <typename X, typename Y, typename Z, typename W, typename H>
    constexpr auto indexZYX(X x, Y y, Z z, W w, H h) noexcept {
        return index3d(x, y, z, w, h);
    }

    template <typename X, typename Y, typename Z, typename W, typename D>
    constexpr auto indexYZX(X x, Y y, Z z, W w, D d) noexcept {
        return index3d(x, z, y, w, d);
    }

    template <typename X, typename Y, typename Z, typename H, typename D>
    constexpr auto indexXZY(X x, Y y, Z z, H h, D d) noexcept {
        return index3d(y, z, x, h, d);
    }

    template <typename X, typename Y, typename W>
    constexpr auto indexYX(X x, Y y, W w) noexcept {
        return index2d(x, y, w);
    }

    template <typename X, typename Y, typename H>
    constexpr auto indexXY(X x, Y y, H h) noexcept {
        return index2d(y, x, h);
    }

#define INDEX_ZYX(x, y, z, w, h) (::lodestone::common::indexing::indexZYX((x), (y), (z), (w), (h)))
#define INDEX_YZX(x, y, z, w, d) (::lodestone::common::indexing::indexYZX((x), (y), (z), (w), (d)))
#define INDEX_XZY(x, y, z, h, d) (::lodestone::common::indexing::indexXZY((x), (y), (z), (h), (d)))
#define INDEX_YX(x, y, w)        (::lodestone::common::indexing::indexYX((x), (y), (w)))
#define INDEX_XY(x, y, h)        (::lodestone::common::indexing::indexXY((x), (y), (h)))

// https://stackoverflow.com/a/34165114
#define GET_NIBBLE(ary, idx)                                                   \
    (idx % 2 ? /* if odd */ ary[idx / 2] & 0xf0 >> 4                           \
             : /* if even */ ary[idx / 2] & 0x0f)
#define SET_NIBBLE(ary, idx, val)                                              \
    (idx % 2 ? ary[idx / 2] = (ary[idx / 2] & 0x0f) | ((val & 0x0f) << 4)      \
             : ary[idx / 2] = (ary[idx / 2] & 0xf0) | (val & 0x0f))

} // namespace lodestone::common

#endif // LODESTONE_INDEXING_H