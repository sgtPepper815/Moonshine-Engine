#include <iostream>
#include <moon/Assert.h>
#include <moon/Engine.h>
#include <moon/Math.h>
#include <moon/render/Resources.h>
#include <moon/utility/Logger.h>

using namespace moon;
using namespace moon::math;

class SandboxApp : public moon::Application
{
public:
    void onInit() override
    {
        printHello();

        moon::Log::display(moon::LOG_LEVEL_WARNING);

        moon::Log::write(moon::LOG_CATEGORY_CORE, moon::LOG_LEVEL_TRACE, "trace");
        moon::Log::write(moon::LOG_CATEGORY_RENDER, moon::LOG_LEVEL_INFO, "info");
        moon::Log::write(moon::LOG_CATEGORY_GAME, moon::LOG_LEVEL_ERROR, "error");

        MOON_LOG_TRACE(CORE, "Engine starting");
        MOON_LOG_INFO(RENDER, "Loaded {} meshes in {:.2f} ms", 3, 4.2);
        MOON_LOG_WARNING(GAME, "Player health low: {}", 12);
        MOON_LOG_ERROR(PHYSICS, "Body {} fell out of the world", 7);

        Vec3f vector = {1.1f, 2.30f, 3.4f};
        Vec3f vector2 = {1.0f, 2.30f, 3.4f};

        float result = dot(vector, vector2);

        std::cout << result << '\n';

        createQuad();
    }

    void onUpdate(f64 /* deltaTime */) override
    {
        renderer::bindUniformBuffer(0, m_camera);
        renderer::draw(m_quad, m_shader);
    }

    void onWindowResize(u32 width, u32 height) override
    {
        MOON_LOG_INFO(GAME, "Resized to {}x{}", width, height);
        updateCamera(width, height);
    }

    void onWindowFocus(bool focused) override { MOON_LOG_INFO(GAME, "Focus {}", focused ? "gained" : "lost"); }

    bool onWindowClose() override
    {
        MOON_LOG_INFO(GAME, "Close requested");
        return true;
    }

    void onShutdown() override
    {
        renderer::destroy(m_quad);
        renderer::destroy(m_camera);
        renderer::destroy(m_shader);
        MOON_LOG_INFO(GAME, "Sandbox shutting down");
    }

private:
    void createQuad()
    {
        struct Vertex
        {
            Vec2f position;
            Vec4f color;
        };
        const Vertex vertices[] = {{.position = {-0.5f, -0.5f}, .color = {1.0f, 0.2f, 0.2f, 1.0f}},
                                   {.position = {0.5f, -0.5f}, .color = {0.2f, 1.0f, 0.2f, 1.0f}},
                                   {.position = {0.5f, 0.5f}, .color = {0.2f, 0.2f, 1.0f, 1.0f}},
                                   {.position = {-0.5f, 0.5f}, .color = {1.0f, 1.0f, 0.2f, 1.0f}}};
        const u32 indices[] = {0, 1, 2, 2, 3, 0};

        using renderer::ATTRIBUTE_TYPE;
        using renderer::BUFFER_TYPE;
        const auto vertexBuffer = renderer::createBuffer(
            {.type = BUFFER_TYPE::VERTEX, .size = sizeof(vertices), .data = vertices, .label = "Quad vertices"});
        const auto indexBuffer = renderer::createBuffer(
            {.type = BUFFER_TYPE::INDEX, .size = sizeof(indices), .data = indices, .label = "Quad indices"});

        m_quad = renderer::createVertexArray(
            {.streams = {{.buffer = vertexBuffer, .layout = {ATTRIBUTE_TYPE::FLOAT2, ATTRIBUTE_TYPE::FLOAT4}}},
             .indexBuffer = indexBuffer,
             .label = "Quad"});
        // The vertex array keeps the memory alive.
        renderer::destroy(vertexBuffer);
        renderer::destroy(indexBuffer);

        m_camera = renderer::createBuffer({.type = BUFFER_TYPE::UNIFORM,
                                           .size = sizeof(Mat4f),
                                           .usage = renderer::BUFFER_USAGE::DYNAMIC,
                                           .label = "Camera"});
        updateCamera(1280, 720);

        m_shader = renderer::loadShader(SANDBOX_ASSET_DIR "/shaders/basic.glsl");
        if (renderer::Shader* shader = renderer::getShader(m_shader))
        {
            shader->setVec4("uTint"_sid, {1.0f, 1.0f, 1.0f, 1.0f});
        }
    }

    // Keeps the quad square.
    void updateCamera(u32 width, u32 height)
    {
        if (width == 0 || height == 0)
        {
            return;
        }
        Mat4f projection;
        projection(0, 0) = static_cast<f32>(height) / static_cast<f32>(width);
        renderer::updateBuffer(m_camera, projection.data(), sizeof(projection));
    }

    renderer::VertexArrayHandle m_quad;
    renderer::BufferHandle m_camera;
    renderer::ShaderHandle m_shader;
};

int main()
{
    SandboxApp app;
    moon::Engine engine;
    const WindowDesc windowDesc{
        .title = "Moonshine Sandbox", .width = 1280, .height = 720, .fullscreen = false, .vsync = true};
    return engine.run(app, windowDesc);
}
