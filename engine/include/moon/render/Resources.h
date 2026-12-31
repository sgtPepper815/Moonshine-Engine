#pragma once
#include <moon/Core.h>
#include <moon/render/Shader.h>
#include <moon/render/VertexLayout.h>
#include <moon/utility/HandlePool.h>

#include <filesystem>
#include <string_view>
#include <vector>

// GPU resources are owned by the renderer and referred to by handles. They need a window.
// Whatever is still alive when the window is destroyed gets released then.
namespace moon::renderer
{

using BufferHandle = Handle<struct BufferTag>;
using VertexArrayHandle = Handle<struct VertexArrayTag>;
using ShaderHandle = Handle<struct ShaderTag>;

enum class BUFFER_TYPE : u8
{
    VERTEX,
    INDEX,
    UNIFORM,
    STORAGE
};

// What the CPU may do with a buffer after creating it. Fixed for the lifetime of the buffer.
enum class BUFFER_USAGE : u8
{
    STATIC = 0,                  // GPU only, the content comes from BufferDesc::data
    DYNAMIC = MOON_BIT(0),       // updateBuffer()
    MAP_READ = MOON_BIT(1),      // mapBuffer() for reading
    MAP_WRITE = MOON_BIT(2),     // mapBuffer() for writing
    MAP_PERSISTENT = MOON_BIT(3) // stays mapped while the GPU uses it (coherent), needs MAP_READ or MAP_WRITE
};

constexpr BUFFER_USAGE operator|(BUFFER_USAGE a, BUFFER_USAGE b)
{
    return static_cast<BUFFER_USAGE>(static_cast<u8>(a) | static_cast<u8>(b));
}

constexpr bool hasFlag(BUFFER_USAGE usage, BUFFER_USAGE flag)
{
    return (static_cast<u8>(usage) & static_cast<u8>(flag)) != 0;
}

enum class INDEX_TYPE : u8
{
    U16,
    U32
};

struct BufferDesc
{
    BUFFER_TYPE type = BUFFER_TYPE::VERTEX;
    usize size = 0;              // in bytes
    const void* data = nullptr;  // optional initial content of size bytes
    BUFFER_USAGE usage = BUFFER_USAGE::STATIC;
    INDEX_TYPE indexType = INDEX_TYPE::U32; // only for index buffers
    std::string_view label = {};            // shows up in RenderDoc
};

struct VertexStream
{
    BufferHandle buffer = {};
    VertexLayout layout = {};
    u32 instanceDivisor = 0; // 0: advances per vertex, 1: per instance
};

struct VertexArrayDesc
{
    // Shader locations are numbered through all attributes of all streams, starting at 0.
    std::vector<VertexStream> streams = {};
    BufferHandle indexBuffer = {}; // optional
    std::string_view label = {};
};

// The create functions log the reason and return an invalid handle on failure.
BufferHandle createBuffer(const BufferDesc& desc);
// Needs BUFFER_USAGE::DYNAMIC.
bool updateBuffer(BufferHandle buffer, const void* data, usize size, usize offset = 0);
// Maps the whole buffer, needs MAP_READ or MAP_WRITE. nullptr on failure.
void* mapBuffer(BufferHandle buffer);
void unmapBuffer(BufferHandle buffer);
// slot is the "binding = N" of the block in the shader.
void bindUniformBuffer(u32 slot, BufferHandle buffer);
void bindStorageBuffer(u32 slot, BufferHandle buffer);

// Builds the vertex array object from the layouts.
VertexArrayHandle createVertexArray(const VertexArrayDesc& desc);

ShaderHandle loadShader(const std::filesystem::path& path);
ShaderHandle loadShaderFromSource(std::string_view source, std::string_view name);
// To set uniforms. nullptr if the handle is invalid, don't keep the pointer.
Shader* getShader(ShaderHandle shader);

// Destroying an invalid or stale handle does nothing. A vertex array keeps the memory of its
// buffers alive, so they may be destroyed before it.
void destroy(BufferHandle buffer);
void destroy(VertexArrayHandle vertexArray);
void destroy(ShaderHandle shader);

// Draws triangles, indexed if the vertex array has an index buffer.
void draw(VertexArrayHandle vertexArray, ShaderHandle shader, u32 instanceCount = 1);

} // namespace moon::renderer
