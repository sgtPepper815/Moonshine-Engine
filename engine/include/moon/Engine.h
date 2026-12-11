#pragma once

namespace moon
{
	struct Version	{int major, minor, patch;};
	Version getVersion();
	const char* getBuildConfig();
	void printHello();
}