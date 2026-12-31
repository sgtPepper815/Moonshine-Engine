#pragma once
#include <moon/Core.h>
#include <moon/math/matrix.h>
#include <moon/math/vector.h>
#include <moon/utility/HandlePool.h>
#include <moon/utility/StringID.h>

#include <filesystem>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace moon::renderer
{

using ShaderHandle = Handle<struct ShaderTag>;

// A linked vertex + fragment program. Created with loadShader() from Resources.h.
class Shader
{
public:
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&&) = delete;
    Shader& operator=(Shader&&) = delete;

    void bind() const;

    // Looked up in the cache that is filled after linking. Returns -1 if there is no such
    // uniform (or the compiler removed it because it is unused) and warns once.
    i32 getUniformLocation(StringID name);

    // The shader does not have to be bound for these.
    void setInt(StringID name, i32 value);
    void setFloat(StringID name, f32 value);
    void setVec2(StringID name, const math::Vec2f& value);
    void setVec3(StringID name, const math::Vec3f& value);
    void setVec4(StringID name, const math::Vec4f& value);
    void setMat3(StringID name, const math::Mat3f& value);
    void setMat4(StringID name, const math::Mat4f& value);

private:
    // Both return nullptr and log the errors with line numbers if something fails.
    // name is used in error messages and as debug label.
    static std::unique_ptr<Shader> loadFromFile(const std::filesystem::path& path);
    static std::unique_ptr<Shader> loadFromSource(std::string_view source, std::string_view name);
    friend ShaderHandle loadShader(const std::filesystem::path& path);
    friend ShaderHandle loadShaderFromSource(std::string_view source, std::string_view name);

    Shader(u32 program, std::string name);
    void cacheUniformLocations();

    u32 m_program;
    std::string m_name;
    std::unordered_map<StringID, i32> m_uniformLocations;
};

} // namespace moon::renderer
