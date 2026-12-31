#pragma once
#include <moon/Core.h>

// Only usable if the engine runs with a window.
namespace moon::renderer
{

struct Color
{
    f32 r = 0.0f;
    f32 g = 0.0f;
    f32 b = 0.0f;
    f32 a = 1.0f;
};

void setClearColor(const Color& color);
Color getClearColor();

// Area of the window that is drawn to, in pixels. The engine updates it when the window is resized.
void setViewport(u32 width, u32 height);

// Clears the back buffer with the clear color. The engine does this before every onUpdate.
void clear();

} // namespace moon::renderer
