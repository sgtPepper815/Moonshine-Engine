#pragma once
#include <moon/Core.h>

namespace moon
{
class Application
{
public:
    virtual void onInit() {}
    virtual void onUpdate(f64 /* deltaTime */) {}
    virtual void onShutdown() {}

    // Window events, only called if the engine runs with a window.
    // Framebuffer size in pixels, 0x0 while minimized.
    virtual void onWindowResize(u32 /* width */, u32 /* height */) {}
    virtual void onWindowFocus(bool /* focused */) {}
    // Return false to keep the application running, e.g. to ask about unsaved changes first.
    virtual bool onWindowClose() { return true; }

    virtual ~Application() = default;

    void quit() { m_running = false; }
    bool isRunning() const { return m_running; }

private:
    bool m_running = true;
};
} // namespace moon
