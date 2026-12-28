#include "BedrockLog.hpp"

#include <cassert>
#include <cstdio>

#if __has_include(<print>)
    #include <print>
#endif

namespace mfa::Log
{
    void Print(Level const level, std::source_location const & location, std::string_view const message)
    {
        static constexpr char const * levelNames[] = {"DEBUG", "INFO", "WARN", "ERROR"};

        static constexpr std::string_view layout =
            "\n-----------{}------------\nFile: {}\nLine: {}\nFunction: {}\n{}\n---------------------------\n";
#if defined(__cpp_lib_print)
        std::print(stdout, layout, levelNames[static_cast<int>(level)], location.file_name(), location.line(),
                   location.function_name(), message);
#else
        // GCC 13 has std::format but not std::print.
        std::string const output = std::format(layout, levelNames[static_cast<int>(level)], location.file_name(),
                                               location.line(), location.function_name(), message);
        std::fwrite(output.data(), 1, output.size(), stdout);
#endif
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
