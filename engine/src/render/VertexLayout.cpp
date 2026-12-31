#include "pch.h"

#include <moon/render/VertexLayout.h>

namespace moon::renderer
{

u32 sizeOf(ATTRIBUTE_TYPE type)
{
    switch (type)
    {
    case ATTRIBUTE_TYPE::FLOAT:
    case ATTRIBUTE_TYPE::INT:
    case ATTRIBUTE_TYPE::UINT:
    case ATTRIBUTE_TYPE::UBYTE4_NORMALIZED:
        return 4;
    case ATTRIBUTE_TYPE::FLOAT2:
    case ATTRIBUTE_TYPE::INT2:
        return 8;
    case ATTRIBUTE_TYPE::FLOAT3:
    case ATTRIBUTE_TYPE::INT3:
        return 12;
    case ATTRIBUTE_TYPE::FLOAT4:
    case ATTRIBUTE_TYPE::INT4:
        return 16;
    }
    return 0;
}

VertexLayout::VertexLayout(std::initializer_list<ATTRIBUTE_TYPE> types)
{
    m_attributes.reserve(types.size());
    for (const ATTRIBUTE_TYPE type : types)
    {
        m_attributes.push_back({.type = type, .offset = m_stride});
        m_stride += sizeOf(type);
    }
}

} // namespace moon::renderer
