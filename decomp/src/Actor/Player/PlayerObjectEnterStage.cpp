#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerColliders.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerStateDamage.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Actor/Player/WallContacts.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Field/Course.hpp"
#include "Field/MapEntrance.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayerObject::enterStage(StageEntrance* entrance)
{
    f32 y;
    sead::Heap* heap;
    f32 x;
    if (mAreItemModelsNew) {
        sead::Heap* playerItemHeap = sGameResourceMgr->getPlayerItemHeap();
        if (!playerItemHeap) {
            heap = (sead::Heap*)1;
        } else {
            heap = sHeapMgr->setCurrentHeap(playerItemHeap);
        }
        data_0070BB68 = 1;
        for (s32 i = 0; i < 0x19; i++) {
            PlayerPart* parts = mParts[i];
            parts->loadModel();
        }
        data_0070BB68 = -1;
        sead::Heap* heap2 = heap;
        if ((u32)(s32)heap != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    }
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        mLife.add(mLife.mLifeMax - mLife.mLife);
    } else if (mLife.mLife == 0 && mRefillsLifeOnEnter && (u16)mStateMgr->mState != 0x28) {
        s32 refill = mLife.mLifeMax >> 3;
        if ((u32)refill < 3) refill = 3;
        mLife.add((u32)(refill << 0x1A) >> 0x18);
    }
    mRefillsLifeOnEnter = false;
    for (s32 slot = 0; slot < 3; slot++) {
        mItemSlots[slot].dropLostItem();
    }
    if ((u16)mStateMgr->mState == 0x28) {
        SafePoint* safePoint = &mMover->mSafePoint;
        mPrevPosition = safePoint->mPosition;
        f32 x5 = safePoint->mPosition.x;
        y = safePoint->mPosition.y;
        mPosition.z = safePoint->mPosition.z;
        mPosition.x = x5;
        mPosition.y = y;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mAngle = 0;
    } else {
        mPrevPosition = entrance->mPosition;
        mPosition = entrance->mPosition;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        mAngle = entrance->mAngle;
    }
    bool isNotCrossing = mStateMgr->isNotCrossingWorlds();
    if (isNotCrossing) {
        mWallScaleGoal = 1.0f;
        mWallInfo.reset();
        mWallTracer->clearActor();
    }
    mCarriedId = 0;
    mIsHidden = false;
    mIsVisible = true;
    mMagic->reset();
    mInput->reset();
    mMover->enterStage();
    mColliders->update();
    mStateMgr->enterStage();
    mCameraTarget->reset();
    mModel->setVisible(false);
    mMover->setFrescoVisible(false);
    for (s32 j = 0; j < 0x19; j++) {
        PlayerPart* parts2 = mParts[j];
        if (parts2) parts2->setVisible(false);
    }
    mModel->mAngleX = 0;
    mModel->setLookAt(false, &mPosition, 0.1f, 0.5f);
    updateModel();
    field<u8>(this, 0x6B9) = 1;
    field<u8>(this, 0x6BA) = 1;
    mModel->setVisible(true);
    mIsInFightStance = false;
    mIsLifeLocked = false;
    mShadowScale = 1.0f;
    mSandPillarHeight = -9999.0f;
    mModelOffsetY = 0.0f;
    mIsLowLifeSoundOff = false;
    mIsEscapeDisabled = false;
    mIsWallInDisabled = false;
    mIsCollisionOff = false;
    mIsWallInDisabledByArea = false;
    mPrevAngle = mAngle;
    mMagic->setExtended(mItems.mLevels[38] != 0 ? 1 : 0);
    bool isDemo = DemoMgr::isDemoStage();
    if (!isDemo && sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        setSilhouetteEnabled(true);
        return;
    }
    mStateMgr->changeState(0x90);
    mStateMgr->update(mColliders, true);
}

void PlayerObjectMgr::load(PlayerSaveData* data)
{
    mPlayer->load(data);
}

void PlayerObject::load(PlayerSaveData* data)
{
    if (sSceneMgr->mSceneKind != cSceneKind_MainGame) return;
    mItems.load(data);
    mLife.load(data);
    s32 buttonItems = data->mButtonItems[0];
    s32 buttonItems2 = data->mButtonItems[1];
    s32 buttonItems3 = data->mButtonItems[2];
    if ((u32)(buttonItems + 2) >= 0x1A) buttonItems = -1;
    if ((u32)(buttonItems2 + 2) >= 0x1A) buttonItems2 = -1;
    if ((u32)(buttonItems3 + 2) >= 0x1A) buttonItems3 = -1;
    mItemSlots[0].setItem((ItemId)buttonItems, false, true);
    mItemSlots[2].setItem((ItemId)buttonItems2, false, true);
    mItemSlots[1].setItem((ItemId)buttonItems3, false, true);
}
