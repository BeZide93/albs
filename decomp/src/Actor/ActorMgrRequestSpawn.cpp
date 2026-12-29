#include "Actor/ActorMgrRequestSpawn.hpp"

#include "Actor/ActorModelNum.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The actor is created at the next calc.
void ActorMgr::requestSpawn(ActorParam* param)
{
    ActorProfile* profile = param->mProfile;
    s32 actorModelNum = getActorModelNum(profile->mId);
    s32 i = 0;
    if (actorModelNum != 0) {
        while (profile->mModelResources[i]) {
            i++;
            if ((u32)actorModelNum <= (u32)i) goto L10;
        }
        profile->loadModels(false, 0);
    }
L10:;
    s32 requestNum = mRequestNum;
    s32 requestCapacity = mRequestCapacity;
    if (requestNum < requestCapacity) {
        mRequestNum = requestNum + 1;
        s32 slot = requestNum + mRequestStart;
        if (slot >= requestCapacity) slot -= requestCapacity;
        ActorParam* actorParam = &mRequests[slot];
        actorParam->mProfile = param->mProfile;
        actorParam->mPosition = param->mPosition;
        actorParam->mScale = param->mScale;
        actorParam->mAngleX = param->mAngleX;
        actorParam->mAngleY = param->mAngleY;
        actorParam->mAngleZ = param->mAngleZ;
        copy<2>((void*)actorParam->mArgs, (void*)param->mArgs);
        field<u16>(actorParam, 0x30) = field<u16>(param, 0x30);
        field<s32>(actorParam, 0x32) = field<s32>(param, 0x32);
        field<u16>(actorParam, 0x36) = field<u16>(param, 0x36);
        field<s32>(actorParam, 0x38) = field<s32>(param, 0x38);
        field<u16>(actorParam, 0x3C) = field<u16>(param, 0x3C);
        copySixBytes(&actorParam->mRailWaitFrames, &param->mRailWaitFrames);
        actorParam->mFloatArg = param->mFloatArg;
        actorParam->mPlacementType = param->mPlacementType;
        actorParam->mParentId = param->mParentId;
        actorParam->mRoom = (u16)param->mRoom;
        actorParam->mPlacedRoom = (u16)param->mPlacedRoom;
        actorParam->mPlacementId = (u16)param->mPlacementId;
        actorParam->mSerial = (u16)param->mSerial;
        actorParam->mLinkCount = param->mLinkCount;
        actorParam->mRailCount = param->mRailCount;
        memcpy((void*)actorParam->mLinks, (void*)param->mLinks, 0x240);
        f32 rails = flt(param->mRails[1]);
        f32 rails2 = flt(param->mRails[2]);
        f32 rails3 = flt(param->mRails[3]);
        f32 rails4 = flt(param->mRails[4]);
        f32 rails5 = flt(param->mRails[5]);
        f32 rails6 = flt(param->mRails[6]);
        f32 rails7 = flt(param->mRails[7]);
        (f32&)actorParam->mRails[0] = flt(param->mRails[0]);
        (f32&)actorParam->mRails[1] = rails;
        (f32&)actorParam->mRails[2] = rails2;
        (f32&)actorParam->mRails[3] = rails3;
        (f32&)actorParam->mRails[4] = rails4;
        (f32&)actorParam->mRails[5] = rails5;
        (f32&)actorParam->mRails[6] = rails6;
        (f32&)actorParam->mRails[7] = rails7;
        actorParam->mModelName = param->mModelName;
        requestNum = field<s32>(param, 0x2C0);
        field<s32>(actorParam, 0x2C0) = requestNum;
    }
}
