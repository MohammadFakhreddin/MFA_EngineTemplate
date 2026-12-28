// Tests for bedrock's string formatting, logging and crash macros.

#include "BedrockAssert.hpp"
#include "BedrockLog.hpp"
#include "BedrockString.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <string_view>

namespace
{
    int failures = 0;

    void Check(bool const condition, char const * what)
    {
        if (condition == false)
        {
            std::printf("FAILED: %s\n", what);
            ++failures;
        }
    }

    void FormatsArguments()
    {
        Check(mfa::String::Format("{} has {} hp", "tank", 100) == "tank has 100 hp", "Format with arguments");
        Check(mfa::String::Format("{:.2f}", 3.14159) == "3.14", "Format with a precision");
        Check(mfa::String::Format("{{literal}}") == "{literal}", "Format escapes braces");
        Check(mfa::String::Format("{}", std::string_view{"view"}) == "view", "Format a string_view");
    }

    // The old printf-style macros wrote into a 1024-byte buffer: longer text was cut off or read past the buffer.
    void KeepsLongText()
    {
        std::string const longText(5000, 'x');
        auto const formatted = mfa::String::Format("[{}]", longText);
        Check(formatted.size() == longText.size() + 2, "Format keeps text longer than 1024 characters");
        Check(formatted.back() == ']', "Format keeps the end of long text");
    }

    void AppendsToString()
    {
        std::string text = "a";
        mfa::String::Append(text, "-{}-{}", 1, "b");
        mfa::String::Append(text, "{}", std::string(3000, 'y'));
        Check(text.starts_with("a-1-b") && text.size() == 5 + 3000, "Append adds to the end");
    }

    void CrashThrowsFormattedMessage()
    {
        try
        {
            MFA_CRASH("crash {} {}", "code", 7);
            Check(false, "MFA_CRASH throws");
        }
        catch (std::runtime_error const & error)
        {
            Check(std::string(error.what()) == "crash code 7", "MFA_CRASH throws the formatted message");
        }

        try
        {
            MFA_NOT_IMPLEMENTED_YET("Tests");
            Check(false, "MFA_NOT_IMPLEMENTED_YET throws");
        }
        catch (std::runtime_error const & error)
        {
            Check(std::string(error.what()) == "Method not implemented by Tests", "MFA_NOT_IMPLEMENTED_YET message");
        }
    }

    void SplitsAndLowers()
    {
        auto const parts = mfa::String::Split("a,b,c", ",");
        Check(parts.size() == 3 && parts[0] == "a" && parts[2] == "c", "Split");
        Check(mfa::String::ToLowerCase("MiXeD") == "mixed", "ToLowerCase");
    }
} // namespace

int main()
{
    FormatsArguments();
    KeepsLongText();
    AppendsToString();
    CrashThrowsFormattedMessage();
    SplitsAndLowers();
    MFA_LOG_INFO("Log with {} and {:.1f}", "text", 2.5f);
    MFA_LOG_INFO("Long log: {}", std::string(2000, 'z'));

    std::printf("%s: %d failure(s)\n", failures == 0 ? "PASSED" : "FAILED", failures);
    return failures == 0 ? 0 : 1;
}
