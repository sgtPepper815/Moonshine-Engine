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

    virtual ~Application() = default;

    void quit() { m_running = false; }
    bool isRunning() const { return m_running; }

private:
    bool m_running = true;
};
} // namespace moon
