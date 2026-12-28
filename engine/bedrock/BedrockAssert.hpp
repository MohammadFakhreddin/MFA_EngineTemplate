#pragma once

#include "BedrockPlatforms.hpp"
#include "BedrockLog.hpp"

#include <stdio.h>
#include <stdexcept>
#include <cassert>
#include <format>
#include <source_location>
#include <string>

#ifdef __PLATFORM_WIN__

#if defined(_MSC_VER)
#define MFA_ASSUME(condition)           __assume(condition)
#elif defined(__GNUC__) || defined(__clang__)
#define MFA_ASSUME(condition)           do { if (!(condition)) __builtin_unreachable(); } while (false)
#else
#define MFA_ASSUME(condition)
#endif

#ifdef MFA_DEBUG
#define MFA_ASSERT(condition)           assert(condition); MFA_ASSUME(condition)
#else
#define MFA_ASSERT(condition)           MFA_ASSUME(condition)
#endif

#define MFA_REQUIRE(condition)          if(!(condition)) {MFA_CRASH("Condition failed");}; MFA_ASSUME(condition)



#else

#define MFA_ASSUME(condition)

#ifdef MFA_DEBUG
#define MFA_ASSERT(condition)           assert(condition);
#else
#define MFA_ASSERT(condition)           
#endif

#define MFA_REQUIRE(condition)          if(!(condition)) {MFA_CRASH("Condition failed");};



#endif

// Logs the formatted message as an error and throws it as std::runtime_error, on every platform and build type:
// MFA_CRASH("Missing file {}", path).
#define MFA_CRASH(...)                                                                                  \
    do {                                                                                                \
        std::string const mfaCrashMessage_ = std::format(__VA_ARGS__);                                  \
        mfa::Log::Print(mfa::Log::Level::Error, std::source_location::current(), mfaCrashMessage_);     \
        throw std::runtime_error(mfaCrashMessage_);                                                     \
    } while (false)

#define MFA_NOT_IMPLEMENTED_YET(who)    MFA_CRASH("Method not implemented by {}", who)

bool constexpr MFA_VERIFY(bool const condition) {
    if (condition) {
        return true;
    }
#ifdef MFA_DEBUG
    throw std::runtime_error("Condition failed");
#endif
    return false;
}

namespace mfa::Assert {} // namespace mfa::Assert
