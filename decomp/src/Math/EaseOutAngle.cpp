#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 EaseOutAngle::getAngle()
{
    s32 endAngle = mEndAngle;
    return toInt((f32)(mStartAngle - endAngle) * (1.0f - mValue)) + endAngle;
}
