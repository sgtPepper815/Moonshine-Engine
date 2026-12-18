#include <moon/Engine.h>
#include <moon/Assert.h>
#include <moon/Math.h>
#include <moon/utility/Logger.h>

#include <iostream>

using namespace moon;
using namespace moon::math;

int main()
{
    moon::Log::message("Engine started");
    moon::Log::message("Texture not found", moon::LOG_LEVEL_WARNING);
    moon::Log::display(moon::LOG_LEVEL_WARNING);

    Vec3f vector = {1.1f, 2.30f, 3.4f};
    Vec3f vector2 = {1.0f, 2.30f, 3.4f};

    float result = dot(vector, vector2);

    std::cout << result;

    

}