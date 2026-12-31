#include "pch.h"

#include <glad/gl.h>
#include <moon/render/Renderer.h>

namespace moon::renderer
{
namespace
{
Color clearColor{.r = 0.08f, .g = 0.09f, .b = 0.16f, .a = 1.0f}; // night blue
} // namespace

void setClearColor(const Color& color)
{
    clearColor = color;
}

Color getClearColor()
{
    return clearColor;
}

void clear()
{
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

} // namespace moon::renderer
