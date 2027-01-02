//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_WRITABLE_H
#define LODESTONE_WRITABLE_H

namespace lodestone::conversion::io::types {
    template <typename W, typename WO = void, typename WR = void> class Writable {
      public:
        using WriteOptions = WO;
        using WriteOptionsParam = std::remove_reference_t<WO> &;

        virtual ~Writable() = default;

        virtual lodestone::common::safety::Result<WR> write(W obj, WriteOptionsParam options) const = 0;
    };

    template <typename W, typename WR> class Writable<W, void, WR> {
      public:
        using WriteOptions = void;

        virtual ~Writable() = default;

        virtual lodestone::common::safety::Result<WR> write(W obj) const = 0;
    };
} // namespace lodestone::conversion::io::types

#endif // LODESTONE_WRITABLE_H
