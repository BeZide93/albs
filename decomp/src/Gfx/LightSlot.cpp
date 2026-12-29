#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Types.hpp"

LightSlot::LightSlot()
{
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
    mSecondColor.r = cColorElementMin;
    mSecondColor.g = cColorElementMin;
    mSecondColor.b = cColorElementMin;
    mSecondColor.a = cColorElementMax;
    mLightSet = NULL;
    mHasColor = false;
    mIsDirty = true;
    mIsForced = true;
    mUsesEffectLights = true;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
}
