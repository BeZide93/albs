#include "Actor/AreaCameraOffset.hpp"

#include "Actor/Actor.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool AreaCameraOffset::isInRange()
{
    return Actor::isInRange();
}

void AreaCameraOffset::calc()
{
    f32 x;
    if (mIsActive) return;
    mOffset.x = (f32)mArgs[0] * 0.01f;
    mOffset.y = 0.0f;
    mOffset.z = (f32)mArgs[1] * 0.01f;
    mIsActive = true;
    mShape->update();
}

AreaCameraOffset::~AreaCameraOffset()
{
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) sCameraMgr2->removeOffsetArea(mId);
}

bool CameraMgr::removeOffsetArea(s32 actorId)
{
    s32 i = 0;
    for (;;) {
        s32* p = &mOffsetAreaIds[safeIndex(i, 8)];
        if (*p != 0) {
            s32* p2 = &mOffsetAreaIds[safeIndex(i, 8)];
            if (*p2 == actorId) break;
            i++;
            if (i < 8) continue;
        }
        return false;
    }
    while (i < 7) {
        s32* p3 = &mOffsetAreaIds[safeIndex(i, 8)];
        s32* p4 = &mOffsetAreaIds[safeIndex(i + 1, 8)];
        i++;
        *p3 = *p4;
    }
    mOffsetAreaIds[7] = 0;
    return true;
}
