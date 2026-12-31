#pragma once
#include <moon/Core.h>

#include <initializer_list>
#include <vector>

namespace moon::renderer
{

enum class ATTRIBUTE_TYPE : u8
{
    FLOAT,
    FLOAT2,
    FLOAT3,
    FLOAT4,
    INT,
    INT2,
    INT3,
    INT4,
    UINT,
    // 4 bytes, read as vec4 in the range 0..1, e.g. for colors
    UBYTE4_NORMALIZED
};

u32 sizeOf(ATTRIBUTE_TYPE type);

struct VertexAttribute
{
    ATTRIBUTE_TYPE type = ATTRIBUTE_TYPE::FLOAT;
    u32 offset = 0;
};

// Describes one tightly packed vertex, attributes in the order they lie in memory:
// VertexLayout{ATTRIBUTE_TYPE::FLOAT3, ATTRIBUTE_TYPE::FLOAT2}
class VertexLayout
{
public:
    VertexLayout() = default;
    VertexLayout(std::initializer_list<ATTRIBUTE_TYPE> types);

    const std::vector<VertexAttribute>& getAttributes() const { return m_attributes; }
    u32 getStride() const { return m_stride; }

private:
    std::vector<VertexAttribute> m_attributes;
    u32 m_stride = 0;
};

} // namespace moon::renderer
