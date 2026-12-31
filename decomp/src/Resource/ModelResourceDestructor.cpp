#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LightTables.hpp"
#include "Resource/ModelResource.hpp"

ModelResource::~ModelResource()
{
    if (mCleansUpOnDelete) mH3dResource->unbind();
}
