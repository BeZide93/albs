#include "Actor/TagCameraFocusEnemy.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Camera/CameraFocusEvent.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

extern s32 data_006A465C;
extern s32 data_006A4660;

void TagCameraFocusEnemy::onEventEnd()
{
    f32 x;
    TagCameraFocusEnemyNode** it = mEnemyIds.ptrs();
    TagCameraFocusEnemyNode** end = &it[mEnemyIds.mPtrNum];
    while (it != end) {
        Actor* actor = sActorMgr->mTable.findById((s32)(*it)->mNext);
        if (actor) {
            actor = sead::DynamicCast<EnemyBase>(actor);
            Actor* enemy = actor;
            if (enemy) vcall<void>(enemy, 0x70);
        }
        it = &it[1];
    }
    if (bits(mStartScale.x) == 0x3F800000) {
        mIsDead = true;
    } else {
        mHasEnded = true;
        mFocusFrames = 0;
        mIsFlag0On = true;
    }
}

void TagCameraFocusEnemy::onEventCalc(Event* event)
{
    sead::Vector3f target;
    if (mNeedsRequest) {
        f32 z = mPosition.z;
        s16 cameraNum = mArgs[0];
        copy<2>(&target, &mPosition);
        target.z = z;
        MainCamera* camera = sCameraMgr->mCamera;
        if (cameraNum == 0) {
            camera->getParam(&mCameraParam);
            mCameraParam.mStartFrames = 0x1E;
            mCameraParam.mEndFrames = 0x1E;
            target = camera->mAt;
        } else {
            CameraParam* cameraParam = &sCameraParams[(u8)cameraNum];
            mCameraParam.mFovy = cameraParam->mFovy;
            mCameraParam.mAngleX = cameraParam->mAngleX;
            mCameraParam.mAngleY = cameraParam->mAngleY;
            mCameraParam.mDistance = cameraParam->mDistance;
            f32 factor = cameraParam->mStereoParam.mFactor;
            f32 x = field<f32>(cameraParam, 0x18);
            mCameraParam.mStereoParam.mLevelDistance = cameraParam->mStereoParam.mLevelDistance;
            mCameraParam.mStereoParam.mFactor = factor;
            field<f32>(this, 0x4D8) = x;
            mCameraParam.mAtOffset = cameraParam->mAtOffset;
            mCameraParam.mStartFrames = cameraParam->mStartFrames;
            mCameraParam.mEndFrames = cameraParam->mEndFrames;
            target.y += mCameraParam.mAtOffset.y;
            mCameraParam.mAngleY = camera->mAngleY;
        }
        CameraFocusEvent* focusEvent = mEvent;
        focusEvent->requestWithCamera(&target, &mCameraParam, false);
        mFocusFrames = mArgs[1];
        mNeedsRequest = false;
    }
}

bool TagCameraFocusEnemy::listEnemies()
{
    sead::ListNode* next2;
    CameraFocusEvent* event = mEvent;
    sead::ListNode* next = event->mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&event->mActiveActors) {
        do {
            next2 = next->mNext;
            next->erase();
            event->mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)event->mFreeNode;
            event->mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = next2;
        } while ((s32)next2 != (s32)&event->mActiveActors);
    }
    s32 i = 0;
    if (mEnemyIds.mPtrNum > 0) {
        do {
            TagCameraFocusEnemyNode* p = mEnemyIds.unsafeAt(i);
            i++;
            p->mNext = mFreeNode;
            mFreeNode = p;
        } while (mEnemyIds.mPtrNum > i);
    }
    mEnemyIds.mPtrNum = 0;
    u8 linkCount = mLinkCount;
    s32 hasEnemies = 0;
    s32 link = 0;
    if (linkCount > 0) {
        do {
            s16 placementId = mLinks[link * 3];
            if (placementId > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
                if (actorBase && mEvent->addActiveActor(actorBase->mId)) {
                    s32 id = actorBase->mId;
                    if (mEnemyIds.mPtrNumMax > mEnemyIds.mPtrNum) {
                        TagCameraFocusEnemyNode* freeNode = mFreeNode;
                        if (freeNode) {
                            mFreeNode = freeNode->mNext;
                            freeNode->mNext = (TagCameraFocusEnemyNode*)id;
                        }
                        mEnemyIds.pushBack(freeNode);
                    }
                    hasEnemies = 1;
                }
            }
            link++;
        } while (linkCount > link);
        if (hasEnemies != 0) {
            TagCameraFocusEnemyNode** it = mEnemyIds.ptrs();
            TagCameraFocusEnemyNode** end = &it[mEnemyIds.mPtrNum];
            while (it != end) {
                Actor* actor = sActorMgr->mTable.findById((s32)(*it)->mNext);
                if (actor) {
                    Actor* enemy = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)EnemyBase::getRuntimeTypeInfoStatic());
                    if (enemy) enemy = actor;
                    if (enemy) vcall<void>(enemy, 0x6C);
                }
                it = &it[1];
            }
        }
    }
    return hasEnemies;
}

bool TagCameraFocusEnemy::isInRange()
{
    return true;
}

