#pragma once
#include <moon/Core.h>

#include <optional>
#include <string>
#include <string_view>

// Text processing for shader files, needs no OpenGL.
namespace moon::renderer
{

struct ShaderStages
{
    // Each stage is padded with empty lines, so that its line numbers match the ones in the file.
    std::string vertex;
    std::string fragment;
};

struct ShaderDiagnostic
{
    u32 line = 0; // 1-based, 0 if unknown
    std::string message;
};

// Splits a file at its "#type vertex" and "#type fragment" lines.
// Returns an empty optional and fills error if the file is malformed.
std::optional<ShaderStages> splitShaderStages(std::string_view source, ShaderDiagnostic& error);

// Extracts the line number from one line of a driver's info log (NVIDIA, Mesa, AMD/Intel).
// Unknown formats are returned unchanged with line 0.
ShaderDiagnostic parseShaderLogLine(std::string_view logLine);

} // namespace moon::renderer
