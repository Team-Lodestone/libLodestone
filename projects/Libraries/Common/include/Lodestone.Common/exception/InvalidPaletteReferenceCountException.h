//
// Created by DexrnZacAttack on 1/9/26 using zPc-i2.
//
#ifndef LODESTONE_INVALIDPALETTEREFERENCECOUNTEXCEPTION_H
#define LODESTONE_INVALIDPALETTEREFERENCECOUNTEXCEPTION_H
#include <exception>

namespace lodestone::common::exception {
    class InvalidPaletteReferenceCountException : public std::exception {
      public:
        const char *what() const noexcept override { return "Invalid palette reference count"; };
    };
} // namespace lodestone::common::exception

#endif // LODESTONE_INVALIDPALETTEREFERENCECOUNTEXCEPTION_H
