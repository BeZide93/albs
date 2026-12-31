#include "Actor/Object/ObjIceFloor.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_00727978;
extern f32 data_0072797C;

void ObjIceFloor::updateModel()
{
    s32 bc0[40];
    f32 x;
    field<f32>(bc0, 0x0) = 1.0f;
    field<f32>(bc0, 0x4) = 0.0f;
    field<f32>(bc0, 0x8) = 0.0f;
    field<f32>(bc0, 0x10) = 0.0f;
    field<f32>(bc0, 0x14) = 1.0f;
    field<f32>(bc0, 0x18) = 0.0f;
    field<f32>(bc0, 0x20) = 0.0f;
    field<f32>(bc0, 0x24) = 0.0f;
    field<f32>(bc0, 0x28) = 1.0f;
    field<s32>(bc0, 0xC) = bits(mPosition.x);
    field<s32>(bc0, 0x1C) = bits(mPosition.y);
    field<s32>(bc0, 0x2C) = bits(mPosition.z);
    makeQuat((sead::Quatf*)((s32)bc0 + 0x90), &sead::Vector3f::ey, mQuarterTurns << 0x1E);
    makeMatrix((sead::Matrix33f*)((s32)bc0 + 0x30), (sead::Quatf*)((s32)bc0 + 0x90));
    multiplyRotation((sead::Matrix34f*)((s32)bc0 + 0x58), (sead::Matrix34f*)bc0, (sead::Matrix33f*)((s32)bc0 + 0x30));
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, (sead::Matrix34f*)((s32)bc0 + 0x58));
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    if (!mIsAppearing) {
        if (!mIsMelting && mFramesLeft <= 0x14) {
            mAnimator->mTracks->mSpeed = 1.0f;
            mIsMelting = true;
        }
        if (!mHasStoppedEffect && mFramesLeft <= 0xA) {
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            if (effects) effects->fadeAll();
            mHasStoppedEffect = true;
        }
    } else {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L84;
            } else if (frame != tracks->mEndFrame) {
                goto L84;
            }
            field<s32>(bc0, 0x4) = 3;
            field<s32>(bc0, 0x8) = (s32)bc0 + 0xC;
            field<s32>(bc0, 0x54) = 0xA;
            field<u8>(bc0, 0x58) = 0;
            field<s32>(bc0, 0x0) = 1;
            field<s32>(bc0, 0xC) = 1;
            field<f32>(bc0, 0x18) = -1.0f;
            field<f32>(bc0, 0x1C) = 1.0f;
            field<f32>(bc0, 0x10) = 0.0f;
            field<f32>(bc0, 0x14) = 1.0f;
            field<s8>(bc0, 0x20) = -1;
            mAnimator->play((AnimRequest*)bc0);
            AnimTrack* tracks2 = mAnimator->mTracks;
            if (tracks2->mFrame != 0.0f) {
                tracks2->mFrame = 0.0f;
                tracks2->mIsFrameSet = true;
            }
            mAnimator->mTracks->mSpeed = 0.0f;
            mIsAppearing = false;
        }
    }
L84:;
    mModel->updateMatrix();
}

void ObjIceFloor::calc()
{
    updateModel();
    s32 v3 = mFramesLeft - 1;
    mFramesLeft = v3;
    if (v3 <= 0 && mHasBody) {
        sCollisionMgr->removeBody(mBody);
        mHasBody = false;
    }
    if (mIsMelting) {
        AnimTrack* tracks = mAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            mIsDead = true;
        }
    }
}

ObjIceFloor::ObjIceFloor(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f max3;
    sead::Vector3f min2;
    sead::Vector3f max2;
    sead::Vector3f halfExtent2;
    AnimRequest animRequest;
    sead::Vector3f min;
    s32 max;
    sead::Vector3f halfExtent;
    f32 x;
    mBody = new CollisionBody();
    mShape = createShape(0);
    mFramesLeft = 0;
    mModel = NULL;
    mAnimator = NULL;
    mHasBody = true;
    f32 x9 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mPosition.y += 0.5f;
    mIsLv2 = param->mFloatArg != 0.0f ? 1 : 0;
    mFramesLeft = 0x168;
    mSize = param->mScale.x;
    mQuarterTurns = sGlobalRandom->getU32(4);
    f32 size = mSize;
    s32 v3 = (s32)((u8*)mShape + 0x58);
    field<f32>(v3, 0x0) = size;
    field<f32>(v3, 0x4) = 0.5f;
    field<f32>(v3, 0x8) = size;
    mShape->mAttribute = 0x2C1;
    sead::Vector3f* vector3f = &mShape->mPosition;
    vector3f->x = x9;
    vector3f->y = y + 0.25f;
    vector3f->z = z;
    mShape->update();
    mBody->mShape = mShape;
    mBody->update();
    max = mId;
    mBody->setOwner(&max);
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBody, 0);
    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(2, sEmptyString, 1);
    mAnimator->loadResource(0, "solid_on", mProfile->mModelResources[0]);
    mAnimator->loadResource(1, "solid_off", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mIsAppearing = true;
    mIsMelting = false;
    mHasStoppedEffect = false;
    updateModel();
    f32 halfSize = mSize * 0.5f - 0.005f;
    halfExtent.x = halfSize;
    halfExtent.y = 1.0f;
    halfExtent.z = halfSize;
    min.setSub(mPosition, halfExtent);
    max2.setAdd(mPosition, halfExtent);
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 minX = min.x;
    f32 maxX = max2.x;
    f32 maxY = max2.y;
    f32 maxZ = max2.z;
    f32 minY = min.y;
    f32 minZ = min.z;
    ActorBase** p3 = sActorMgr2->findNextActor(cActorId_MojLavaUp, sActorMgr2->mTable.mActors);
    ActorBase** p4 = p3;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p3 != end) {
        for (;;) {
            ActorBase* lavaUp = *p4;
            if ((data_00727978 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00727978) != 0) data_0072797C = 1.0227231e-38f;
            if (!lavaUp || !lavaUp->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072797C)) lavaUp = NULL;
            if (lavaUp && field<u8>(lavaUp, 0x41C) == 1) {
                sead::Vector3f* lavaSize = MojLavaUp::getSize();
                f32 lavaHalfZ = lavaSize->z * 0.5f - 0.005f;
                halfExtent2.x = lavaSize->x * 0.5f - 0.005f;
                halfExtent2.y = 1.0f;
                halfExtent2.z = lavaHalfZ;
                min2.setSub(*(sead::Vector3f*)((u8*)lavaUp + 0x3D0), halfExtent2);
                max3.setAdd(*(sead::Vector3f*)((u8*)lavaUp + 0x3D0), halfExtent2);
                if (min2.x <= maxX && minX <= max3.x && maxY >= min2.y && minY <= max3.y && maxZ >= min2.z && minZ <= max3.z) break;
            }
            ActorBase** p5 = sActorMgr->findNextActor(cActorId_MojLavaUp, &p4[1]);
            p4 = p5;
            if (p5 == end) goto L145;
        }
        s32 framesLeft = mFramesLeft;
        if (framesLeft > 0x15) framesLeft = 0x15;
        mFramesLeft = framesLeft;
    }
L145:;
    playSE(sead::SafeString("SE_IceFloor_GROW"), NULL);
}

ObjIceFloor::~ObjIceFloor()
{
    if (mHasBody) {
        sCollisionMgr->removeBody(mBody);
        mHasBody = false;
    }
}

sead::Vector3f* MojLavaUp::getSize()
{
    return &sMojLavaUpSize;
}
