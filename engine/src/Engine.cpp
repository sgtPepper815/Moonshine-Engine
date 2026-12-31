#include "pch.h"

#include <chrono>
#include <moon/Engine.h>
#include <moon/render/Debug.h>
#include <moon/render/Renderer.h>
#include <moon/utility/Logger.h>

namespace moon
{
Version getVersion()
{
    return {.major = MOON_VERSION_MAJOR, .minor = MOON_VERSION_MINOR, .patch = MOON_VERSION_PATCH};
}

const char* getBuildConfig()
{
#if defined(MOON_DIST)
    return "Dist";
#elif defined(MOON_DEBUG)
    return "Debug";
#else
    return "Release";
#endif
}

void printHello()
{
    const Version version = getVersion();
    std::puts(std::format("Moonshine Engine v{}.{}.{} [{}] ({}, {})", version.major, version.minor, version.patch,
                          getBuildConfig(), getPlatformName(), getCompilerName())
                  .c_str());
}

const char* getPlatformName()
{
#if defined(MOON_PLATFORM_WINDOWS)
    return "Windows";
#elif defined(MOON_PLATFORM_LINUX)
    return "Linux";
#endif
}

const char* getCompilerName()
{
#if defined(MOON_COMPILER_CLANG)
    return "Clang";
#elif defined(MOON_COMPILER_MSVC)
    return "MSVC";
#elif defined(MOON_COMPILER_GCC)
    return "GCC";
#endif
}

int Engine::init()
{
    MOON_LOG_INFO(CORE, "Initializing..");
    return 0;
}

void Engine::shutdown()
{
    MOON_LOG_INFO(CORE, "Shutting down..");
}

void Engine::dispatchEvent(Application& app, const WindowEvent& event)
{
    switch (event.type)
    {
    case WINDOW_EVENT::RESIZE:
        app.onWindowResize(event.width, event.height);
        break;
    case WINDOW_EVENT::CLOSE:
        if (app.onWindowClose())
        {
            app.quit();
        }
        break;
    case WINDOW_EVENT::FOCUS:
        app.onWindowFocus(event.focused);
        break;
    }
}

int Engine::run(Application& app)
{
    if (init() != 0)
    {
        MOON_LOG_ERROR(CORE, "Could not initialize engine");
        return 1;
    }

    return runLoop(app, nullptr);
}

int Engine::run(Application& app, const WindowDesc& windowDesc)
{
    if (init() != 0)
    {
        MOON_LOG_ERROR(CORE, "Could not initialize engine");
        return 1;
    }

    const std::unique_ptr<Window> window = Window::create(windowDesc);
    if (window == nullptr)
    {
        shutdown();
        return 1;
    }

    window->setEventCallback(
        [&app](const WindowEvent& event)
        {
            if (event.type == WINDOW_EVENT::RESIZE)
            {
                renderer::setViewport(event.width, event.height);
            }
            dispatchEvent(app, event);
        });
    return runLoop(app, window.get());
}

int Engine::runLoop(Application& app, Window* window)
{
    app.onInit();

    auto lastTime = std::chrono::steady_clock::now();
    while (app.isRunning())
    {
        if (window != nullptr)
        {
            window->pollEvents();
            if (!app.isRunning())
            {
                break;
            }
        }

        const auto now = std::chrono::steady_clock::now();
        const f64 deltaTime = std::chrono::duration<f64>(now - lastTime).count();
        lastTime = now;

        if (window != nullptr)
        {
            MOON_GPU_SCOPE("Clear");
            renderer::clear();
        }
        {
            MOON_GPU_SCOPE("Application update");
            app.onUpdate(deltaTime);
        }

        if (window != nullptr)
        {
            window->present();
        }
    }

    app.onShutdown();
    shutdown();
    return 0;
}

} // namespace moon
