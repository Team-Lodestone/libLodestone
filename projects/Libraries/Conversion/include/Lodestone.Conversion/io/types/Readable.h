//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_READABLE_H
#define LODESTONE_READABLE_H

namespace lodestone::conversion::io::types {
    template <typename R, typename RO = void> class Readable {
      public:
        using ReadOptions = std::remove_cvref_t<RO>;
        using ReadOptionsParam = std::remove_reference_t<RO> &;

        virtual ~Readable() = default;

        virtual lodestone::common::safety::Result<R> read(ReadOptionsParam options) const = 0;
    };

    template <typename R> class Readable<R, void> {
      public:
        virtual ~Readable() = default;

        virtual lodestone::common::safety::Result<R> read() const = 0;
    };
} // namespace lodestone::conversion::io::types

#endif // LODESTONE_READABLE_H
