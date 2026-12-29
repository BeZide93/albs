#include "Actor/Object/ObjMeganeLava.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/S_00725B50.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCameraParam.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

extern S_00725B50* data_007267F8;
extern S_00725B50* data_007267FC;

void ObjMeganeLava::playAnim(s32 anim)
{
    AnimRequest animRequest;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = anim;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = anim;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&animRequest);
}

bool ObjMeganeLava::preCalc()
{
    f32 viewDistanceSq3 = getViewDistanceSq(sCameraMgr->mCamera, &mPosition);
    mModel->setVisible(viewDistanceSq3 <= 400.0f ? 1 : 0);
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mIsPlayerBelow = mPosition.y - playerPosition->y >= 11.0f ? 1 : 0;
    if (!mHasCountedDeadRocks) {
        sActorMgr->mStageWork->mDeadRockNumMax = sActorMgr->countActors(cActorId_EnemyDeadRock) + 1;
        mHasCountedDeadRocks = true;
    }
    return ActorBase::preCalc();
}

void ObjMeganeLava::executeEruption()
{
    f32 distances[16];
    s32 nearest[3];
    s32 r4;
    f32 x;
    if (mIsPlayerBelow) {
        s32 frames = (s32)mFrames + 1;
        mFrames = frames;
        if (frames == 0xF0) {
            sCameraMgr->shake(8);
            return;
        }
        if ((u32)frames >= 0x12C && sead::BitFlagUtil::countOnBit(mGroupMask) > 0) {
            f32 nearestDistanceSq = 100000000.0f;
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            s32 candidateNum = 0;
            f32 playerX = playerPosition->x;
            f32 playerZ = playerPosition->z;
            s32 group = candidateNum;
            do {
                VolcanicBombGroup* volcanicBombGroup = &mGroups[safeIndex(group, 16)];
                if (volcanicBombGroup->mBombNum != 0 && volcanicBombGroup->mFallingNum == 0) {
                    f32 x7 = playerX - volcanicBombGroup->mCenter.x;
                    f32 x8 = playerZ - volcanicBombGroup->mCenter.z;
                    f32 distanceSq = x7 * x7 + x8 * x8;
                    distances[group] = distanceSq;
                    if (distanceSq < nearestDistanceSq) {
                        nearestDistanceSq = distanceSq;
                        r4 = group;
                        candidateNum = 1;
                    }
                } else {
                    distances[group] = -1.0f;
                }
                group++;
            } while ((u32)group < 16);
            if (candidateNum != 0) {
                f32 secondDistanceSq = 64.0f;
                nearest[0] = r4;
                nearest[1] = -1;
                for (s32 i = 0; (u32)i < 16; i++) {
                    if (nearest[0] != i) {
                        f32 otherDistanceSq = distances[i];
                        if (otherDistanceSq > 0.0f && secondDistanceSq > otherDistanceSq) {
                            if (nearest[1] == -1) {
                                secondDistanceSq = otherDistanceSq;
                                candidateNum = 2;
                                nearest[1] = i;
                            } else {
                                if (!(secondDistanceSq > 0.0f) && secondDistanceSq == 0.0f) sPadMgr->mRandom.getU32();
                                secondDistanceSq = otherDistanceSq;
                                nearest[1] = i;
                            }
                        }
                    }
                }
                if (candidateNum > 0) {
                    s32 chosenGroup = nearest[0];
                    if (candidateNum > 1) {
                        u32 pick = sPadMgr->mRandom.getU32(candidateNum);
                        chosenGroup = nearest[pick];
                    }
                    mGroups[safeIndex(chosenGroup, 16)].startFall();
                }
                mFrames = 0;
            }
        }
    }
}

void ObjMeganeLava::executeEventWait()
{
    if (isFlagOn(0)) mIsEventRequested = true;
}

