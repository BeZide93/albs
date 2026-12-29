#include "Actor/Object/ObjScarecrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/Object/ObjLittleBird.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/S_00725B50.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_006A2A74[];
extern u8 data_006A2A7C[];
extern s32 data_006A2A84;
extern s32 data_006A2A88;
extern s32 data_006A2A8C;
extern s32 data_006A2A90;
extern Actor* data_00726354;
extern S_00725B50* data_00726358;

void ObjScarecrow::playAnim(s32 anim, f32 speed)
{
    AnimRequest request;
    mModel->setVisible(true);
    mShadow->setVisible(true);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = anim;
    request.mBlendFrames = 0xA;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = speed;
}

void ObjScarecrow::postCalc(s32 result)
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateModel();
    findBird();
    updateBird();
    Actor::postCalc(result);
}

void ObjScarecrow::enterDie()
{
    playAnim(2, 1.0f);
    if (mBirdId != 0) {
        if (mHasFlag) {
            setFlag(0, true);
            if (mBirdId == 0) return;
        }
        mBirdId = 0;
    }
}

bool ObjScarecrow::onContact(ContactInfo* contact)
{
    mHitInfo->add(mHitAttr, contact);
    return false;
}

void ObjScarecrow::enterWait()
{
    playAnim(0, 0.0f);
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
}

void ObjScarecrow::executeReaction()
{
    s32 differenceZ;
    s32 differenceX;
    f32 cosSwing;
    s32 sinSwing[5];
    if ((s32)mStateMachine.mTimer >= 0x14) {
        setColor(true);
    } else {
        s32 isNormal = (sSceneMgr->mFrame & 3) == 0 ? (!mIsColorNormal ? 1 : 0) : 1;
        if (mIsColorNormal != isNormal) setColor(isNormal);
    }
    sinCos((f32*)sinSwing, &cosSwing, mSwingAngle);
    lerpAngle(&mAngleX, mAngleX, toInt(mSwingSize * (cosSwing * -11930464.0f)), 0.3f);
    lerpAngle(&mAngleZ, mAngleZ, toInt(mSwingSize * (field<f32>(sinSwing, 0x0) * 11930464.0f)), 0.3f);
    differenceX = mAngleX - toInt(mSwingSize * (cosSwing * -11930464.0f));
    f32 distanceX = (f32)(u32)absAngle(&differenceX) * 4.656613e-10f;
    differenceZ = mAngleZ - toInt(mSwingSize * (field<f32>(sinSwing, 0x0) * 11930464.0f));
    s32 distanceZ = absAngle(&differenceZ);
    if (distanceX < 0.01f && (f32)(u32)distanceZ * 4.656613e-10f < 0.01f) mSwingAngle += (s32)(s32)0x80000000;
    f32 swingSize = mSwingSize;
    f32 newSwingSize = swingSize + -swingSize * 0.07f;
    mSwingSize = newSwingSize;
    if (!(newSwingSize > 0.0f)) newSwingSize = -newSwingSize;
    if (newSwingSize <= 5.0f) {
        mAngleZ = 0;
        mAngleX = 0;
        setColor(true);
        mStateMachine.change(cState_Wait);
    }
}

void ObjScarecrow::updateModel()
{
    sead::Vector3f shadowScale;
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, mAngleX, 0, mAngleZ);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mScale.x = 1.0f;
    model3->mScale.y = 1.0f;
    model3->mScale.z = 1.0f;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    f32 alpha = mAlpha;
    shadowScale.x = alpha;
    shadowScale.y = 1.0f;
    shadowScale.z = alpha;
    mShadow->setScale(&shadowScale);
}

bool ObjScarecrow::filterContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    return (!otherAttr ? 0 : (otherAttr->mHitKind == cHitKind_Sword && 1 == (s32)((u32)contact->mOtherUserData >> 0x1C) ? 1 : 0)) ^ 1;
}

void ObjScarecrow::executeFireReaction()
{
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + (0.01f - alpha) * 0.05f;
    mAlpha = newAlpha;
    s32 v = (s32)&mSoundSources.mCount;
    mModel->mAlpha = newAlpha;
    if (mAlpha < 0.1f) {
        if (field<u8>(v, 0x9E) != 0) setFlag(0, true);
        v = 1;
        mIsDead = v;
    }
}

void ObjScarecrow::enterReaction()
{
    sead::Vector3f swingDirection;
    sead::Vector3f toPlayer;
    f32 x;
    swingDirection.x = 0.0f;
    swingDirection.y = 0.0f;
    swingDirection.z = 50.0f;
    mNoHitTimer = 0xA;
    HitInfo* hitInfo = mHitInfo;
    HitKind kind = hitInfo->mKind;
    if (kind == cHitKind_Hammer || kind == cHitKind_Tornado || kind == cHitKind_Net || kind == cHitKind_ShockWave || (kind == cHitKind_Rod && hitInfo->mElement == 2)) {
        mNoHitTimer = 0x32;
        mIsHitIgnored = true;
    }
    if (mBirdId != 0) {
        if (mHasFlag) setFlag(0, true);
        mBirdId = 0;
    }
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    mSwingSize = 50.0f;
    rotateY(&swingDirection, angleOf(toPlayer));
    mSwingAngle = angleOf(swingDirection);
}

