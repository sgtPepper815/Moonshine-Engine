#pragma once
#include <moon/Core.h>

#include <functional>
#include <memory>
#include <string>

namespace moon
{

struct WindowDesc
{
    std::string title = "Moonshine";
    u32 width = 1280;
    u32 height = 720;
    // Covers the primary monitor at its current resolution, width and height are ignored.
    bool fullscreen = false;
    bool vsync = true;
};

enum class WINDOW_EVENT : u8
{
    RESIZE,
    CLOSE,
    FOCUS
};

struct WindowEvent
{
    WINDOW_EVENT type = WINDOW_EVENT::CLOSE;
    // RESIZE: new framebuffer size in pixels, 0x0 while minimized
    u32 width = 0;
    u32 height = 0;
    // FOCUS: true if the window gained focus
    bool focused = false;
};

// Platform independent window. The backend (GLFW) is an implementation detail.
class Window
{
public:
    using EventCallback = std::function<void(const WindowEvent&)>;

    // Returns nullptr if the window could not be created, e.g. if there is no display.
    // All window functions must be called from the main thread.
    static std::unique_ptr<Window> create(const WindowDesc& desc);

    Window() = default;
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;
    virtual ~Window() = default;

    // The callback is invoked from within pollEvents().
    virtual void setEventCallback(EventCallback callback) = 0;
    virtual void pollEvents() = 0;
    // Shows the frame. Blocks until the next vertical blank if vsync is enabled.
    virtual void present() = 0;

    // Framebuffer size in pixels
    virtual u32 getWidth() const = 0;
    virtual u32 getHeight() const = 0;
};

} // namespace moon
