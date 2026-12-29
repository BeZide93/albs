#include "Field/MapRoomParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Camera/CameraLimitArea.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Field/MapRoom.hpp"
#include "Library/ListConstruct.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void MapRoom::executeSleep()
{

}

void MapRoom::executeActive()
{

}

// Waits until the room's actors are there.
void MapRoom::executeFadeIn()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2->mRequestNum != 0) return;
    if (sActorMgr2->mNewActors.mCount != 0) return;
    f32 fade = mFade + 0.05f;
    if (fade > 1.0f) fade = 1.0f;
    mFade = fade;
    if (fade < 1.0f) return;
    mStateMachine.change(cState_Active);
}

void MapRoom::executeDestroy()
{
    mStateMachine.change(cState_Sleep);
}

void MapRoom::executeFadeOut()
{
    f32 fade = mFade - 0.05f;
    if (fade < 0.0f) fade = 0.0f;
    mFade = fade;
    if (!(fade <= 0.0f)) return;
    mStateMachine.change(cState_Destroy);
}

void MapRoom::startCameraLimit()
{
    CameraLimitArea* cameraLimitArea = mCameraLimitArea;
    if (!cameraLimitArea) return;
    vcall<void>(cameraLimitArea, 0x8);
}

void MapRoom::enterSleep()
{
    mFade = 0.0f;
}

MapRoom::MapRoom()
{
    f32 x;
    mMinX = 3.40282347e38f;
    mFloorHeight = 3.40282347e38f;
    mMinZ = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    mParam.mAngleX = 0;
    mParam.mAngleY = 0;
    mParam.mAngleZ = 0;
    mParam.mPlacementType = 0;
    mParam.mParentId = 0;
    field<s32>(this, 0x2DC) = 0;
    mParam.reset();
    mStateMachine.mOwner = NULL;
    mShownRooms.mPtrNum = 0;
    mShownRooms.mPtrNumMax = 0;
    mShownRooms.mPtrs = NULL;
    mShownRooms.setBuffer(4, (void*)mShownRoomBuffer);
    mLinkedRooms.mPtrNum = 0;
    mLinkedRooms.mPtrNumMax = 0;
    mLinkedRooms.mPtrs = NULL;
    mLinkedRooms.setBuffer(4, (void*)mLinkedRoomBuffer);
    mEntranceNum = 0;
    mCameraLimitArea = NULL;
    mRailNum = 0;
    mFade = 0.0f;
    mSceneEnvIndex = -1;
    mFadePriority = 0;
    mHasActors = false;
    mKeepsCameraOut = false;
    __aeabi_vec_ctor_nocookie_nodtor(&mCollisionLists, (void*)&constructListImpl_00689C78, 0xC, 0xF);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mCollisionLists.mBodies, (void*)&constructListImpl, 0xC, 6);
    mCollisionLists.mRoom = -1;
    field<u8>(this, 0x500) = 0;
    mCollisionLists.mListNode.mPrev = NULL;
    mCollisionLists.mListNode.mNext = NULL;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &MapRoom::enterSleep, &MapRoom::executeSleep, NULL);
    mStateMachine.registerState(cState_FadeIn, "cState_FadeIn", &MapRoom::enterFadeIn, &MapRoom::executeFadeIn, NULL);
    mStateMachine.registerState(cState_Active, "cState_Active", &MapRoom::enterActive, &MapRoom::executeActive, NULL);
    mStateMachine.registerState(cState_FadeOut, "cState_FadeOut", &MapRoom::enterFadeOut, &MapRoom::executeFadeOut, NULL);
    mStateMachine.registerState(cState_Destroy, "cState_Destroy", &MapRoom::enterDestroy, &MapRoom::executeDestroy, NULL);
    mStateMachine.change(cState_Sleep);
    s32 i = 0;
    s32 j = 64;
    do {
        s16* entranceIndex = &mEntrances[i];
        j--;
        i++;
        *entranceIndex = -1;
    } while (j != 0);
}

MapRoom::~MapRoom()
{
    CollisionMgr* sCollisionMgr2 = sCollisionMgr;
    if (sCollisionMgr2) {
        sead::ListNode* listNode = (sead::ListNode*)((u8*)this + sCollisionMgr2->mActiveListsOffset + 0x400);
        if (listNode->mNext || listNode->mPrev) {
            listNode->erase();
            sCollisionMgr2->mActiveLists.mCount--;
        }
    }
}
