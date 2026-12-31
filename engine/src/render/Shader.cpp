#include "pch.h"

#include "render/GlContext.h"
#include "render/GlDebug.h"

#include <fstream>
#include <glad/gl.h>
#include <iterator>
#include <moon/Assert.h>
#include <moon/render/Shader.h>
#include <moon/render/ShaderSource.h>
#include <moon/utility/Logger.h>

namespace moon::renderer
{
namespace
{
std::string_view lineOf(std::string_view source, u32 number)
{
    for (u32 i = 1; i < number && !source.empty(); ++i)
    {
        const usize newline = source.find('\n');
        source.remove_prefix(newline == std::string_view::npos ? source.size() : newline + 1);
    }
    return source.substr(0, source.find('\n'));
}

// Prints "file(line): message", which IDEs turn into a link, followed by the source line.
void logDiagnostic(std::string_view name, const ShaderDiagnostic& diagnostic, std::string_view source)
{
    if (diagnostic.line == 0)
    {
        MOON_LOG_ERROR(RENDER, "{}: {}", name, diagnostic.message);
        return;
    }
    MOON_LOG_ERROR(RENDER, "{}({}): {}", name, diagnostic.line, diagnostic.message);
    if (!source.empty())
    {
        MOON_LOG_ERROR(RENDER, "    {:4} | {}", diagnostic.line, lineOf(source, diagnostic.line));
    }
}

void logInfoLog(std::string_view name, std::string_view infoLog, std::string_view source)
{
    while (!infoLog.empty())
    {
        const usize newline = infoLog.find('\n');
        const std::string_view line = infoLog.substr(0, newline);
        infoLog.remove_prefix(newline == std::string_view::npos ? infoLog.size() : newline + 1);

        // NVIDIA starts linker logs with a "Fragment info" header and a line of dashes.
        const bool isHeader = line.ends_with(" info") || line.find_first_not_of('-') == std::string_view::npos;
        if (!isHeader)
        {
            logDiagnostic(name, parseShaderLogLine(line), source);
        }
    }
}

// Returns 0 on failure.
GLuint compileStage(GLenum type, const std::string& source, std::string_view name)
{
    const GLuint shader = glCreateShader(type);
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_TRUE)
    {
        return shader;
    }

    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    std::string infoLog(static_cast<usize>(length), '\0');
    GLsizei written = 0;
    glGetShaderInfoLog(shader, length, &written, infoLog.data());
    infoLog.resize(static_cast<usize>(written));

    MOON_LOG_ERROR(RENDER, "Could not compile {} shader of '{}'", type == GL_VERTEX_SHADER ? "vertex" : "fragment",
                   name);
    logInfoLog(name, infoLog, source);
    glDeleteShader(shader);
    return 0;
}

// Returns 0 on failure.
GLuint linkProgram(GLuint vertex, GLuint fragment, std::string_view name)
{
    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDetachShader(program, vertex);
    glDetachShader(program, fragment);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success == GL_TRUE)
    {
        return program;
    }

    GLint length = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    std::string infoLog(static_cast<usize>(length), '\0');
    GLsizei written = 0;
    glGetProgramInfoLog(program, length, &written, infoLog.data());
    infoLog.resize(static_cast<usize>(written));

    MOON_LOG_ERROR(RENDER, "Could not link shader '{}'", name);
    // Linker messages refer to no particular line.
    logInfoLog(name, infoLog, {});
    glDeleteProgram(program);
    return 0;
}
} // namespace

