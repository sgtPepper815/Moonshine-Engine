#include "pch.h"
#include <moon/Engine.h>

namespace moon
{
	Version getVersion()
	{
		return { MOON_VERSION_MAJOR, MOON_VERSION_MINOR, MOON_VERSION_PATCH };
	}

	const char* getBuildConfig()
	{
		#if defined (MOON_DIST)
			return "Dist";
		#elif defined(MOON_DEBUG)
			return "Debug";
		#else
			return "Release";
		#endif
	}

	void printHello()
	{
		Version version = getVersion();
		const std::string output = std::format(
			"Moonshine Engine v{}.{}.{} [{}]", 
			version.major, 
			version.minor, 
			version.patch, 
			getBuildConfig());
		std::puts(output.c_str());
	}
}
