#include <doctest.h>
#include <moon/render/Resources.h>

using namespace moon;
using namespace moon::renderer;

TEST_CASE("HandlePool: stale handles are detected")
{
    HandlePool<int, struct TestTag> pool;
    CHECK_FALSE(Handle<TestTag>{}.isValid());
    CHECK(pool.get({}) == nullptr);

    const auto first = pool.add(1);
    REQUIRE(pool.get(first) != nullptr);
    CHECK(*pool.get(first) == 1);

    CHECK(pool.remove(first) == 1);
    CHECK(pool.get(first) == nullptr);
    CHECK_FALSE(pool.remove(first).has_value());

    // The slot is reused, the old handle stays invalid.
    const auto second = pool.add(2);
    CHECK(second.index == first.index);
    CHECK(second != first);
    CHECK(pool.get(first) == nullptr);

    int destroyed = 0;
    pool.clear([&destroyed](int value) { destroyed += value; });
    CHECK(destroyed == 2);
    CHECK(pool.size() == 0);
    CHECK(pool.get(second) == nullptr);
}

TEST_CASE("VertexLayout: offsets and stride")
{
    const VertexLayout layout{ATTRIBUTE_TYPE::FLOAT3, ATTRIBUTE_TYPE::UBYTE4_NORMALIZED, ATTRIBUTE_TYPE::FLOAT2};

    REQUIRE(layout.getAttributes().size() == 3);
    CHECK(layout.getAttributes()[0].offset == 0);
    CHECK(layout.getAttributes()[1].offset == 12);
    CHECK(layout.getAttributes()[2].offset == 16);
    CHECK(layout.getStride() == 24);
}

TEST_CASE("Buffer usage flags")
{
    constexpr BUFFER_USAGE usage = BUFFER_USAGE::MAP_WRITE | BUFFER_USAGE::MAP_PERSISTENT;
    CHECK(hasFlag(usage, BUFFER_USAGE::MAP_WRITE));
    CHECK(hasFlag(usage, BUFFER_USAGE::MAP_PERSISTENT));
    CHECK_FALSE(hasFlag(usage, BUFFER_USAGE::DYNAMIC));
}

TEST_CASE("Resources: need a window")
{
    CHECK_FALSE(createBuffer({.size = 16}).isValid());
    CHECK_FALSE(createVertexArray({}).isValid());
    CHECK_FALSE(updateBuffer({}, nullptr, 0));
    CHECK(mapBuffer({}) == nullptr);
    destroy(BufferHandle{});
}
