#include "Actor/Object/MojLavaUp.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjIceFloor.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069D358[];

void ObjIceFloor::meltInBox(sead::Vector3f* position, sead::Vector3f* size)
{
    sead::Vector3f halfExtent2;
    sead::Vector3f min2;
    sead::Vector3f max2;
    sead::Vector3f halfExtent;
    sead::Vector3f min;
    sead::Vector3f max;
    f32 y;
    ActorBase** p3;
    f32 x = size->z * 0.5f - 0.005f;
    halfExtent.x = size->x * 0.5f - 0.005f;
    halfExtent.y = 1.0f;
    halfExtent.z = x;
    min.setSub(*position, halfExtent);
    max.setAdd(*position, halfExtent);
    f32 minX = min.x;
    y = min.y;
    f32 minZ = min.z;
    f32 maxX = max.x;
    f32 maxY = max.y;
    f32 maxZ = max.z;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjIceFloor, sActorMgr2->mTable.mActors);
    ActorBase** p2 = p;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        do {
            ActorBase* floor = *p2;
            floor = sead::DynamicCast<ObjIceFloor>(floor);
            if (floor) {
                f32 floorHalfSize = field<f32>(floor, 0x414) * 0.5f - 0.005f;
                halfExtent2.x = floorHalfSize;
                halfExtent2.y = 1.0f;
                halfExtent2.z = floorHalfSize;
                min2.setSub(*(sead::Vector3f*)((u8*)floor + 0x3D0), halfExtent2);
                max2.setAdd(*(sead::Vector3f*)((u8*)floor + 0x3D0), halfExtent2);
                f32 floorMaxX = max2.x;
                f32 floorMinY = min2.y;
                f32 floorMinZ = min2.z;
                f32 floorMaxY = max2.y;
                f32 floorMaxZ = max2.z;
                if (min2.x <= maxX && minX <= floorMaxX && maxY >= floorMinY && y <= floorMaxY && maxZ >= floorMinZ && minZ <= floorMaxZ) {
                    s32 framesLeft = field<s32>(floor, 0x418);
                    if (framesLeft > 0x15) framesLeft = 0x15;
                    field<s32>(floor, 0x418) = framesLeft;
                }
            }
            p3 = sActorMgr->findNextActor(cActorId_ObjIceFloor, &p2[1]);
            p2 = p3;
        } while (p3 != end);
    }
}

void MojLavaUp::executePrepare()
{
    u32 timer = mStateMachine.mTimer;
    s32 frames = mIsCrossBattle ? 0x28 : 0x50;
    if ((s32)timer >= frames) mStateMachine.change(cState_Up);
    playSE2(sead::SafeString("SE_LavaUp_PRE"), NULL);
}

void MojLavaUp::end()
{
    mIsEnded = true;
    s8 state = mStateMachine.mState;
    if (state == 1) {
        mStateMachine.change(cState_Wait);
        return;
    }
    if (state == 2 || state == 3) {
        mCollider->mIsEnabled = false;
        return;
    }
    if (state == 4) mStateMachine.change(cState_Melt);
}

bool MojLavaUp::onHit(ContactInfo* contact)
{
    s32 v;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_584 && (u8)mStateMachine.mState == cState_Up) {
            v = 1;
            mIsPushedDown = true;
            return v;
        }
    }
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Ice) {
        s8 state = mStateMachine.mState;
        if (state == 2) {
            mIsHitByIce = true;
        } else {
            if (state != 4) goto L25;
            mStateMachine.mTimer = 0;
        }
        return true;
    }
L25:;
    v = 0;
    return v;
}

void MojLavaUp::exitDown(s32 next)
{
    if (mIsCrossBattle && next == 0) {
        mIsDead = true;
    } else {
        if (mIsPushedDown) {
            AnimRequest request(0, 0xA, false);
            mAnimator->play(&request);
            mAnimator->mTracks->mSpeed = 1.0f;
            mAnimator->apply(mModel, 0);
            mModelScaleY = 1.455f;
        }
        unk465 = 0;
        s32 args = mArgs[1];
        if (args <= 0) args = 0xB4;
        mWaitFrames = args;
    }
}

