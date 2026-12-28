#include "BedrockLog.hpp"

#include <cassert>
#include <cstdio>
#include <print>

namespace mfa::Log
{
    void Print(Level const level, std::source_location const & location, std::string_view const message)
    {
        static constexpr char const * levelNames[] = {"DEBUG", "INFO", "WARN", "ERROR"};

        std::print(
            stdout,
            "\n-----------{}------------\nFile: {}\nLine: {}\nFunction: {}\n{}\n---------------------------\n",
            levelNames[static_cast<int>(level)],
            location.file_name(),
            location.line(),
            location.function_name(),
            message
        );
        if (level == Level::Error)
        {
            std::fflush(stdout);
        }
    }

    void Write(Level const level, std::source_location const & location, std::string_view const message)
    {
        Print(level, location, message);
#ifdef MFA_DEBUG
        if (level == Level::Error)
        {
            assert(false);
        }
#endif
    }

} // namespace mfa::Log
