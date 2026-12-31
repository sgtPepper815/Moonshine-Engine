#include "pch.h"

#include "render/GlContext.h"
#include "render/GlDebug.h"
#include "render/ResourcesInternal.h"

#include <glad/gl.h>
#include <moon/render/Resources.h>
#include <moon/utility/Logger.h>

namespace moon::renderer
{
namespace
{
// GL guarantees at least this many vertex attributes.
constexpr usize kMaxAttributes = 16;

struct Buffer
{
    GLuint id = 0;
    BUFFER_TYPE type = BUFFER_TYPE::VERTEX;
    BUFFER_USAGE usage = BUFFER_USAGE::STATIC;
    INDEX_TYPE indexType = INDEX_TYPE::U32;
    usize size = 0;
};

struct VertexArray
{
    GLuint id = 0;
    GLsizei elementCount = 0; // indices, or vertices if there is no index buffer
    GLenum indexType = GL_NONE;
};

HandlePool<Buffer, BufferTag> buffers;
HandlePool<VertexArray, VertexArrayTag> vertexArrays;
HandlePool<std::unique_ptr<Shader>, ShaderTag> shaders;

GLbitfield storageFlags(BUFFER_USAGE usage)
{
    GLbitfield flags = 0;
    if (hasFlag(usage, BUFFER_USAGE::DYNAMIC))
    {
        flags |= GL_DYNAMIC_STORAGE_BIT;
    }
    if (hasFlag(usage, BUFFER_USAGE::MAP_READ))
    {
        flags |= GL_MAP_READ_BIT;
    }
    if (hasFlag(usage, BUFFER_USAGE::MAP_WRITE))
    {
        flags |= GL_MAP_WRITE_BIT;
    }
    if (hasFlag(usage, BUFFER_USAGE::MAP_PERSISTENT))
    {
        flags |= GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;
    }
    return flags;
}

void setAttributeFormat(GLuint vertexArray, GLuint location, const VertexAttribute& attribute)
{
    const auto floats = [&](GLint count, GLenum type, GLboolean normalized)
    { glVertexArrayAttribFormat(vertexArray, location, count, type, normalized, attribute.offset); };
    // Integers need the I variant, otherwise they are converted to float.
    const auto integers = [&](GLint count, GLenum type)
    { glVertexArrayAttribIFormat(vertexArray, location, count, type, attribute.offset); };

    switch (attribute.type)
    {
    case ATTRIBUTE_TYPE::FLOAT:
        floats(1, GL_FLOAT, GL_FALSE);
        break;
    case ATTRIBUTE_TYPE::FLOAT2:
        floats(2, GL_FLOAT, GL_FALSE);
        break;
    case ATTRIBUTE_TYPE::FLOAT3:
        floats(3, GL_FLOAT, GL_FALSE);
        break;
    case ATTRIBUTE_TYPE::FLOAT4:
        floats(4, GL_FLOAT, GL_FALSE);
        break;
    case ATTRIBUTE_TYPE::INT:
        integers(1, GL_INT);
        break;
    case ATTRIBUTE_TYPE::INT2:
        integers(2, GL_INT);
        break;
    case ATTRIBUTE_TYPE::INT3:
        integers(3, GL_INT);
        break;
    case ATTRIBUTE_TYPE::INT4:
        integers(4, GL_INT);
        break;
    case ATTRIBUTE_TYPE::UINT:
        integers(1, GL_UNSIGNED_INT);
        break;
    case ATTRIBUTE_TYPE::UBYTE4_NORMALIZED:
        floats(4, GL_UNSIGNED_BYTE, GL_TRUE);
        break;
    }
}

// Checks everything before any GL object is created.
bool validate(const VertexArrayDesc& desc)
{
    usize attributeCount = 0;
    for (const VertexStream& stream : desc.streams)
    {
        const Buffer* buffer = buffers.get(stream.buffer);
        if (buffer == nullptr || buffer->type != BUFFER_TYPE::VERTEX)
        {
            MOON_LOG_ERROR(RENDER, "Vertex array '{}': stream without a valid vertex buffer", desc.label);
            return false;
        }
        if (stream.layout.getAttributes().empty())
        {
            MOON_LOG_ERROR(RENDER, "Vertex array '{}': empty vertex layout", desc.label);
            return false;
        }
        attributeCount += stream.layout.getAttributes().size();
    }

    if (attributeCount == 0 || attributeCount > kMaxAttributes)
    {
        MOON_LOG_ERROR(RENDER, "Vertex array '{}': needs 1 to {} attributes, got {}", desc.label, kMaxAttributes,
                       attributeCount);
        return false;
    }

    const Buffer* indices = buffers.get(desc.indexBuffer);
    if (desc.indexBuffer.isValid() && (indices == nullptr || indices->type != BUFFER_TYPE::INDEX))
    {
        MOON_LOG_ERROR(RENDER, "Vertex array '{}': invalid index buffer", desc.label);
        return false;
    }
    return true;
}

void bindIndexed(GLenum target, u32 slot, BufferHandle handle, BUFFER_TYPE type)
{
    const Buffer* buffer = buffers.get(handle);
    if (buffer == nullptr || buffer->type != type)
    {
        MOON_LOG_ERROR(RENDER, "Cannot bind slot {}: invalid handle or wrong buffer type", slot);
        return;
    }
    glBindBufferBase(target, slot, buffer->id);
}

ShaderHandle addShader(std::unique_ptr<Shader> shader)
{
    return shader != nullptr ? shaders.add(std::move(shader)) : ShaderHandle{};
}
} // namespace

BufferHandle createBuffer(const BufferDesc& desc)
{
    if (!internal::isOpenGLAlive())
    {
        MOON_LOG_ERROR(RENDER, "Cannot create buffer '{}' without a window", desc.label);
        return {};
    }
    const bool mappable =
        hasFlag(desc.usage, BUFFER_USAGE::MAP_READ) || hasFlag(desc.usage, BUFFER_USAGE::MAP_WRITE);
    if (desc.size == 0 || (hasFlag(desc.usage, BUFFER_USAGE::MAP_PERSISTENT) && !mappable))
    {
        MOON_LOG_ERROR(RENDER, "Buffer '{}': size must not be 0 and MAP_PERSISTENT needs MAP_READ or MAP_WRITE",
                       desc.label);
        return {};
    }

    Buffer buffer{.type = desc.type, .usage = desc.usage, .indexType = desc.indexType, .size = desc.size};
    glCreateBuffers(1, &buffer.id);
    glNamedBufferStorage(buffer.id, static_cast<GLsizeiptr>(desc.size), desc.data, storageFlags(desc.usage));
    if (!desc.label.empty())
    {
        internal::setObjectLabel(internal::GPU_OBJECT::BUFFER, buffer.id, desc.label);
    }
    return buffers.add(buffer);
}

bool updateBuffer(BufferHandle handle, const void* data, usize size, usize offset)
{
    const Buffer* buffer = buffers.get(handle);
    if (buffer == nullptr || !hasFlag(buffer->usage, BUFFER_USAGE::DYNAMIC) || offset > buffer->size ||
        size > buffer->size - offset)
    {
        MOON_LOG_ERROR(RENDER, "Cannot update buffer: invalid handle, not DYNAMIC or out of range");
        return false;
    }
    glNamedBufferSubData(buffer->id, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(size), data);
    return true;
}

void* mapBuffer(BufferHandle handle)
{
    const Buffer* buffer = buffers.get(handle);
    // Only the access bits are allowed here, not DYNAMIC_STORAGE.
    const GLbitfield access =
        buffer != nullptr ? storageFlags(buffer->usage) & ~static_cast<GLbitfield>(GL_DYNAMIC_STORAGE_BIT) : 0;
    if (access == 0)
    {
        MOON_LOG_ERROR(RENDER, "Cannot map buffer: invalid handle or neither MAP_READ nor MAP_WRITE");
        return nullptr;
    }
    return glMapNamedBufferRange(buffer->id, 0, static_cast<GLsizeiptr>(buffer->size), access);
}

void unmapBuffer(BufferHandle handle)
{
    if (const Buffer* buffer = buffers.get(handle))
    {
        glUnmapNamedBuffer(buffer->id);
    }
}

void bindUniformBuffer(u32 slot, BufferHandle buffer)
{
    bindIndexed(GL_UNIFORM_BUFFER, slot, buffer, BUFFER_TYPE::UNIFORM);
}

void bindStorageBuffer(u32 slot, BufferHandle buffer)
{
    bindIndexed(GL_SHADER_STORAGE_BUFFER, slot, buffer, BUFFER_TYPE::STORAGE);
}

VertexArrayHandle createVertexArray(const VertexArrayDesc& desc)
{
    if (!internal::isOpenGLAlive())
    {
        MOON_LOG_ERROR(RENDER, "Cannot create vertex array '{}' without a window", desc.label);
        return {};
    }
    if (!validate(desc))
    {
        return {};
    }

    VertexArray vertexArray;
    glCreateVertexArrays(1, &vertexArray.id);

    GLuint location = 0;
    for (GLuint binding = 0; binding < static_cast<GLuint>(desc.streams.size()); ++binding)
    {
        const VertexStream& stream = desc.streams[binding];
        const Buffer& buffer = *buffers.get(stream.buffer);
        const u32 stride = stream.layout.getStride();

        glVertexArrayVertexBuffer(vertexArray.id, binding, buffer.id, 0, static_cast<GLsizei>(stride));
        glVertexArrayBindingDivisor(vertexArray.id, binding, stream.instanceDivisor);
        for (const VertexAttribute& attribute : stream.layout.getAttributes())
        {
            glEnableVertexArrayAttrib(vertexArray.id, location);
            setAttributeFormat(vertexArray.id, location, attribute);
            glVertexArrayAttribBinding(vertexArray.id, location, binding);
            ++location;
        }

        // Without index buffer: draw as many vertices as the first per-vertex stream holds.
        if (stream.instanceDivisor == 0 && vertexArray.elementCount == 0)
        {
            vertexArray.elementCount = static_cast<GLsizei>(buffer.size / stride);
        }
    }

    if (const Buffer* indices = buffers.get(desc.indexBuffer))
    {
        const bool isShort = indices->indexType == INDEX_TYPE::U16;
        glVertexArrayElementBuffer(vertexArray.id, indices->id);
        vertexArray.indexType = isShort ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT;
        vertexArray.elementCount = static_cast<GLsizei>(indices->size / (isShort ? sizeof(u16) : sizeof(u32)));
    }

    if (!desc.label.empty())
    {
        internal::setObjectLabel(internal::GPU_OBJECT::VERTEX_ARRAY, vertexArray.id, desc.label);
    }
    return vertexArrays.add(vertexArray);
}

ShaderHandle loadShader(const std::filesystem::path& path)
{
    return addShader(Shader::loadFromFile(path));
}

ShaderHandle loadShaderFromSource(std::string_view source, std::string_view name)
{
    return addShader(Shader::loadFromSource(source, name));
}

Shader* getShader(ShaderHandle shader)
{
    const std::unique_ptr<Shader>* entry = shaders.get(shader);
    return entry != nullptr ? entry->get() : nullptr;
}

void destroy(BufferHandle handle)
{
    if (const std::optional<Buffer> buffer = buffers.remove(handle))
    {
        glDeleteBuffers(1, &buffer->id);
    }
}

void destroy(VertexArrayHandle handle)
{
    if (const std::optional<VertexArray> vertexArray = vertexArrays.remove(handle))
    {
        glDeleteVertexArrays(1, &vertexArray->id);
    }
}

void destroy(ShaderHandle handle)
{
    shaders.remove(handle);
}

void draw(VertexArrayHandle vertexArrayHandle, ShaderHandle shaderHandle, u32 instanceCount)
{
    const VertexArray* vertexArray = vertexArrays.get(vertexArrayHandle);
    const Shader* shader = getShader(shaderHandle);
    if (vertexArray == nullptr || shader == nullptr)
    {
        // Not logged, this would repeat every frame. The creation already reported the problem.
        return;
    }

    shader->bind();
    glBindVertexArray(vertexArray->id);
    const auto instances = static_cast<GLsizei>(instanceCount);
    if (vertexArray->indexType != GL_NONE)
    {
        glDrawElementsInstanced(GL_TRIANGLES, vertexArray->elementCount, vertexArray->indexType, nullptr, instances);
    }
    else
    {
        glDrawArraysInstanced(GL_TRIANGLES, 0, vertexArray->elementCount, instances);
    }
}

} // namespace moon::renderer

namespace moon::internal
{
void destroyAllResources()
{
    using namespace moon::renderer;
    vertexArrays.clear([](const VertexArray& vertexArray) { glDeleteVertexArrays(1, &vertexArray.id); });
    buffers.clear([](const Buffer& buffer) { glDeleteBuffers(1, &buffer.id); });
    shaders.clear([](const std::unique_ptr<Shader>&) {});
}
} // namespace moon::internal
