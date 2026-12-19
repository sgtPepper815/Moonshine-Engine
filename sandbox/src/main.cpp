#include <moon/Engine.h>
#include <moon/Assert.h>
#include <moon/Math.h>
#include <moon/utility/Logger.h>

#include <iostream>

using namespace moon;
using namespace moon::math;

int main()
{
    moon::Log::write(moon::LOG_CATEGORY_CORE, moon::LOG_LEVEL_INFO, "Engine started");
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

    std::cout << result;

    

}