#pragma once

// Engine internal
namespace moon::internal
{

// Releases all GPU resources. Call while the context is still current.
void destroyAllResources();

} // namespace moon::internal