void TagCameraFocusEnemy::calc()
{
    f32 x;
    if (!mIsPrepared) {
        mIsPrepared = true;
        mIsFlag0On = true;
        mIsFlag1On = false;
        u8 linkCount = mLinkCount;
        for (s32 i = 0; i < linkCount; i++) {
            s16 placementId = mLinks[i * 3];
            if (placementId > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(placementId, 0);
                if (actorBase) {
                    actorBase = sead::DynamicCast<EnemyBase>(actorBase);
                    vcall<void>(actorBase, 0x74);
                }
            }
        }
    }
    bool wasFlag0On = mIsFlag0On;
    mIsFlag0On = isFlagOn(0);
    bool wasFlag1On = mIsFlag1On;
    bool flag1 = isFlagOn(1);
    mIsFlag1On = flag1;
    s32 v6 = bits(mStartScale.x);
    s32 v7 = 0x3F800000;
    if (v6 != v7) {
        v6 = mHasEnded;
        v7 = 0;
    }
    bool hasFlag0TurnedOn = mHasFlag0TurnedOn;
    if (v6 == v7) {
        if (hasFlag0TurnedOn || mHasFlag1TurnedOff) goto L69;
    } else {
        if (hasFlag0TurnedOn) {
            mHasFlag0TurnedOn = false;
            mHasEnded = false;
        }
        if (mHasFlag1TurnedOff) {
            mHasFlag1TurnedOff = false;
            mHasEnded = false;
        }
    }
    if (!wasFlag0On && mIsFlag0On) mHasFlag0TurnedOn = true;
    if (mFlagNums[1] != 0 && wasFlag1On && !flag1) mHasFlag1TurnedOff = true;
    if (!mHasFlag0TurnedOn && !mHasFlag1TurnedOff) return;
L69:;
    s32 focusFrames = mFocusFrames;
    mHasEnded = false;
    if (focusFrames == 0) {
        if ((wasFlag0On & ~wasFlag1On) != 0) goto L6F;
    } else if (focusFrames != 0) {
        goto L6F;
    }
    if (!listEnemies()) return;
    mNeedsRequest = true;
    return;
L6F:;
    if (isFocusOver()) {
        CameraFocusEvent* event = mEvent;
        if (!event->mIsEndRequested) event->requestEnd(mCameraParam.mEndFrames);
    }
}

bool TagCameraFocusEnemy::isFocusOver()
{
    s32 result;
    CameraFocusEvent* event = mEvent;
    Event* current = sEventMgr->mCurrent;
    if (current && current == event) {
        TagCameraFocusEnemyNode** it = mEnemyIds.ptrs();
        s32 isFree = 1;
        TagCameraFocusEnemyNode** end = &it[mEnemyIds.mPtrNum];
        if (it != end) {
            for (;;) {
                Actor* actor = sActorMgr->mTable.findById((s32)(*it)->mNext);
                if (actor) {
                    actor = sead::DynamicCast<EnemyBase>(actor);
                    if (actor && field<u8>(actor, 0x829) != 0) break;
                }
                it = &it[1];
                if (it == end) goto L39;
            }
            isFree = 0;
        }
    L39:;
        s32 focusFrames = mFocusFrames;
        if (focusFrames > 0) mFocusFrames = focusFrames - 1;
        if (isFree != 0 && mFocusFrames == 0) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

TagCameraFocusEnemy::TagCameraFocusEnemy(ActorParam* param)
    : Actor(param)
{
    mEnemyIds.mPtrNum = 0;
    mEnemyIds.mPtrNumMax = 0;
    mEnemyIds.ptrs() = NULL;
    mFreeNode = NULL;
    mNodes = NULL;
    if (mNodeBuffer) {
        s32 index = 0;
        s32 i = 0xF;
        mFreeNode = &mNodeBuffer[0];
        do {
            i--;
            mNodeBuffer[index].mNext = &mNodeBuffer[index + 1];
            index++;
        } while (i != 0);
        mNodeBuffer[15].mNext = NULL;
        mNodes = &mNodeBuffer[0];
        ((sead::PtrArrayImpl*)&mEnemyIds)->setBuffer(16, (void*)mEnemyIdBuffer);
    }
    mIsPrepared = false;
    mNeedsRequest = false;
    mHasFlag0TurnedOn = false;
    mHasFlag1TurnedOff = false;
    mHasEnded = false;
    mEvent = NULL;
    s32 v3 = data_006A465C;
    s32 v4 = data_006A4660;
    mEndDelegate.mOwner = this;
    mEndDelegate.mFunction[0] = v3;
    mEndDelegate.mFunction[1] = v4;
    mFocusFrames = 0;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mIsFlag0On = true;
    mIsFlag1On = false;
    mEvent = new CameraFocusEvent("\223\107\222\215\226\332\203\112\203\201\203\211\203\136\203\117\203\103\203\170\203\223\203\147" /* 敵注目カメラタグイベント */, mId, 0, true);
    registerEventReceiver();
    mEvent->mEndCallback = (EventCallback*)&mEndDelegate;
    mFlags |= 2;
}

TagCameraFocusEnemy::~TagCameraFocusEnemy()
{

}
