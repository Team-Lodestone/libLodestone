//
// Created by DexrnZacAttack on 2/14/26 using zPc-i2.
//
#ifndef LODESTONE_READABLE_H
#define LODESTONE_READABLE_H

namespace lodestone::conversion::io::types {
    template <typename R, typename RO = void>
    class Readable {
    public:
        using ReadOptions = RO;

        virtual ~Readable() = default;

        virtual lodestone::common::safety::Result<R> read(RO& options) const = 0;
    };
}

#endif // LODESTONE_READABLE_H
