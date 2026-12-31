#include "pch.h"

#include "render/GlContext.h"
#include "render/GlDebug.h"
#include "render/ResourcesInternal.h"

#include <glad/gl.h>
#include <moon/utility/Logger.h>

namespace moon::internal
{
namespace
{
bool contextAlive = false;

const char* getGlString(GLenum name)
{
    const GLubyte* text = glGetString(name);
    return text != nullptr ? reinterpret_cast<const char*>(text) : "unknown";
}
} // namespace

bool initOpenGL(GlProcLoader loader)
{
    const int version = gladLoadGL(loader);
    if (version == 0)
    {
        MOON_LOG_ERROR(RENDER, "Could not load the OpenGL functions");
        return false;
    }

    MOON_LOG_INFO(RENDER, "GPU:    {}", getGlString(GL_RENDERER));
    MOON_LOG_INFO(RENDER, "Vendor: {}", getGlString(GL_VENDOR));
    MOON_LOG_INFO(RENDER, "OpenGL: {}", getGlString(GL_VERSION)); // includes the driver version
    MOON_LOG_INFO(RENDER, "GLSL:   {}", getGlString(GL_SHADING_LANGUAGE_VERSION));

    if (GLAD_GL_VERSION_4_5 == 0)
    {
        MOON_LOG_ERROR(RENDER, "OpenGL 4.5 is required (direct state access), got {}.{}", GLAD_VERSION_MAJOR(version),
                       GLAD_VERSION_MINOR(version));
        return false;
    }

    enableGlDebugOutput();
    contextAlive = true;
    return true;
}

void shutdownOpenGL()
{
    if (contextAlive)
    {
        destroyAllResources();
    }
    contextAlive = false;
}

bool isOpenGLAlive()
{
    return contextAlive;
}

} // namespace moon::internal