bool VolcanicBombGroup::add(ObjVolcanicBomb* bomb)
{
    sead::Vector3f center;
    sead::Vector3f sum;
    sead::Vector3f* vector3f;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    f32 x;
    s32 bombNum = 0;
    s32 slot = bombNum;
    s32 isAdded = bombNum;
    sum.x = 0.0f;
    sum.y = 0.0f;
    sum.z = 0.0f;
    do {
        s32* p = &mBombIds[slot];
        s32 bombId = *p;
        if (bombId == 0) {
            if (isAdded != 0) goto L43;
            vector3f = &sum;
            vector3f2 = &bomb->mPosition;
            *p = bomb->mId;
            isAdded = 1;
            bombNum++;
            vector3f3 = vector3f;
        } else {
            Actor* actor = sActorMgr->mTable.findById(bombId);
            if (((s32)data_00725B44 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00725B44) != 0) data_00725B48 = (s32)data_006F64F4;
            if (!actor || !actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48)) actor = NULL;
            if (!actor) {
                mBombIds[slot] = 0;
                goto L43;
            }
            vector3f3 = &sum;
            vector3f2 = &actor->mPosition;
            bombNum++;
            vector3f = vector3f3;
        }
        vector3f3->setAdd(*vector3f, *vector3f2);
    L43:;
        slot++;
    } while (slot != 6);
    if (isAdded != 0) {
        sum.y = 0.0f;
        center.setDiv(sum, (f32)bombNum);
        mCenter = center;
        mBombNum++;
    }
    return isAdded;
}

// One in twenty falls as a copy; if there are too few of them, one of the others becomes an EnemyDeadRock.
void VolcanicBombGroup::startFall()
{
    s32 i = 0;
    S_00725B50* s_00725B50 = (S_00725B50*)sActorMgr->countActors(cActorId_EnemyDeadRock);
    s32 canSpawnDeadRock = (u32)(s32)s_00725B50 < (u32)sActorMgr->mStageWork->mDeadRockNumMax ? 1 : 0;
    if (i != 6) {
        s_00725B50 = (S_00725B50*)data_006F5D5C;
        S_00725B50* s_00725B502 = s_00725B50;
        do {
            s32 bombIds = mBombIds[i];
            if (bombIds != 0) {
                Actor* actor = sActorMgr->mTable.findById(bombIds);
                s_00725B50 = data_007267F8;
                if (((s32)s_00725B50 & 1) == 0) {
                    s_00725B50 = (S_00725B50*)__cxa_guard_acquire((s32*)&data_007267F8);
                    if (s_00725B50) {
                        data_007267FC = s_00725B502;
                        s_00725B50 = (S_00725B50*)&data_007267F8;
                    }
                }
                if (actor) {
                    s_00725B50 = (S_00725B50*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_007267FC);
                    if (s_00725B50) goto L36;
                }
                actor = NULL;
            L36:;
                if (actor) {
                    u32 chance = sPadMgr->mRandom.getU32(0x64);
                    if (chance >= 5) {
                        ((ObjVolcanicBomb*)actor)->startFall(false);
                        if (canSpawnDeadRock != 0 && sPadMgr->mRandom.getU32(0x64) < 5) {
                            canSpawnDeadRock = 0;
                            field<u8>(actor, 0x4D1) = 1;
                        }
                    } else {
                        ((ObjVolcanicBomb*)actor)->startFall(true);
                    }
                    s_00725B50 = (S_00725B50*)mFallingNum;
                    mFallingNum = (s32)((u8*)s_00725B50 + 0x1);
                }
            }
            i++;
        } while (i != 6);
    }
}

VolcanicBombGroup::VolcanicBombGroup()
{
    __aeabi_vec_ctor_nocookie_nodtor(this, (void*)&constructActorHandle, 4, 6);
}

void ObjMeganeLava::enterEruption()
{

}

void ObjMeganeLava::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    if (event) return;
    if ((u8)mStateMachine.mState == cState_EventWait && mIsEventRequested) {
        cameraParam.mFovy = 20.0f;
        cameraParam.mAngleX = sMeganeLavaCameraAngleX;
        cameraParam.mAngleY = sMeganeLavaCameraAngleY;
        cameraParam.mDistance = 30.0f;
        cameraParam.mStereoParam.mLevelDistance = 15.5f;
        cameraParam.mStereoParam.mFactor = 0.45f;
        field<s32>(&cameraParam, 0x18) = 0;
        cameraParam.mAtOffset = *&sMeganeLavaCameraOffset;
        cameraParam.mStartFrames = 0x3C;
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&mPosition, &cameraParam, false)) mStateMachine.change(cState_Event);
    }
}

void ObjMeganeLava::enterEventWait()
{
    mIsEventRequested = false;
}

bool ObjVolcanicBomb::joinGroup()
{
    if (this) {
        ActorMgr* sActorMgr2 = sActorMgr;
        s32 meganeLavaId = sActorMgr2->mStageWork->mMeganeLavaId;
        if (meganeLavaId != 0) {
            Actor* actor = sActorMgr2->mTable.findById(meganeLavaId);
            ObjMeganeLava* objMeganeLava = sead::DynamicCast<ObjMeganeLava>(actor);
            if (objMeganeLava) {
                s16 args = mArgs[1];
                if ((u32)args < 16 && objMeganeLava->mGroups[args].add(this)) {
                    objMeganeLava->mGroupMask |= lsl(1, args);
                    return true;
                }
            }
        }
    }
    return false;
}

