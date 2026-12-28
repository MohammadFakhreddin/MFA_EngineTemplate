#pragma once

#include "BedrockPlatforms.hpp"
#include "BedrockString.hpp"

#include <concepts>
#include <format>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

// Logging with std::format syntax: MFA_LOG_INFO("Loaded {} in {:.2f} ms", name, ms).
// Every message carries the caller's file, line and function. Format strings are checked at compile time.
namespace mfa::Log
{
    enum class Level
    {
        Debug,
        Info,
        Warn,
        Error
    };

    // Wraps the format string so the caller's source location can be captured with a default
    // argument, which a variadic function cannot have after its parameter pack.
    template <typename... Args>
    struct FormatWithLocation
    {
        std::format_string<Args...> format;
        std::source_location location;

        template <typename T>
            requires std::convertible_to<T const &, std::string_view>
        consteval FormatWithLocation(
            T const & format_,
            std::source_location const location_ = std::source_location::current()
        )
            : format(format_)
            , location(location_)
        {}
    };

    template <typename... Args>
    using FormatString = FormatWithLocation<std::type_identity_t<Args>...>;

    // Prints one message. Error messages also stop a debug build (assert) so the debugger breaks on them.
    void Write(Level level, std::source_location const & location, std::string_view message);

    // Prints one message without the debug-build stop, for messages that are followed by a throw.
    void Print(Level level, std::source_location const & location, std::string_view message);

    template <typename... Args>
    void Debug(FormatString<Args...> format, Args &&... args)
    {
        Write(Level::Debug, format.location, std::format(format.format, std::forward<Args>(args)...));
    }

    template <typename... Args>
    void Info(FormatString<Args...> format, Args &&... args)
    {
        Write(Level::Info, format.location, std::format(format.format, std::forward<Args>(args)...));
    }

    template <typename... Args>
    void Warn(FormatString<Args...> format, Args &&... args)
    {
        Write(Level::Warn, format.location, std::format(format.format, std::forward<Args>(args)...));
    }

    template <typename... Args>
    void Error(FormatString<Args...> format, Args &&... args)
    {
        Write(Level::Error, format.location, std::format(format.format, std::forward<Args>(args)...));
    }

} // namespace mfa::Log

// The macros are kept so that debug logs (and their arguments) are compiled out of release builds.
#ifdef MFA_DEBUG
    #define MFA_LOG_DEBUG(...)      mfa::Log::Debug(__VA_ARGS__)
#else
    #define MFA_LOG_DEBUG(...)      ((void)0)
#endif

#define MFA_LOG_INFO(...)           mfa::Log::Info(__VA_ARGS__)
#define MFA_LOG_WARN(...)           mfa::Log::Warn(__VA_ARGS__)
#define MFA_LOG_ERROR(...)          mfa::Log::Error(__VA_ARGS__)
