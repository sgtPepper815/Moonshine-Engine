#pragma once

// Engine internal. Contains no GL or GLFW types, so the platform layer can use it.
namespace moon::internal
{

using GlProc = void (*)();
using GlProcLoader = GlProc (*)(const char* name);

// Loads the OpenGL functions of the current context, logs GPU and driver info
// and checks for at least OpenGL 4.5, which is required for direct state access.
bool initOpenGL(GlProcLoader loader);
// Call before the context is destroyed.
void shutdownOpenGL();
// False without a window. GL objects must not be created or deleted then.
bool isOpenGLAlive();

} // namespace moon::internal