void ObjMeganeLava::calc()
{
    ActorModel* model = mModel;
    if (model && model->mIsVisible) {
        Animator* animator = mAnimator;
        if (animator) {
            animator->update();
            mAnimator->apply(mModel, 0);
        }
        Animator* materialAnimator = mMaterialAnimator;
        if (materialAnimator) {
            materialAnimator->update();
            mMaterialAnimator->apply(mModel, 0);
        }
        mModel->updateMatrix();
    }
    mStateMachine.execute();
}

ObjMeganeLava::ObjMeganeLava(ActorParam* param)
    : Actor(param), mModel(createModel(1, 0, 0, true, 0, 0)), mCameraEvent(new CameraEvent("\211\316\216\122\222\145\203\103\203\170\203\223\203\147" /* 火山弾イベント */, mId, 0, true))
{
    f32 x;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mGroupMask = 0;
    mFrames = 0;
    mIsEventRequested = false;
    mIsPlayerBelow = true;
    mHasCountedDeadRocks = false;
    sActorMgr->mStageWork->mMeganeLavaId = mId;
    ModelResource* modelResources = mProfile->mModelResources[0];
    mAnimator = createAnimator(2, true);
    Animator* materialAnimator = new Animator(2, sEmptyString, 1);
    ActorModel* model = mModel;
    mMaterialAnimator = materialAnimator;
    if (!model || !mAnimator || !materialAnimator || !modelResources) {
        mIsDead = true;
        return;
    }
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* safeString = &sObjMeganeLavaAnimNames[i];
        mAnimator->loadResource_00169688(i, *safeString, modelResources);
        mMaterialAnimator->loadResource(i, *safeString, modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    playAnim(0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, mStartAngleY, &mStartPosition);
    mModel->updateMatrix();
    s32 j = 0;
    do {
        VolcanicBombGroup* volcanicBombGroup = &mGroups[j];
        for (s32 k = 0; k != 6; k++) {
            volcanicBombGroup->mBombIds[k] = 0;
        }
        volcanicBombGroup->mCenter.x = 0.0f;
        volcanicBombGroup->mCenter.y = 0.0f;
        volcanicBombGroup->mCenter.z = 0.0f;
        j++;
        volcanicBombGroup->mFallingNum = 0;
        volcanicBombGroup->mBombNum = 0;
    } while (j != 16);
    registerEventReceiver();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_EventWait, "cState_EventWait", &ObjMeganeLava::enterEventWait, &ObjMeganeLava::executeEventWait, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &ObjMeganeLava::enterEvent, &ObjMeganeLava::executeEvent, NULL);
    mStateMachine.registerState(cState_Eruption, "cState_Eruption", &ObjMeganeLava::enterEruption, &ObjMeganeLava::executeEruption, NULL);
    if (!isFlagOn(0)) {
        mStateMachine.change(cState_EventWait);
    } else {
        mStateMachine.change(cState_Eruption);
    }
}

ObjMeganeLava::~ObjMeganeLava()
{
    sActorMgr->mStageWork->mMeganeLavaId = 0;
}

// Falls, or lets a copy of itself fall, so that it can wait for the next time.
void ObjVolcanicBomb::startFall(bool asCopy)
{
    s32 actorParam[178];
    if ((u8)mStateMachine.mState == cState_Wait) {
        if (asCopy) {
            ((ActorParam*)actorParam)->mAngleY = 0;
            ((ActorParam*)actorParam)->mAngleZ = 0;
            ((ActorParam*)actorParam)->mAngleX = 0;
            ((ActorParam*)actorParam)->mPlacementType = 0;
            ((ActorParam*)actorParam)->mParentId = 0;
            field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
            ((ActorParam*)actorParam)->reset();
            copyActorParam((ActorParam*)&mParamProfile, ((ActorParam*)actorParam));
            ((ActorParam*)actorParam)->mFloatArg = 1.0f;
            if (sActorMgr->spawn(((ActorParam*)actorParam), 0)) return;
        }
        mStateMachine.change(cState_Fall);
    }
}

// The copy gets no serial number.
void copyActorParam(ActorParam* from, ActorParam* to)
{
    memcpy(to, from, 0x2C4);
    to->mSerial = -1;
}
