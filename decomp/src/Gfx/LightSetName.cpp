#include "Gfx/LightSetName.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"

sead::SafeString* LightSet::getName()
{
    ModelResource* resource = mResource;
    return resource ? &resource->mName : &sEmptyString;
}
