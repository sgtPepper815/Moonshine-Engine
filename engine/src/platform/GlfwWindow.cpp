// The only file that is allowed to include GLFW.
#include <GLFW/glfw3.h>

#include "render/GlContext.h"

#include <moon/platform/Window.h>
#include <moon/utility/Logger.h>

#include <utility>

namespace moon
{
namespace
{
// GLFW is initialized with the first window and terminated with the last one.
u32 windowCount = 0;

void onGlfwError(int code, const char* description)
{
    MOON_LOG_ERROR(PLATFORM, "GLFW error {:#x}: {}", code, description);
}

void releaseGlfw()
{
    if (windowCount == 0)
    {
        glfwTerminate();
    }
}

class GlfwWindow final : public Window
{
public:
    explicit GlfwWindow(GLFWwindow* handle) : m_handle(handle)
    {
        ++windowCount;

        glfwSetWindowUserPointer(m_handle, this);
        glfwSetFramebufferSizeCallback(m_handle, onResize);
        glfwSetWindowCloseCallback(m_handle, onClose);
        glfwSetWindowFocusCallback(m_handle, onFocus);
    }

    GlfwWindow(const GlfwWindow&) = delete;
    GlfwWindow& operator=(const GlfwWindow&) = delete;
    GlfwWindow(GlfwWindow&&) = delete;
    GlfwWindow& operator=(GlfwWindow&&) = delete;

    ~GlfwWindow() override
    {
        internal::shutdownOpenGL();
        glfwDestroyWindow(m_handle);
        --windowCount;
        releaseGlfw();
    }

    void setEventCallback(EventCallback callback) override { m_callback = std::move(callback); }

    void pollEvents() override { glfwPollEvents(); }

    void present() override
    {
        glfwMakeContextCurrent(m_handle);
        glfwSwapBuffers(m_handle);
    }

    u32 getWidth() const override { return getFramebufferSize().first; }
    u32 getHeight() const override { return getFramebufferSize().second; }

private:
    std::pair<u32, u32> getFramebufferSize() const
    {
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(m_handle, &width, &height);
        return {static_cast<u32>(width), static_cast<u32>(height)};
    }

    static void emit(GLFWwindow* handle, const WindowEvent& event)
    {
        const auto* window = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(handle));
        if (window->m_callback)
        {
            window->m_callback(event);
        }
    }

    static void onResize(GLFWwindow* handle, int width, int height)
    {
        emit(handle, {.type = WINDOW_EVENT::RESIZE,
                      .width = static_cast<u32>(width),
                      .height = static_cast<u32>(height)});
    }

    static void onClose(GLFWwindow* handle) { emit(handle, {.type = WINDOW_EVENT::CLOSE}); }

    static void onFocus(GLFWwindow* handle, int focused)
    {
        emit(handle, {.type = WINDOW_EVENT::FOCUS, .focused = focused == GLFW_TRUE});
    }

    GLFWwindow* m_handle;
    EventCallback m_callback;
};

// Requests a 4.6 core context and falls back to 4.5.
GLFWwindow* createGlWindow(int width, int height, const char* title, GLFWmonitor* monitor)
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#if defined(MOON_DEBUG)
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif

    // A failing 4.6 request is expected on some systems, so don't report it as an error.
    glfwSetErrorCallback(nullptr);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    GLFWwindow* handle = glfwCreateWindow(width, height, title, monitor, nullptr);
    glfwSetErrorCallback(onGlfwError);

    if (handle == nullptr)
    {
        MOON_LOG_WARNING(PLATFORM, "No OpenGL 4.6 core context, trying 4.5");
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        handle = glfwCreateWindow(width, height, title, monitor, nullptr);
    }

    return handle;
}

} // namespace

std::unique_ptr<Window> Window::create(const WindowDesc& desc)
{
    glfwSetErrorCallback(onGlfwError);
    if (glfwInit() != GLFW_TRUE)
    {
        MOON_LOG_ERROR(PLATFORM, "Could not initialize GLFW");
        return nullptr;
    }

    glfwDefaultWindowHints();

    int width = static_cast<int>(desc.width);
    int height = static_cast<int>(desc.height);
    GLFWmonitor* monitor = nullptr;

    if (desc.fullscreen)
    {
        monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = (monitor != nullptr) ? glfwGetVideoMode(monitor) : nullptr;
        if (mode == nullptr)
        {
            MOON_LOG_ERROR(PLATFORM, "No monitor available for fullscreen");
            releaseGlfw();
            return nullptr;
        }

        // Matching the current video mode avoids a mode switch.
        glfwWindowHint(GLFW_RED_BITS, mode->redBits);
        glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
        glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
        glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
        width = mode->width;
        height = mode->height;
    }

    GLFWwindow* handle = createGlWindow(width, height, desc.title.c_str(), monitor);
    if (handle == nullptr)
    {
        MOON_LOG_ERROR(PLATFORM, "Could not create window '{}'", desc.title);
        releaseGlfw();
        return nullptr;
    }

    // Owns the handle from here on, so it is cleaned up if anything below fails.
    auto window = std::make_unique<GlfwWindow>(handle);

    glfwMakeContextCurrent(handle);
    if (!internal::initOpenGL(glfwGetProcAddress))
    {
        return nullptr;
    }
    glfwSwapInterval(desc.vsync ? 1 : 0);

    MOON_LOG_INFO(PLATFORM, "Created window '{}' ({}x{}, fullscreen: {}, vsync: {})", desc.title, window->getWidth(),
                  window->getHeight(), desc.fullscreen, desc.vsync);
    return window;
}

} // namespace moon
