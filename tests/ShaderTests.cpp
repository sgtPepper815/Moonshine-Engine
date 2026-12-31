#include <doctest.h>
#include <moon/render/Resources.h>
#include <moon/render/ShaderSource.h>

using namespace moon;
using namespace moon::renderer;

TEST_CASE("StringID")
{
    static_assert("uColor"_sid == StringID("uColor"));
    CHECK("uColor"_sid != "uColour"_sid);
}

TEST_CASE("Shader: stages keep the line numbers of the file")
{
    ShaderDiagnostic error;
    const auto stages =
        splitShaderStages("\xEF\xBB\xBF// comment\r\n#type vertex\r\nV\r\n#type fragment\r\nF\r\n", error);

    REQUIRE(stages.has_value());
    CHECK(stages->vertex == "\n\nV\n");      // V is line 3
    CHECK(stages->fragment == "\n\n\n\nF\n"); // F is line 5
}

TEST_CASE("Shader: malformed files are rejected")
{
    ShaderDiagnostic error;

    CHECK_FALSE(splitShaderStages("#type vertex\nV\n#type geometry\n", error));
    CHECK(error.line == 3);

    CHECK_FALSE(splitShaderStages("#type vertex\nV\n#type vertex\n", error));
    CHECK(error.line == 3);

    CHECK_FALSE(splitShaderStages("/* ok */\n#version 450\n#type vertex\n", error));
    CHECK(error.line == 2);

    CHECK_FALSE(splitShaderStages("#type vertex\nV\n", error));
    CHECK(error.line == 0);
}

TEST_CASE("Shader: driver log formats")
{
    const ShaderDiagnostic nvidia = parseShaderLogLine("0(12) : error C1008: undefined variable \"x\"");
    CHECK(nvidia.line == 12);
    CHECK(nvidia.message == "error C1008: undefined variable \"x\"");

    const ShaderDiagnostic mesa = parseShaderLogLine("0:7(5): error: `x' undeclared");
    CHECK(mesa.line == 7);
    CHECK(mesa.message == "error: `x' undeclared");

    const ShaderDiagnostic amd = parseShaderLogLine("ERROR: 0:3: 'x' : undeclared identifier");
    CHECK(amd.line == 3);
    CHECK(amd.message == "ERROR: 'x' : undeclared identifier");

    const ShaderDiagnostic unknown = parseShaderLogLine("Link failed.");
    CHECK(unknown.line == 0);
    CHECK(unknown.message == "Link failed.");
}

TEST_CASE("Shader: needs a window")
{
    CHECK_FALSE(loadShaderFromSource("#type vertex\nV\n#type fragment\nF\n", "test").isValid());
    CHECK_FALSE(loadShader("does/not/exist.glsl").isValid());
}