void ObjScarecrow::updateBird()
{
    sead::Vector3f perch2;
    sead::Vector3f birdPosition;
    sead::Vector3f perch;
    if (mHasSearchedBird) {
        s32 birdId = mBirdId;
        if (birdId != 0) {
            Actor* actor = sActorMgr->mTable.findById(birdId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjLittleBird) {
                    ObjLittleBird* objLittleBird = sead::DynamicCast<ObjLittleBird>(actor);
                    if (objLittleBird) {
                        perch = *&sead::Vector3f::zero;
                        f32 x = sead::Vector3f::zero.x;
                        f32 y = sead::Vector3f::zero.y;
                        birdPosition.z = sead::Vector3f::zero.z;
                        birdPosition.x = x;
                        birdPosition.y = y;
                        transformPoint(&perch2, &mModel->mViewMatrix, &sScarecrowBirdOffset);
                        birdPosition.setAdd(perch2, mBirdOffset);
                        objLittleBird->mPrevPosition = birdPosition;
                        objLittleBird->mPosition = birdPosition;
                    }
                }
            }
        }
    }
}

void ObjScarecrow::findBird()
{
    ActorBase* hasSearchedBird = (ActorBase*)mHasSearchedBird;
    if (!hasSearchedBird) {
        s16 links = mLinks[0];
        if (links <= 0) {
            mHasSearchedBird = true;
        } else {
            hasSearchedBird = sActorMgr->mTable.findByPlacementId(links, mRoomParity, 0);
            ActorBase* actorBase = hasSearchedBird;
            if (actorBase) {
                hasSearchedBird = (ActorBase*)((Actor*)hasSearchedBird)->getActorId();
                if ((u32)(s32)hasSearchedBird == (u32)cActorId_ObjLittleBird) {
                    f32 differenceX = field<f32>(actorBase, 0x3D0) - mPosition.x;
                    f32 differenceZ = field<f32>(actorBase, 0x3D8) - mPosition.z;
                    hasSearchedBird = (ActorBase*)bits(__builtin_sqrtf(differenceX * differenceX + differenceZ * differenceZ));
                    if ((s32)hasSearchedBird < 0x3F800000) {
                        s32 id = actorBase->mId;
                        mBirdId = id;
                        Actor* actor = sActorMgr->mTable.findById(id);
                        hasSearchedBird = data_00726354;
                        if (((s32)hasSearchedBird & 1) == 0) {
                            hasSearchedBird = (ActorBase*)__cxa_guard_acquire((s32*)&data_00726354);
                            if (hasSearchedBird) {
                                data_00726358 = (S_00725B50*)data_006F5D5C;
                                hasSearchedBird = (ActorBase*)&data_00726354;
                            }
                        }
                        if (actor) {
                            hasSearchedBird = (ActorBase*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726358);
                            if (hasSearchedBird) goto L42;
                        }
                        actor = NULL;
                    L42:;
                        if (actor) {
                            hasSearchedBird = (ActorBase*)&mBirdOffset;
                            field<f32>(hasSearchedBird, 0x0) = 0.0f;
                            (f32&)hasSearchedBird->mParamProfile = 0.242063f;
                            hasSearchedBird->mStartPosition.x = 0.284893f;
                            mHasSearchedBird = true;
                        }
                    }
                }
            }
        }
    }
}

void ObjScarecrow::setColor(bool isNormal)
{
    s32 colors[2];
    mIsColorNormal = isNormal;
    field<u8>(colors, 0x0) = 0xFF;
    field<u8>(colors, 0x1) = 0xFF;
    field<u8>(colors, 0x2) = 0xFF;
    field<u8>(colors, 0x3) = 0xFF;
    u8 sScarecrowHitColor2 = sScarecrowHitColor[2];
    u8 sScarecrowHitColor3 = sScarecrowHitColor[1];
    u8 sScarecrowHitColor4 = sScarecrowHitColor[0];
    field<u8>(colors, 0x4) = sScarecrowHitColor[3];
    field<u8>(colors, 0x5) = sScarecrowHitColor2;
    field<u8>(colors, 0x6) = sScarecrowHitColor3;
    field<u8>(colors, 0x7) = sScarecrowHitColor4;
    ActorModel* model = mModel;
    if (model) {
        for (s32 i = 0; model->mMaterialStates->mNum > i; i++) {
            model->setConstantColor(i, 2, isNormal ? (u32*)colors : (u32*)((s32)colors + 4));
        }
    }
}

void ObjScarecrow::enterFireReaction()
{
    if (mBirdId != 0) {
        if (mHasFlag) {
            setFlag(0, true);
            if (mBirdId == 0) return;
        }
        mBirdId = 0;
    }
}