void MojLavaUp::exitMelt(s32 next)
{
    s32 waitFrames;
    if (mIsCrossBattle && next == 0) {
        mIsDead = true;
    } else {
        AnimRequest request(0, 0xA, false);
        mMaterialAnimator->play(&request);
        f32 endFrame = mMaterialAnimator->mTracks->mEndFrame;
        f32 x5 = sPadMgr->mRandom.getF32();
        AnimTrack* tracks = mMaterialAnimator->mTracks;
        f32 frame = x5 * endFrame;
        if (tracks->mFrame != frame) {
            tracks->mFrame = frame;
            tracks->mIsFrameSet = true;
        }
        mCollider->mIsEnabled = true;
        mShape->mAttribute = 0x1A7;
        mIsHitByIce = false;
        unk465 = 0;
        if ((u16)mArgs[2] == 1) {
            s32 args = mArgs[1];
            sead::Random* random = &sPadMgr->mRandom;
            if (args <= 0) args = 0xB4;
            waitFrames = random->getU32(args);
        } else {
            waitFrames = mArgs[1];
            if (waitFrames <= 0) waitFrames = 0xB4;
        }
        mWaitFrames = waitFrames;
    }
}

void MojLavaUp::exitWait(s32 next)
{
    mModel->setVisible(true);
}

void MojLavaUp::enterDown()
{
    if (!mIsPushedDown) {
        AnimRequest request(1, 0xA, false);
        mAnimator->play(&request);
    } else {
        mAnimator->mTracks->mSpeed = 0.0f;
    }
    playSE(sead::SafeString("SE_LavaUp_DOWN"), NULL);
}

void MojLavaUp::enterMelt()
{
    AnimRequest request(1, 0xA, false);
    mAnimator->play(&request);
    AnimRequest request2(2, 0xA, false);
    mMaterialAnimator->play(&request2);
    CollisionShape* shape = mShape;
    shape->mFlags = shape->mFlags & ~0x700 | 0x300;
    CollisionShape* shape2 = mShape;
    shape2->mFlags |= 0x1800;
    mHeight = 0.0f;
    playSE(sead::SafeString("SE_LavaUp_MELT"), NULL);
}

void MojLavaUp::enterWait()
{
    mCollider->mIsEnabled = false;
    mModel->setVisible(false);
    mIsPushedDown = false;
}

void MojLavaUp::enterFreeze()
{
    AnimRequest request(1, 0xA, false);
    mMaterialAnimator->play(&request);
    mCollider->mIsEnabled = false;
    mShape->mAttribute = 0xA3;
    CollisionShape* shape = mShape;
    shape->mFlags = shape->mFlags & ~0x700 | 0x200;
    CollisionShape* shape2 = mShape;
    shape2->mFlags = shape2->mFlags & ~0x1800 | 0x1000;
    playSE(sead::SafeString("SE_IceFloor_GROW"), NULL);
}

void MojLavaUp::enterPrepare()
{
    ObjIceFloor::meltInBox(&mPosition, &sMojLavaUpSize);
}

void MojLavaUp::executeUp()
{
    f32 newHeight;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    Animator* materialAnimator = mMaterialAnimator;
    AnimTrack* tracks = materialAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L2D;
        } else if (frame != tracks->mEndFrame) {
            goto L2D;
        }
        if (materialAnimator->mTracks->mAnim != 0) {
            AnimRequest request(0, 0xA, false);
            mMaterialAnimator->play(&request);
        }
    }
L2D:;
    f32 fullHeight = field<f32>((u16)mArgs[0] == 1 ? (void*)&sMojLavaUpTallSize : (void*)&sMojLavaUpSize, 0x4);
    f32 height = mHeight;
    if (!(height < fullHeight)) {
        if (!(height > fullHeight)) goto L4D;
        newHeight = height - 0.5f;
        if (!(newHeight <= fullHeight) && !(newHeight > height)) goto L4C;
    } else {
        newHeight = height + 0.5f;
        if (!(fullHeight <= newHeight) && !(height > newHeight)) goto L4C;
    }
    mHeight = fullHeight;
    goto L4D;
L4C:;
    mHeight = newHeight;
L4D:;
    AnimTrack* tracks2 = mAnimator->mTracks;
    if (!tracks2->mIsLoop) {
        f32 frame2 = tracks2->mFrame;
        if (!(tracks2->mSpeed >= 0.0f)) {
            if (!(frame2 <= 0.0f)) goto L7A;
        } else if (frame2 != tracks2->mEndFrame) {
            goto L7A;
        }
        u32 time = mUpTimer.mTime;
        if (time < mUpTimer.mDuration) {
            mUpTimer.mTime = (s32)time + 1;
            if (!mIsEnded && !mIsPushedDown) {
                if (!mIsHitByIce) goto L80;
                mStateMachine.change(cState_Freeze);
                goto L80;
            }
        }
        mIsHitByIce = false;
        goto L7D;
    }
L7A:;
    if (!mIsPushedDown) goto L80;
L7D:;
    mStateMachine.change(cState_Down);
L80:;
    playSE2(sead::SafeString("SE_LavaUp_UP"), NULL);
}

