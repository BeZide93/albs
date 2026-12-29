#include "Actor/ActorParam.hpp"

#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Field/Course.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

DungeonMapClip::DungeonMapClip()
{
    mFloor = 0;
    mIndex = 0;
}

void ActorParam::reset()
{
    __aeabi_memclr(this, 0x2C4);
    mPlacementId = -1;
    mRoom = -1;
    mPlacedRoom = -1;
    mSerial = -1;
    f32 x = sead::Vector3f::ones.x;
    f32 vector3f = flt((s32)data_007A9258);
    mScale.z = flt((s32)data_007A925C);
    mScale.x = x;
    mScale.y = vector3f;
}

ActorParam::ActorParam()
{
    mAngleX = 0;
    mAngleY = 0;
    mAngleZ = 0;
    mPlacementType = 0;
    mParentId = 0;
    field<s32>(this, 0x2C0) = 0;
    reset();
}

void MassRemovedFlags::setRemoved(s32 index)
{
    s32 stage = mStage;
    StageMassFlags* stageFlags = mStageFlags;
    if ((u32)mStageNum > (u32)stage) stageFlags = &stageFlags[stage];
    stageFlags->mFlags[((u32)index >> 5)] = stageFlags->mFlags[((u32)index >> 5)] | lsl(1, index & 0x1F);
}

// Floors count from 1 up and from -1 down; the stages of a dungeon count from its lowest floor.
s32 getStageOfFloor(s32 floor)
{
    CourseInfo* courseInfo = sMapMgr->mCourseInfo;
    s16 bottomFloor = courseInfo->mBottomFloor;
    s16 topFloor = courseInfo->mTopFloor;
    s32 stage = floor + ((bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F)) - 1;
    if (topFloor < 0) stage++;
    if (topFloor * bottomFloor < 0) stage++;
    return stage;
}

void MassRemovedFlags::initStage(ActorParam* param)
{
    s32 stage;
    StageMgr* sStageMgr2 = sStageMgr;
    if ((u32)(sStageMgr2->mLocation.mCourse - 9) > 0xC) {
        stage = sStageMgr2->mLocation.mStage;
    } else {
        s16 room = param->mRoom;
        MapRoom* room2 = NULL;
        if (room >= 0) room2 = sMapMgr->getRoom(room);
        mStage = 0;
        Course course = sStageMgr2->mLocation.mCourse;
        if (course == cCourse_DungeonHera || course == cCourse_DungeonIce || course == cCourse_DungeonGanon) {
            if (!room2) return;
            CourseInfo* courseInfo = sMapMgr->mCourseInfo;
            s16 bottomFloor = courseInfo->mBottomFloor;
            s16 topFloor = courseInfo->mTopFloor;
            stage = (bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F) + room2->mParam.mArgs[1] - 1;
            if (topFloor < 0) stage++;
            if (topFloor * bottomFloor < 0) stage++;
        } else {
            if (!room2) return;
            stage = room2->mParam.mArgs[2];
        }
    }
    mStage = stage;
}
