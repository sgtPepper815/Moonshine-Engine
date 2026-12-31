#pragma once

// Engine internal. Contains no GL or GLFW types, so the platform layer can use it.
namespace moon::internal
{

using GlProc = void (*)();
using GlProcLoader = GlProc (*)(const char* name);

// Loads the OpenGL functions of the current context, logs GPU and driver info
// and checks for at least OpenGL 4.5, which is required for direct state access.
bool initOpenGL(GlProcLoader loader);

} // namespace moon::internal