void ObjScarecrow::calc()
{
    s32 noHitTimer = mNoHitTimer;
    if (noHitTimer != 0) mNoHitTimer = noHitTimer - 1;
    mHitInfo->clear();
    checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x1600, (ContactDelegate*)&mFilterDelegate, NULL);
    mStateMachine.execute();
    HitInfo* hitInfo = mHitInfo;
    if (hitInfo->mKindMask == 0) {
        if (mNoHitTimer == 0) mIsHitIgnored = false;
        return;
    }
    s8 state = mStateMachine.mState;
    if (state != 3 && state != 2 && mNoHitTimer == 0 && !mIsHitIgnored) {
        u32 duration = mHitCounter.mDuration;
        u32 time = mHitCounter.mTime;
        if (time < duration) {
            time = (s32)time + 1;
            mHitCounter.mTime = time;
        }
        if (time < duration) {
            HitKind kind = hitInfo->mKind;
            if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hitInfo->mElement != 2) || kind == cHitKind_Lantern) {
                mStateMachine.change(cState_FireReaction);
                return;
            }
            mStateMachine.change(cState_Reaction);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void ObjScarecrow::executeDie()
{
    f32 alpha = mAlpha;
    f32 newAlpha = alpha + (0.01f - alpha) * 0.05f;
    mAlpha = newAlpha;
    mModel->mAlpha = newAlpha;
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        if (mHasFlag) setFlag(0, true);
        mIsDead = true;
    }
}

void ObjScarecrow::executeWait()
{

}

ObjScarecrow::ObjScarecrow(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    ActorModel* model;
    mStateMachine.mOwner = NULL;
    mBirdId = 0;
    mHitInfo = new HitInfo();
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_006A2A74);
    mOwnContactDelegate.mOwner = this;
    copy<2>((void*)mFilterDelegate.mFunction, (void*)data_006A2A7C);
    mFilterDelegate.mOwner = this;
    mShape = createShape(0);
    mCollider = new Collider();
    mShadow = createShadow(0);
    mBirdOffset = *&sead::Vector3f::zero;
    mAlpha = 1.0f;
    mSwingSize = 0.0f;
    mNoHitTimer = 0;
    mSwingAngle = 0;
    mAngleX = 0;
    mAngleZ = 0;
    mHitCounter.mTime = 0;
    mHitCounter.mDuration = 0;
    mHitCounter.mRate = 1.0f;
    mIsColorNormal = false;
    mHasSearchedBird = false;
    s32 flagNums = param->mFlagNums[0];
    if (flagNums != 0) flagNums = 1;
    mHasFlag = flagNums;
    mIsHitIgnored = false;
    mModel = createModel(1, 0, 0, true, 0, 0);
    s32 i = 0;
    for (;;) {
        model = mModel;
        H3dMaterialStates* materialStates = model->mMaterialStates;
        if (materialStates->mNum <= i) break;
        s32 v6 = i * 0x11;
        H3dMaterialState* states = materialStates->mStates;
        s32 v7 = v6 * 5;
        s32 v8 = (s32)((u8*)states + v7 * 4);
        if ((s32)((u8*)states + v7 * 4) != 0) field<u16>(v8, 0x0) |= 0x400;
        i++;
    }
    checkGroundMaterial(model);
    mAnimator = createAnimator(3, true);
    ModelResource* modelResource = mProfile->mModelResources[0];
    for (s32 j = 0; j < 3; j++) {
        mAnimator->loadResource_00169688(j, sObjScarecrowAnimNames[j], modelResource);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    mShadow->setVisible(true);
    playAnim(0, 0.0f);
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    updateModel();
    s32 v26 = data_006A2A84;
    s32 v27 = data_006A2A88;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v26;
    mOwnContactDelegate.mFunction[1] = v27;
    s32 v28 = data_006A2A8C;
    s32 v29 = data_006A2A90;
    mFilterDelegate.mOwner = this;
    mFilterDelegate.mFunction[0] = v28;
    mFilterDelegate.mFunction[1] = v29;
    ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    Collider* collider7 = mCollider;
    if (collider7) setHitAttr(collider7);
    CollisionShape* shape = mShape;
    if (shape) {
        shape->mPosition = mPosition;
        shape->update();
        shape->mFlags |= 1;
    }
    mHitCounter.mDuration = 0xA;
    mHitCounter.mRate = 0.1f;
    mHitCounter.mTime = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjScarecrow::enterWait, &ObjScarecrow::executeWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &ObjScarecrow::enterReaction, &ObjScarecrow::executeReaction, NULL);
    mStateMachine.registerState(cState_FireReaction, "cState_FireReaction", &ObjScarecrow::enterFireReaction, &ObjScarecrow::executeFireReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &ObjScarecrow::enterDie, &ObjScarecrow::executeDie, NULL);
    mStateMachine.change(cState_Wait);
}

ObjScarecrow::~ObjScarecrow()
{

}
