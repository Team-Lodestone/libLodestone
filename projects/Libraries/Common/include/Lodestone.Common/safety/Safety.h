//
// Created by zach on 11/9/26.
//

#ifndef LODESTONE_SAFETY_H
#define LODESTONE_SAFETY_H

#include <expected>
#include <memory>
#include <source_location>
#include <vector>

namespace lodestone::common::safety {
    //One alternative I came up with for this was a simple struct that has a message and a type, with the type being a heap allocated singleton stored and accessed via its pointer.
    //This however, is not so flexible, and would require some jank to be easily usable during development.
    /** This is about the closest thing we will get to a common "error" that can span many different types.
     * However, construction is done on the heap, oof.
     *
     * We should stray away from using this when possible... However, it will stay our go-to to maintain flexibility during development.
     * If anyone has any ideas on how to better go about this, let us know.
     */
    using ExceptionReference = std::shared_ptr<const std::exception>;

    /** Alias for std::expected with a default error type */
    template<class TValue, class TError = ExceptionReference>
    using Result = std::expected<TValue, TError>;

    /** Alias for std::expected with no value */
    template<class TError = ExceptionReference>
    using Status = std::expected<void, TError>;

    /** Intended to act like std::expected, but with the ability to a value, an error, both, or none at all. */
    template<class TValue, class TError>
    struct [[nodiscard]] Outcome {
        std::optional<TValue> value;
        std::optional<TError> error;

        [[nodiscard]] bool isEmpty()   const noexcept { return !value && !error; }
        [[nodiscard]] bool isOk()      const noexcept { return  value && !error; }
        [[nodiscard]] bool isFailure() const noexcept { return !value &&  error; }
        [[nodiscard]] bool isPartial() const noexcept { return  value &&  error; }

        static Outcome ok(TValue v)           { return {std::move(v), std::nullopt}; }
        static Outcome failed(TError e)       { return {std::nullopt, std::move(e)}; }
        static Outcome partial(TValue v, TError e) { return {std::move(v), std::move(e)}; }
    };

    template<class Ex, class... Args>
    requires std::derived_from<Ex, std::exception> && std::constructible_from<Ex, Args...>
    [[nodiscard]] std::unexpected<ExceptionReference> fail(Args&&... args) {
        return std::unexpected<ExceptionReference>(
            std::make_shared<Ex>(std::forward<Args>(args)...));
    }

    class AggregateException final : public std::exception {
        std::vector<std::shared_ptr<const std::exception>> m_innerExceptions;
        std::string m_message;

    public:
        explicit AggregateException(std::vector<std::shared_ptr<const std::exception>> errors, std::string message = {})
            : m_innerExceptions(std::move(errors)),
              m_message(message.empty()
                            ? "One or more errors occurred (" + std::to_string(m_innerExceptions.size()) + ")"
                            : std::move(message)) {}

        const char* what() const noexcept override {
            return m_message.c_str();
        }

        [[nodiscard]] const std::vector<std::shared_ptr<const std::exception>>& innerExceptions() const noexcept {
            return m_innerExceptions;
        }
    };

    struct NotImplementedException final : std::exception {
        std::string name;
        std::string msg;

        [[deprecated("This function is not implemented.")]]
        explicit NotImplementedException(const std::string &name) : name(name), msg("Not implemented: " + this->name) {
        }

        [[deprecated("This function is not implemented.")]]
        constexpr explicit NotImplementedException(const std::source_location location = std::source_location::current()) : NotImplementedException(location.function_name()) {
        }

        const char *what() const noexcept override {
            return msg.c_str();
        }
    };

}

#endif //LODESTONE_SAFETY_H
