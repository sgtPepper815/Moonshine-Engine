#include "pch.h"

#include <charconv>
#include <moon/render/ShaderSource.h>

namespace moon::renderer
{
namespace
{
std::string_view trim(std::string_view text)
{
    const usize first = text.find_first_not_of(" \t\r");
    if (first == std::string_view::npos)
    {
        return {};
    }
    const usize last = text.find_last_not_of(" \t\r");
    return text.substr(first, last - first + 1);
}

// True if the line contains only whitespace and comments.
bool isBlankOrComment(std::string_view line, bool& inBlockComment)
{
    line = trim(line);
    while (!line.empty())
    {
        if (inBlockComment)
        {
            const usize end = line.find("*/");
            if (end == std::string_view::npos)
            {
                return true;
            }
            inBlockComment = false;
            line = trim(line.substr(end + 2));
        }
        else if (line.starts_with("//"))
        {
            return true;
        }
        else if (line.starts_with("/*"))
        {
            inBlockComment = true;
            line = line.substr(2);
        }
        else
        {
            return false;
        }
    }
    return true;
}

// Reads a number at the start of text and removes it.
bool readNumber(std::string_view& text, u32& number)
{
    const auto [end, errorCode] = std::from_chars(text.data(), text.data() + text.size(), number);
    if (errorCode != std::errc{})
    {
        return false;
    }
    text.remove_prefix(static_cast<usize>(end - text.data()));
    return true;
}
} // namespace

std::optional<ShaderStages> splitShaderStages(std::string_view source, ShaderDiagnostic& error)
{
    // Editors on Windows like to add a UTF-8 byte order mark.
    if (source.starts_with("\xEF\xBB\xBF"))
    {
        source.remove_prefix(3);
    }

    ShaderStages stages;
    std::string* current = nullptr;
    bool inBlockComment = false;
    u32 lineNumber = 0;

    const auto fail = [&error](u32 line, std::string message) -> std::optional<ShaderStages>
    {
        error = {.line = line, .message = std::move(message)};
        return std::nullopt;
    };

    while (!source.empty())
    {
        const usize newline = source.find('\n');
        std::string_view line = source.substr(0, newline);
        source.remove_prefix(newline == std::string_view::npos ? source.size() : newline + 1);
        ++lineNumber;

        if (line.ends_with('\r'))
        {
            line.remove_suffix(1);
        }

        const std::string_view trimmed = trim(line);
        if (trimmed.starts_with("#type"))
        {
            const std::string_view type = trim(trimmed.substr(5));
            if (type == "vertex")
            {
                current = &stages.vertex;
            }
            else if (type == "fragment")
            {
                current = &stages.fragment;
            }
            else
            {
                return fail(lineNumber, std::format("Unknown shader type '{}', expected vertex or fragment", type));
            }

            if (!current->empty())
            {
                return fail(lineNumber, std::format("Shader type '{}' is defined twice", type));
            }
            // Includes the #type line itself.
            current->assign(lineNumber, '\n');
            continue;
        }

        if (current != nullptr)
        {
            current->append(line);
            current->push_back('\n');
        }
        else if (!isBlankOrComment(line, inBlockComment))
        {
            return fail(lineNumber, "Only comments are allowed before the first #type line");
        }
    }

    if (stages.vertex.empty())
    {
        return fail(0, "Missing '#type vertex'");
    }
    if (stages.fragment.empty())
    {
        return fail(0, "Missing '#type fragment'");
    }
    return stages;
}

ShaderDiagnostic parseShaderLogLine(std::string_view logLine)
{
    const std::string_view original = trim(logLine);
    std::string_view text = original;

    // AMD/Intel: "ERROR: 0:12: message"
    std::string_view severity;
    for (const std::string_view prefix : {"ERROR: ", "WARNING: "})
    {
        if (text.starts_with(prefix))
        {
            severity = prefix;
            text.remove_prefix(prefix.size());
        }
    }

    u32 sourceIndex = 0;
    u32 line = 0;
    if (readNumber(text, sourceIndex) && !text.empty() && (text.front() == '(' || text.front() == ':'))
    {
        const bool parentheses = text.front() == '(';
        text.remove_prefix(1);
        if (readNumber(text, line))
        {
            // NVIDIA: "0(12) : message", Mesa: "0:12(5): message"
            const usize colon = parentheses ? text.find(':') : text.find(": ");
            if (colon != std::string_view::npos)
            {
                return {.line = line,
                        .message = std::string(severity) + std::string(trim(text.substr(colon + 1)))};
            }
        }
    }

    return {.line = 0, .message = std::string(original)};
}

} // namespace moon::renderer
