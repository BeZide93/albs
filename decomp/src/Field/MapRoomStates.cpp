#include "Field/MapRoomStates.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraLimitArea.hpp"
#include "Camera/CameraLimitPolygon.hpp"
#include "Field/Course.hpp"
#include "Field/MapRoom.hpp"
#include "Field/StageLoad.hpp"
#include "Field/StagePlacement.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MapRoom::enterActive()
{
    if (!mHasActors) {
        spawnRoomActors((s16)mIndex);
        mHasActors = true;
    }
    mFade = 1.0f;
}

void MapRoom::enterFadeIn()
{
    if (!mHasActors) {
        spawnRoomActors((s16)mIndex);
        mHasActors = true;
    }
}

void MapRoom::enterDestroy()
{
    mFade = 0.0f;
    if (mHasActors) {
        destroyRoomActors((s16)mIndex);
        mHasActors = false;
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_DungeonHera || course == cCourse_DungeonIce || course == cCourse_DungeonGanon) sMapMgr->updateRecentStages(mParam.mArgs[1], true);
    }
}

void MapRoom::enterFadeOut()
{

}

void MapRoom::setCameraLimitArea(CameraLimitArea* area)
{
    mCameraLimitArea = area;
    if (!area) return;
    field<s32>(area, 0xC) = (s32)this;
    CameraLimitPolygon* limitArea = sead::DynamicCast<CameraLimitPolygon>(area);
    if (limitArea) mKeepsCameraOut = limitArea->mKeepsCameraOut;
}

void MapRoom::setParam(ActorParam* param)
{
    mParam.mProfile = param->mProfile;
    mParam.mPosition = param->mPosition;
    mParam.mScale = param->mScale;
    mParam.mAngleX = param->mAngleX;
    mParam.mAngleY = param->mAngleY;
    mParam.mAngleZ = param->mAngleZ;
    copy<2>((void*)mParam.mArgs, (void*)param->mArgs);
    field<u16>(this, 0x4C) = field<u16>(param, 0x30);
    field<s32>(this, 0x4E) = field<s32>(param, 0x32);
    field<u16>(this, 0x52) = field<u16>(param, 0x36);
    field<s32>(this, 0x54) = field<s32>(param, 0x38);
    field<u16>(this, 0x58) = field<u16>(param, 0x3C);
    copySixBytes(&mParam.mRailWaitFrames, &param->mRailWaitFrames);
    mParam.mFloatArg = param->mFloatArg;
    mParam.mPlacementType = param->mPlacementType;
    mParam.mParentId = param->mParentId;
    mParam.mRoom = (u16)param->mRoom;
    mParam.mPlacedRoom = (u16)param->mPlacedRoom;
    mParam.mPlacementId = (u16)param->mPlacementId;
    mParam.mSerial = (u16)param->mSerial;
    mParam.mLinkCount = param->mLinkCount;
    mParam.mRailCount = param->mRailCount;
    memcpy((void*)mParam.mLinks, (void*)param->mLinks, 0x240);
    f32 rails = flt(param->mRails[1]);
    f32 rails2 = flt(param->mRails[2]);
    f32 rails3 = flt(param->mRails[3]);
    f32 rails4 = flt(param->mRails[4]);
    f32 rails5 = flt(param->mRails[5]);
    f32 rails6 = flt(param->mRails[6]);
    f32 rails7 = flt(param->mRails[7]);
    (f32&)mParam.mRails[0] = flt(param->mRails[0]);
    (f32&)mParam.mRails[1] = rails;
    (f32&)mParam.mRails[2] = rails2;
    (f32&)mParam.mRails[3] = rails3;
    (f32&)mParam.mRails[4] = rails4;
    (f32&)mParam.mRails[5] = rails5;
    (f32&)mParam.mRails[6] = rails6;
    (f32&)mParam.mRails[7] = rails7;
    mParam.mModelName = param->mModelName;
    field<s32>(this, 0x2DC) = field<s32>(param, 0x2C0);
    s16 index = param->mArgs[0];
    mIndex = index;
    mCollisionLists.mRoom = index;
    s32 rails8 = param->mRails[0];
    s32 rails9 = param->mRails[2];
    s32 rails10 = param->mRails[4];
    s32 rails11 = param->mRails[6];
    f32 rails12 = flt(param->mRails[1]);
    f32 rails13 = flt(param->mRails[3]);
    f32 rails14 = flt(param->mRails[5]);
    f32 rails15 = flt(param->mRails[7]);
    mRails[0] = rails8;
    (f32&)mRails[1] = rails12;
    mRails[2] = rails9;
    (f32&)mRails[3] = rails13;
    mRails[4] = rails10;
    (f32&)mRails[5] = rails14;
    mRails[6] = rails11;
    (f32&)mRails[7] = rails15;
    mRailNum = 0;
    if (rails8 >= 0) {
        mRailNum = 1;
        if (rails9 >= 0) {
            mRailNum = 2;
            if (rails10 >= 0) {
                mRailNum = 3;
                if (rails11 >= 0) mRailNum = 4;
            }
        }
    }
    f32 centerY = (mFloorHeight + mMax.y) * 0.5f;
    f32 centerZ = (mMinZ + mMax.z) * 0.5f;
    mCenter.x = (mMinX + mMax.x) * 0.5f;
    mCenter.y = centerY;
    mCenter.z = centerZ;
}
