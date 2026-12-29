#include "Camera/CameraMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CameraMgr::addOffsetArea(s32 actorId)
{
    for (s32 i = 0; i < 8; i++) {
        s32* id = &mOffsetAreaIds[safeIndex(i, 8)];
        if (*id == 0) {
            mOffsetAreaIds[safeIndex(i, 8)] = actorId;
            return;
        }
        s32* id2 = &mOffsetAreaIds[safeIndex(i, 8)];
        if (*id2 == actorId) break;
    }
}

void CameraMgr::setAddAngleX(s32 angleX)
{
    s32 lastAddAngleX = mLastAddAngleX;
    mAddAngleX = angleX;
    mIsAddAngleXChanged = lastAddAngleX != angleX ? 1 : 0;
}