void MojLavaUp::calc()
{
    sead::Vector3f center;
    sead::Vector3f offset;
    sead::Vector3f tallOffset;
    f32 x;
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1004, NULL, NULL);
    mStateMachine.execute();
    CollisionShape* shape = mShape;
    s32 height = bits(mHeight);
    s32 z = bits(sMojLavaUpSize.z);
    field<s32>(shape, 0x58) = bits(sMojLavaUpSize.x);
    field<s32>(shape, 0x5C) = height;
    field<s32>(shape, 0x60) = z;
    if ((u16)mArgs[0] == 1) {
        tallOffset.setMul(sMojLavaUpShapeOffset, sMojLavaUpTallSize.y / sMojLavaUpSize.y);
        offset = tallOffset;
    } else {
        offset = *&sMojLavaUpShapeOffset;
    }
    center.setAdd(mPosition, offset);
    f32 x17 = center.y + mHeight * 0.5f;
    shape->mPosition.x = center.x;
    shape->mPosition.y = x17;
    shape->mPosition.z = center.z;
    shape->update();
    CollisionShape* hitShape = mHitShape;
    s32 height2 = bits(mHeight);
    f32 z2 = sMojLavaUpHitSize.z;
    field<f32>(hitShape, 0x58) = sMojLavaUpHitSize.x;
    field<s32>(hitShape, 0x5C) = height2;
    field<f32>(hitShape, 0x60) = z2;
    hitShape->mPosition.x = center.x;
    hitShape->mPosition.y = x17;
    hitShape->mPosition.z = center.z;
    hitShape->update();
    if (mModel->mIsVisible) {
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale.y = mModelScaleY;
    mModel->updateMatrix();
}

void MojLavaUp::executeDown()
{
    f32 newHeight;
    f32 newScaleY;
    AnimTrack* tracks;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    f32 step = 0.2f;
    if ((u16)mArgs[0] == 1) step = sMojLavaUpTallSize.y / sMojLavaUpSize.y * step;
    f32 height = mHeight;
    if (!(height < 0.0f)) {
        if (!(height > 0.0f)) goto L31;
        newHeight = height - step;
        if (newHeight <= 0.0f || newHeight > height) goto L2D;
    } else {
        newHeight = height + step;
        if (0.0f <= newHeight || height > newHeight) goto L2D;
    }
    mHeight = newHeight;
    goto L31;
L2D:;
    mHeight = 0.0f;
L31:;
    if (mIsPushedDown) {
        f32 modelScaleY = mModelScaleY;
        if (!(modelScaleY < 0.01f)) {
            if (!(modelScaleY > 0.01f)) goto L52;
            newScaleY = modelScaleY - 0.1f;
            if (!(newScaleY <= 0.01f) && !(newScaleY > modelScaleY)) goto L46;
        } else {
            newScaleY = modelScaleY + 0.1f;
            if (!(0.01f <= newScaleY) && !(modelScaleY > newScaleY)) goto L46;
        }
        mModelScaleY = 0.01f;
        goto L52;
    L46:;
        mModelScaleY = newScaleY;
        return;
    }
    tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    if (unk465 != 0 && !mIsEnded) {
        mStateMachine.change(cState_Up);
        return;
    }
L52:;
    mStateMachine.change(cState_Wait);
    return;
}

void MojLavaUp::executeMelt()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) return;
        } else if (frame != tracks->mEndFrame) {
            return;
        }
        AnimTrack* tracks2 = mMaterialAnimator->mTracks;
        if (!tracks2->mIsLoop) {
            if (!(tracks2->mSpeed >= 0.0f)) {
                if (!(tracks2->mFrame <= 0.0f)) return;
            } else if (tracks2->mFrame != tracks2->mEndFrame) {
                return;
            }
            mStateMachine.change(unk465 != 0 && !mIsEnded ? 2 : 0);
        }
    }
}

void MojLavaUp::executeWait()
{
    if (mIsEnded) return;
    if ((s32)mStateMachine.mTimer > mWaitFrames) mStateMachine.change(cState_Prepare);
}

