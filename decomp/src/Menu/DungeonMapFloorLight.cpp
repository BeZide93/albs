#include "Menu/DungeonMapFloorLight.hpp"

#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

extern s32 data_006F3C14;

DungeonMapFloorLight::DungeonMapFloorLight()
{
    mCheckAnim.mMode = 0;
    mCheckAnim.mIndex = -1;
    mCheckAnim.mFrame = 0.0f;
    mCheckAnim.mLayout = NULL;
    mBrightAnim.mMode = 0;
    mBrightAnim.mIndex = -1;
    mBrightAnim.mFrame = 0.0f;
    mBrightAnim.mLayout = NULL;
    ((void (*)(s32, s32, s32))data_006F3C14)((s32)this, (s32)&sFloorButtonBrightLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "Decide", NULL);
    layout->addTrack(1, "Bright", NULL);
    layout->addTrack(2, "CheckOff", NULL);
    mBrightAnim.mLayout = mLayout;
    mBrightAnim.mIndex = 1;
    mBrightAnim.mMode = 0;
}
