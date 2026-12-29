#include "Camera/TagCameraAddDistance.hpp"

#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void TagCameraAddDistance::calc()
{
    apply();
}

void TagCameraAddDistance::apply()
{
    s32 args;
    if (mFlagNums[0] != 0) {
        args = isFlagOn(0);
        if (args == 0) return;
    }
    args = isFlagOn(1);
    if (args == 0) {
        if (mIsOwnRoomOnly) {
            s16 room = mRoom;
            args = sMapMgr->getCurrentRoom();
            if (room != args) return;
        }
        sCameraMgr->setAddDistance(mFloatArg);
        s16 args2 = mArgs[0];
        if (args2 != 0) sCameraMgr->setAddAngleX(toInt((f32)args2 * 0.01f * 0.011111111f * 1073741824.0f));
        args = (u16)mArgs[3];
        if ((args & 2) != 0) sCameraMgr->ignoreFixedHeight();
    }
}

bool TagCameraAddDistance::isInRange()
{
    return true;
}

TagCameraAddDistance::~TagCameraAddDistance()
{

}
