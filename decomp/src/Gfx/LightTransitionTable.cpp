#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Types.hpp"

LightTransition::~LightTransition()
{
    mSlots[0] = NULL;
    mSlots[1] = NULL;
    mSlots[2] = NULL;
    mSlots[3] = NULL;
    mSlots[4] = NULL;
    mSlots[5] = NULL;
    DarkLightFollower* darkLights = mDarkLights;
    mEnvIndex = -1;
    mIndex = -1;
    if (darkLights) deleteObject(darkLights);
    LightFollower* playerLights = mPlayerLights;
    if (playerLights) deleteObject(playerLights);
    mDarkLights = NULL;
    mPlayerLights = NULL;
}
