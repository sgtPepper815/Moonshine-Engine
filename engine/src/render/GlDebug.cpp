#include "pch.h"

#include "render/GlDebug.h"

#include <algorithm>
#include <glad/gl.h>
#include <moon/render/Debug.h>
#include <moon/utility/Logger.h>

namespace moon
{
namespace
{
#if defined(MOON_DEBUG)
const char* sourceName(GLenum source)
{
    switch (source)
    {
    case GL_DEBUG_SOURCE_API:
        return "API";
    case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
        return "window system";
    case GL_DEBUG_SOURCE_SHADER_COMPILER:
        return "shader compiler";
    case GL_DEBUG_SOURCE_THIRD_PARTY:
        return "third party";
    case GL_DEBUG_SOURCE_APPLICATION:
        return "application";
    default:
        return "other";
    }
}

const char* typeName(GLenum type)
{
    switch (type)
    {
    case GL_DEBUG_TYPE_ERROR:
        return "error";
    case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
        return "deprecated";
    case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
        return "undefined behavior";
    case GL_DEBUG_TYPE_PORTABILITY:
        return "portability";
    case GL_DEBUG_TYPE_PERFORMANCE:
        return "performance";
    default:
        return "other";
    }
}

LOG_LEVEL levelOf(GLenum type, GLenum severity)
{
    if (type == GL_DEBUG_TYPE_ERROR || severity == GL_DEBUG_SEVERITY_HIGH)
    {
        return LOG_LEVEL_ERROR;
    }
    if (severity == GL_DEBUG_SEVERITY_MEDIUM)
    {
        return LOG_LEVEL_WARNING;
    }
    if (severity == GL_DEBUG_SEVERITY_LOW)
    {
        return LOG_LEVEL_INFO;
    }
    return LOG_LEVEL_TRACE;
}

void GLAD_API_PTR onGlDebugMessage(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei /* length */,
                                   const GLchar* message, const void* /* userParam */)
{
    MOON_LOG(RENDER, levelOf(type, severity), "GL {} ({}, id {}): {}", typeName(type), sourceName(source), id,
             message);

    if (type == GL_DEBUG_TYPE_ERROR)
    {
        // Output is synchronous, so the call stack shows the failing GL call.
        MOON_DEBUG_BREAK();
    }
}
#endif

#if !defined(MOON_DIST)
// GL guarantees at least this length (including the terminator) for labels and group names.
constexpr usize kMaxNameLength = 256;

GLsizei nameLength(std::string_view name)
{
    return static_cast<GLsizei>(std::min(name.size(), kMaxNameLength - 1));
}

GLenum toGlIdentifier(renderer::GPU_OBJECT type)
{
    switch (type)
    {
    case renderer::GPU_OBJECT::BUFFER:
        return GL_BUFFER;
    case renderer::GPU_OBJECT::SHADER:
        return GL_SHADER;
    case renderer::GPU_OBJECT::PROGRAM:
        return GL_PROGRAM;
    case renderer::GPU_OBJECT::VERTEX_ARRAY:
        return GL_VERTEX_ARRAY;
    case renderer::GPU_OBJECT::TEXTURE:
        return GL_TEXTURE;
    case renderer::GPU_OBJECT::SAMPLER:
        return GL_SAMPLER;
    case renderer::GPU_OBJECT::FRAMEBUFFER:
        return GL_FRAMEBUFFER;
    case renderer::GPU_OBJECT::RENDERBUFFER:
        return GL_RENDERBUFFER;
    case renderer::GPU_OBJECT::QUERY:
        return GL_QUERY;
    case renderer::GPU_OBJECT::PROGRAM_PIPELINE:
        return GL_PROGRAM_PIPELINE;
    }
    return GL_NONE;
}
#endif
} // namespace

namespace internal
{
void enableGlDebugOutput()
{
#if defined(MOON_DEBUG)
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(onGlDebugMessage, nullptr);
    // Notifications are very noisy, e.g. every buffer allocation and debug group.
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
    MOON_LOG_INFO(RENDER, "OpenGL debug output enabled");
#endif
}
} // namespace internal

namespace renderer
{
// The function pointers are null as long as OpenGL is not loaded.
void setObjectLabel([[maybe_unused]] GPU_OBJECT type, [[maybe_unused]] u32 id,
                    [[maybe_unused]] std::string_view label)
{
#if !defined(MOON_DIST)
    if (glObjectLabel != nullptr)
    {
        // The length is passed along, no terminator needed.
        // NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage)
        glObjectLabel(toGlIdentifier(type), id, nameLength(label), label.data());
    }
#endif
}

void pushDebugGroup([[maybe_unused]] std::string_view name)
{
#if !defined(MOON_DIST)
    if (glPushDebugGroup != nullptr)
    {
        // NOLINTNEXTLINE(bugprone-suspicious-stringview-data-usage)
        glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 0, nameLength(name), name.data());
    }
#endif
}

void popDebugGroup()
{
#if !defined(MOON_DIST)
    if (glPopDebugGroup != nullptr)
    {
        glPopDebugGroup();
    }
#endif
}
} // namespace renderer

} // namespace moon
