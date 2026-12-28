#pragma once

#include <format>
#include <iterator>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace mfa::String
{
    // Formats the arguments into a new string with std::format syntax: Format("{} has {:.1f} hp", name, hp).
    // The format string is checked at compile time.
    template <typename... Args>
    [[nodiscard]]
    std::string Format(std::format_string<Args...> format, Args &&... args)
    {
        return std::format(format, std::forward<Args>(args)...);
    }

    // Appends the formatted arguments to the end of outString.
    template <typename... Args>
    void Append(std::string & outString, std::format_string<Args...> format, Args &&... args)
    {
        std::format_to(std::back_inserter(outString), format, std::forward<Args>(args)...);
    }

    // https://en.cppreference.com/w/cpp/string/byte/tolower
    [[nodiscard]]
    std::string ToLowerCase(std::string s);

    [[nodiscard]]
    std::vector<std::string> Split(std::string const & text, std::string const & separator);

} // namespace mfa::String