MojLavaUp::MojLavaUp(ActorParam* param)
    : Actor(param)
{
    s32 b105c;
    sead::Vector3f center;
    sead::Vector3f offset;
    s32 b5c;
    sead::Vector3f tallOffset;
    f32 x;
    s32 waitFrames;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mCollider = new Collider();
    mBody = new CollisionBody();
    mShape = createShape(0);
    mHitShape = createShape(0);
    mUpTimer.mTime = 0;
    mUpTimer.mDuration = 0;
    mUpTimer.mRate = 1.0f;
    mHeight = 0.0f;
    mModelScaleY = 1.0f;
    mWaitFrames = param->mArgs[1];
    mIsHitByIce = false;
    unk465 = 0;
    mIsEnded = false;
    mIsPushedDown = false;
    Course course = sStageMgr->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D358);
    mHitDelegate.mOwner = this;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    actorModel->mMatrix.m[0][3] = mPosition.x;
    actorModel->mMatrix.m[1][3] = mPosition.y;
    actorModel->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model = mModel;
    model->setPriority(0x24);
    mAnimator = createAnimator(2, true);
    for (s32 i = 0; i < 2; i++) {
        mAnimator->loadResource_00169688(i, sMojLavaUpAnimNames[i], mProfile->mModelResources[0]);
        mAnimator->bind(i, mModel);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    mAnimator->apply(mModel, 0);
    mMaterialAnimator = createAnimator(3, true);
    for (s32 j = 0; j < 3; j++) {
        mMaterialAnimator->loadResource(j, sMojLavaUpMaterialAnimNames[j], mProfile->mModelResources[0]);
        mMaterialAnimator->bind(j, mModel);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request2(0, 0xA, false);
    mMaterialAnimator->play(&request2);
    f32 endFrame = mMaterialAnimator->mTracks->mEndFrame;
    f32 x61 = sPadMgr->mRandom.getF32();
    AnimTrack* tracks = mMaterialAnimator->mTracks;
    f32 frame = x61 * endFrame;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mMaterialAnimator->apply(mModel, 0);
    if ((u16)mArgs[0] == 1) {
        tallOffset.setMul(sMojLavaUpShapeOffset, sMojLavaUpTallSize.y / sMojLavaUpSize.y);
        offset = tallOffset;
    } else {
        offset = *&sMojLavaUpShapeOffset;
    }
    center.setAdd(mPosition, offset);
    f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
    f32 x74 = shapeHalfSize3 + center.y;
    CollisionShape* shape = mShape;
    shape->mPosition.x = center.x;
    shape->mPosition.y = x74;
    shape->mPosition.z = center.z;
    mShape->mAttribute = 0x1A7;
    CollisionShape* shape2 = mShape;
    s32 v30 = shape2->mFlags | 0x8000;
    shape2->mFlags = v30;
    mShape->mFlags = v30 & ~0x700 | 0x300;
    CollisionShape* shape3 = mShape;
    shape3->mFlags |= 0x1800;
    mShape->update();
    CollisionShape* hitShape = mHitShape;
    hitShape->mPosition.x = center.x;
    hitShape->mPosition.y = x74;
    hitShape->mPosition.z = center.z;
    mHitShape->update();
    mCollider->mIsEnabled = false;
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    b5c = mId;
    initCollider(mCollider, mShape, hitAttr, &b5c, param->mRoom, NULL, 0xFFFF);
    mBody->mShape = mShape;
    mBody->update();
    b105c = mId;
    mBody->setOwner(&b105c);
    mBody->mRoom = (u16)param->mRoom;
    sCollisionMgr->addStaticBody(mBody, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojLavaUp::enterWait, &MojLavaUp::executeWait, &MojLavaUp::exitWait);
    mStateMachine.registerState(cState_Prepare, "cState_Prepare", &MojLavaUp::enterPrepare, &MojLavaUp::executePrepare, NULL);
    mStateMachine.registerState(cState_Up, "cState_Up", &MojLavaUp::enterUp, &MojLavaUp::executeUp, NULL);
    mStateMachine.registerState(cState_Down, "cState_Down", &MojLavaUp::enterDown, &MojLavaUp::executeDown, &MojLavaUp::exitDown);
    mStateMachine.registerState(cState_Freeze, "cState_Freeze", &MojLavaUp::enterFreeze, &MojLavaUp::executeFreeze, NULL);
    mStateMachine.registerState(cState_Melt, "cState_Melt", &MojLavaUp::enterMelt, &MojLavaUp::executeMelt, &MojLavaUp::exitMelt);
    mStateMachine.change(cState_Wait);
    s32 angle = sPadMgr->mRandom.getU32(4) << 0x1E;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, angle, &mPosition);
    mModel->updateMatrix();
    if ((u16)mArgs[2] == 1) {
        s32 args = mArgs[1];
        sead::Random* random = &sPadMgr->mRandom;
        if (args <= 0) args = 0xB4;
        waitFrames = random->getU32(args);
    } else {
        waitFrames = mArgs[1];
        if (waitFrames <= 0) waitFrames = 0xB4;
    }
    mWaitFrames = waitFrames;
    if ((u16)param->mArgs[0] == 1) mModelScaleY = 1.455f;
    if (mIsCrossBattle) {
        mCollider->mAttr.mHitKind = cHitKind_Object;
        mCollider->mAttr.mDamage = 4;
        mViewDistanceSq = -1.0f;
    }
}

MojLavaUp::~MojLavaUp()
{

}