std::unique_ptr<Shader> Shader::loadFromFile(const std::filesystem::path& path)
{
    const std::string name = path.generic_string();
    std::ifstream file(path, std::ios::binary);
    if (!file)
    {
        MOON_LOG_ERROR(RENDER, "Could not open shader file '{}'", name);
        return nullptr;
    }

    const std::string source{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    return loadFromSource(source, name);
}

std::unique_ptr<Shader> Shader::loadFromSource(std::string_view source, std::string_view name)
{
    ShaderDiagnostic error;
    const std::optional<ShaderStages> stages = splitShaderStages(source, error);
    if (!stages)
    {
        logDiagnostic(name, error, source);
        return nullptr;
    }

    if (!internal::isOpenGLAlive())
    {
        MOON_LOG_ERROR(RENDER, "Cannot create shader '{}' without a window", name);
        return nullptr;
    }

    // Compile both, so that the errors of both stages show up at once.
    const GLuint vertex = compileStage(GL_VERTEX_SHADER, stages->vertex, name);
    const GLuint fragment = compileStage(GL_FRAGMENT_SHADER, stages->fragment, name);
    const GLuint program = (vertex != 0 && fragment != 0) ? linkProgram(vertex, fragment, name) : 0;

    // Deleting 0 is ignored.
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (program == 0)
    {
        return nullptr;
    }

    internal::setObjectLabel(internal::GPU_OBJECT::PROGRAM, program, name);
    return std::unique_ptr<Shader>(new Shader(program, std::string(name)));
}

Shader::Shader(u32 program, std::string name) : m_program(program), m_name(std::move(name))
{
    cacheUniformLocations();
}

Shader::~Shader()
{
    // The program is gone together with the context if the window was closed first.
    if (internal::isOpenGLAlive())
    {
        glDeleteProgram(m_program);
    }
}

void Shader::cacheUniformLocations()
{
    GLint count = 0;
    GLint maxLength = 0;
    glGetProgramiv(m_program, GL_ACTIVE_UNIFORMS, &count);
    glGetProgramiv(m_program, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxLength);
    std::string buffer(static_cast<usize>(maxLength), '\0');

    const auto add = [this](const std::string& name)
    {
        // Members of uniform blocks have no location.
        const GLint location = glGetUniformLocation(m_program, name.c_str());
        if (location != -1)
        {
            const bool inserted = m_uniformLocations.emplace(StringID(name), location).second;
            MOON_ASSERT(inserted, "StringID collision between uniform names");
            static_cast<void>(inserted);
        }
    };

    for (GLint i = 0; i < count; ++i)
    {
        GLsizei length = 0;
        GLint size = 0;
        GLenum type = GL_NONE;
        glGetActiveUniform(m_program, static_cast<GLuint>(i), maxLength, &length, &size, &type, buffer.data());
        std::string name(buffer.data(), static_cast<usize>(length));

        // Arrays are reported as "name[0]", make "name" and every element available.
        if (name.ends_with("[0]"))
        {
            name.resize(name.size() - 3);
            add(name);
            for (GLint element = 0; element < size; ++element)
            {
                add(std::format("{}[{}]", name, element));
            }
        }
        else
        {
            add(name);
        }
    }
}

void Shader::bind() const
{
    glUseProgram(m_program);
}

i32 Shader::getUniformLocation(StringID name)
{
    // Unknown names are inserted with -1, so the warning appears only once.
    const auto [entry, inserted] = m_uniformLocations.try_emplace(name, -1);
    if (inserted)
    {
        MOON_LOG_WARNING(RENDER, "Shader '{}' has no active uniform with id {:#018x}", m_name, name.value());
    }
    return entry->second;
}

// OpenGL ignores location -1.
void Shader::setInt(StringID name, i32 value)
{
    glProgramUniform1i(m_program, getUniformLocation(name), value);
}

void Shader::setFloat(StringID name, f32 value)
{
    glProgramUniform1f(m_program, getUniformLocation(name), value);
}

void Shader::setVec2(StringID name, const math::Vec2f& value)
{
    glProgramUniform2fv(m_program, getUniformLocation(name), 1, value.data());
}

void Shader::setVec3(StringID name, const math::Vec3f& value)
{
    glProgramUniform3fv(m_program, getUniformLocation(name), 1, value.data());
}

void Shader::setVec4(StringID name, const math::Vec4f& value)
{
    glProgramUniform4fv(m_program, getUniformLocation(name), 1, value.data());
}

void Shader::setMat3(StringID name, const math::Mat3f& value)
{
    glProgramUniformMatrix3fv(m_program, getUniformLocation(name), 1, GL_FALSE, value.data());
}

void Shader::setMat4(StringID name, const math::Mat4f& value)
{
    glProgramUniformMatrix4fv(m_program, getUniformLocation(name), 1, GL_FALSE, value.data());
}

} // namespace moon::renderer
