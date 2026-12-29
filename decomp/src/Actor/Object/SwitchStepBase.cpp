#include "Actor/Object/SwitchStepBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

// 0 up, 1 going down, 2 down, 3 coming up.
void SwitchStepBase::changeState(u8 state)
{
    if (state != 0) {
        if (state == 1) {
            showPressed(true);
            u16 pressFrames = mPressFrames;
            mTimer.mDuration = pressFrames;
            if (pressFrames == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)pressFrames;
            }
            mTimer.mTime = 0;
            playSE(sead::SafeString("SE_Switch_ON"), NULL);
        } else if (state != 2 && state == 3) {
            showPressed(false);
            u16 pressFrames2 = mPressFrames;
            mTimer.mDuration = pressFrames2;
            if (pressFrames2 == 0) {
                mTimer.mRate = 0.0f;
            } else {
                mTimer.mRate = 1.0f / (f32)(u32)pressFrames2;
            }
            mTimer.mTime = 0;
            playSE(sead::SafeString("SE_Switch_OFF"), NULL);
        }
    }
    mState = state;
}

void SwitchStepBase::showPressed(bool isPressed)
{
    if (!mHasPressedMesh) {
        mModel->setVisible(isPressed ^ 1);
        return;
    }
    s32 actorId = getActorId();
    if (actorId != cActorId_MojSwitchStep) {
        s32 v3 = mModel->findMesh("Switch_on");
        mModel->setMeshVisible(isPressed, v3);
        s32 v7 = mModel->findMesh("Switch_off");
        mModel->setMeshVisible(isPressed ^ 1, v7);
        return;
    }
    s32 v11 = mModel->findMesh("SwitchOn");
    mModel->setMeshVisible(isPressed, v11);
    s32 v15 = mModel->findMesh("SwitchOff");
    mModel->setMeshVisible(isPressed ^ 1, v15);
}

void SwitchStepBase::calc()
{
    u32 time;
    if (!mHasPresserIds) {
        for (s32 i = 0; mPresserNum > i; i++) {
            s16 links = mLinks[i * 3];
            if (links > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
                if (actorBase) mPresserIds[safeIndex(i, 0x60)] = actorBase->mId;
            }
        }
        mHasPresserIds = true;
    }
    ActorModel* model = mModel;
    if (model && (!mHasPressedMesh || model->mIsVisible)) {
        u8 state = mState;
        if (state == 0) {
            bool v = isSteppedOn();
            if (v) changeState(1);
        } else {
            if (state == 1) {
                time = mTimer.mTime;
                if (mTimer.mDuration <= time) {
                    sMapMgr->setFlag(mFlagNums[0], mFlagKinds[0], mFlagValue);
                    if (!mIsReleasable) goto L76;
                    changeState(2);
                    goto L76;
                }
            } else {
                if (state == 2) {
                    bool v9 = isSteppedOn();
                    if (v9) goto L76;
                    changeState(3);
                    goto L76;
                }
                if (state != 3) goto L76;
                time = mTimer.mTime;
                if (mTimer.mDuration <= time) {
                    sMapMgr->setFlag(mFlagNums[0], mFlagKinds[0], mFlagValue ? 0 : 1);
                    changeState(0);
                    goto L76;
                }
            }
            mTimer.mTime = (s32)time + 1;
        }
    }
L76:;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

SwitchStepBase::SwitchStepBase(ActorParam* param)
    : Actor(param)
{
    mRadius = 0.5f;
    mOtherRadius = 0.5f;
    mHeight = 0.5f;
    mPressFrames = 5;
    mHasPressedMesh = true;
    mModel = NULL;
    mTimer.mDuration = 0x1E;
    mTimer.mTime = 0;
    mTimer.mRate = 1.0f;
    mState = 0;
    mExtraPresserId = mId;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mPresserIds, (void*)&constructActorHandle, 4, 0x60);
    mPresserNum = param->mLinkCount;
    mHasPresserIds = false;
    mFlagValue = (u16)param->mArgs[1] == 0 ? 1 : 0;
    s32 args = (u16)param->mArgs[2];
    if (args != 1) args = 0;
    mIsReleasable = args;
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
}

bool SwitchStepBase::isSteppedOn()
{
    bool v;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    f32 radius = mRadius;
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    f32 x = playerPosition->y - mPosition.y;
    if (mState == 2) {
        if (x < -0.1f || !(mHeight > x)) goto L2A;
        f32 x2 = radius + 0.08f;
        f32 x3 = playerPosition->x - mPosition.x;
        f32 x4 = playerPosition->z - mPosition.z;
        if (!(x3 * x3 + x4 * x4 < x2 * x2)) goto L2A;
    } else {
        if (x < -0.0001f || !(mHeight > x)) goto L2A;
        f32 x5 = playerPosition->x - mPosition.x;
        f32 x6 = playerPosition->z - mPosition.z;
        if (!(x5 * x5 + x6 * x6 < radius * radius)) goto L2A;
    }
    v = sPlayerMgr2->isPlayerState(0x46);
    if (!v) return true;
L2A:;
    for (s32 i = 0; mPresserNum > i; i++) {
        s32* p = &mPresserIds[safeIndex(i, 0x60)];
        if (*p != 0) {
            Actor* actor = sActorMgr->mTable.findById(mPresserIds[safeIndex(i, 0x60)]);
            if (actor) {
                s32 actorId = actor->getActorId();
                f32 x7 = actor->mPosition.y - mPosition.y;
                u8 state = mState;
                f32 x8 = actorId == cActorId_EnemyFallMaster ? mOtherRadius : mRadius;
                if (state == 2) {
                    if (x7 >= -0.1f && mHeight > x7) {
                        f32 x9 = x8 + 0.08f;
                        f32 x10 = actor->mPosition.x - mPosition.x;
                        f32 x11 = actor->mPosition.z - mPosition.z;
                        if (x9 * x9 > x10 * x10 + x11 * x11) return true;
                    }
                } else if (x7 >= -0.0001f && mHeight > x7) {
                    f32 x12 = actor->mPosition.x - mPosition.x;
                    f32 x13 = actor->mPosition.z - mPosition.z;
                    if (x8 * x8 > x12 * x12 + x13 * x13) return true;
                }
            }
        }
    }
    s32 extraPresserId = mExtraPresserId;
    if (extraPresserId != mId && extraPresserId != 0) {
        Actor* actor2 = sActorMgr->mTable.findById(extraPresserId);
        if (actor2) {
            f32 radius2 = mRadius;
            f32 x14 = actor2->mPosition.y - mPosition.y;
            if (mState == 2) {
                if (x14 >= -0.1f && mHeight > x14) {
                    f32 x15 = radius2 + 0.08f;
                    f32 x16 = actor2->mPosition.x - mPosition.x;
                    f32 x17 = actor2->mPosition.z - mPosition.z;
                    if (x16 * x16 + x17 * x17 < x15 * x15) return true;
                }
            } else if (x14 >= -0.0001f && mHeight > x14) {
                f32 x18 = actor2->mPosition.x - mPosition.x;
                f32 x19 = actor2->mPosition.z - mPosition.z;
                if (x18 * x18 + x19 * x19 < radius2 * radius2) return true;
            }
        }
    }
    return false;
}
