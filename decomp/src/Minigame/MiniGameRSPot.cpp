#include "Minigame/MiniGameRSPot.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "Minigame/MiniGameRSObj.hpp"
#include "Minigame/MiniGameRSPotDelegate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays16.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MiniGameRSMgr::notifyPotBreak()
{
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** slot = actorMgr->findNextActor(cActorId_MiniGameRSMgr, actorMgr->mTable.mActors);
    ActorBase* actor = *slot;
    MiniGameRSMgr* miniGameRSMgr = sead::DynamicCast<MiniGameRSMgr>(actor);
    if (!miniGameRSMgr) return;
    miniGameRSMgr->onPotBreak();
}

void MiniGameRSPot::setTwinkling(bool isTwinkling)
{
    s32 buffer[30];
    bool wasTwinkling = mIsTwinkling;
    if (!isTwinkling) {
        if (wasTwinkling) {
            xlink::EventELink* event = mTwinkleEffect.mEvent;
            if (event && event->mId == mTwinkleEffect.mId) {
                event->mFlags = event->mFlags & ~0x44 | 8;
                event->killEmitterSet();
            }
            field<s32>(buffer, 0x4) = 3;
            field<s32>(buffer, 0x8) = (s32)buffer + 0xC;
            field<s32>(buffer, 0x54) = 0xA;
            field<u8>(buffer, 0x58) = 0;
            field<s32>(buffer, 0x0) = 1;
            field<s32>(buffer, 0xC) = 1;
            field<f32>(buffer, 0x18) = -1.0f;
            field<f32>(buffer, 0x1C) = 1.0f;
            field<f32>(buffer, 0x10) = 0.0f;
            field<f32>(buffer, 0x14) = 1.0f;
            field<s8>(buffer, 0x20) = -1;
            mMaterialAnimator->play((AnimRequest*)buffer);
            AnimTrack* tracks = mMaterialAnimator->mTracks;
            if (tracks->mFrame != 0.0f) {
                tracks->mFrame = 0.0f;
                tracks->mIsFrameSet = true;
            }
            mMaterialAnimator->mTracks->mSpeed = 1.0f;
        }
        mEventPlayer.setVariation(0);
    } else {
        if (!wasTwinkling) {
            if (!mEventPlayer.mEffects) {
                mTwinkleEffect.mEvent = NULL;
                mTwinkleEffect.mId = 0;
            } else {
                xlink::EventELink* prevEvent = mTwinkleEffect.mEvent;
                if (prevEvent && prevEvent->mId == mTwinkleEffect.mId) prevEvent->fade();
                xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)buffer + 8), mEventPlayer.mEffects, "Twinkle");
                copy<2>(&mTwinkleEffect, (void*)((s32)buffer + 8));
            }
            field<s32>(buffer, 0x18) = (s32)buffer + 0x1C;
            field<s32>(buffer, 0x14) = 3;
            field<s32>(buffer, 0x64) = 0xA;
            field<u8>(buffer, 0x68) = 0;
            field<s32>(buffer, 0x1C) = 0;
            field<s32>(buffer, 0x10) = 1;
            field<f32>(buffer, 0x28) = -1.0f;
            field<f32>(buffer, 0x2C) = 1.0f;
            field<f32>(buffer, 0x20) = 0.0f;
            field<f32>(buffer, 0x24) = 1.0f;
            field<s8>(buffer, 0x30) = -1;
            mMaterialAnimator->play((AnimRequest*)((s32)buffer + 16));
            AnimTrack* tracks2 = mMaterialAnimator->mTracks;
            if (tracks2->mFrame != 0.0f) {
                tracks2->mFrame = 0.0f;
                tracks2->mIsFrameSet = true;
            }
            mMaterialAnimator->mTracks->mSpeed = 1.0f;
        }
        mEventPlayer.setVariation(1);
    }
    mIsTwinkling = isTwinkling;
}

// 0 stands, 1 is broken.
void MiniGameRSPot::changeState(u8 state)
{
    s32 handle2[2];
    s32 handle[2];
    bool isTwinkling = mIsTwinkling;
    if (state == 0) {
        mIsBroken = false;
        mPosition = mStartPosition;
        mPotModel->setVisible(true);
        if (mWasBroken) {
            xlink::UserInstanceELink* eLink = mEventPlayer.mEffects;
            if (eLink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), eLink, "Appear");
            mWasBroken = false;
        }
    } else if (state == 1) {
        mIsBroken = true;
        mWasBroken = true;
        mPotModel->setVisible(false);
        MiniGameRSMgr::notifyPotBreak();
        sSoundMgr->playSE(sead::SafeString("SE_PL_RUPEE_GET"), NULL);
        s32 rupeeKind = mIsTwinkling ? 1 : 0;
        ((xlink::HandleELink*)handle2)->mEvent = (xlink::EventELink*)-1;
        spawnRupee(&mPosition, rupeeKind, 5, (sead::Vector3f*)&sead::Vector3f::zero, (s32)((xlink::HandleELink*)handle2)->mEvent);
        s32 rupeeValue = getRupeeValue(rupeeKind);
        sMiniGameMgr->addScore(rupeeValue);
        if (!mEventPlayer.mEffects) {
            mPointsEffect.mEvent = NULL;
            mPointsEffect.mId = 0;
        } else {
            xlink::EventELink* event = mPointsEffect.mEvent;
            if (event && event->mId == mPointsEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle2), mEventPlayer.mEffects, "Points");
            mPointsEffect = (*(xlink::HandleELink*)handle2);
        }
        xlink::EventELink* pointsEvent = mPointsEffect.mEvent;
        if (pointsEvent && pointsEvent->mId == mPointsEffect.mId) pointsEvent->setPosition(&mPosition);
        setTwinkling(false);
        if (isTwinkling) MiniGameRSPot::chooseTwinkling();
    }
    mState = state;
}

bool MiniGameRSPot::onHit(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    MiniGameRSObj* miniGameRSObj = sead::DynamicCast<MiniGameRSObj>(actor);
    if (miniGameRSObj) miniGameRSObj->mHasHitPot = true;
    return true;
}

// One of the pots that still stand, by chance.
void MiniGameRSPot::chooseTwinkling()
{
    ActorBase** nextSlot2;
    ActorBase** nextSlot;
    s32 potNum = 0;
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** slot = actorMgr->findNextActor(cActorId_MiniGameRSPot, actorMgr->mTable.mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (slot != end) {
        do {
            ActorBase* pot = *slot;
            pot = sead::DynamicCast<MiniGameRSPot>(pot);
            if (pot && field<u8>(pot, 0x53A) == 0) potNum++;
            nextSlot = sActorMgr->findNextActor(cActorId_MiniGameRSPot, &slot[1]);
            slot = nextSlot;
        } while (nextSlot != end);
        if (potNum != 0) {
            s32 potIndex = 0;
            u32 chosen = sPadMgr->mRandom.getU32(potNum);
            ActorMgr* actorMgr2 = sActorMgr;
            ActorBase** slot2 = actorMgr2->findNextActor(cActorId_MiniGameRSPot, actorMgr2->mTable.mActors);
            ActorBase** end2 = sActorMgr->mTable.mEnd;
            if (slot2 != end2) {
                do {
                    ActorBase* pot2 = *slot2;
                    ActorBase* actor = pot2;
                    pot2 = sead::DynamicCast<MiniGameRSPot>(pot2);
                    ActorBase* pot3 = pot2;
                    if (pot3) {
                        if (field<u8>(pot3, 0x53A) == 0) {
                            ((MiniGameRSPot*)pot3)->setTwinkling(potIndex != (s32)chosen ? 0 : 1);
                            potIndex++;
                        } else {
                            ((MiniGameRSPot*)pot3)->setTwinkling(false);
                        }
                    }
                    nextSlot2 = sActorMgr->findNextActor(cActorId_MiniGameRSPot, &slot2[1]);
                    slot2 = nextSlot2;
                } while (nextSlot2 != end2);
            }
        }
    }
}

void MiniGameRSPot::updateModel()
{
    f32 x;
    f32 z;
    ActorModel* potModel = mPotModel;
    potModel->mFlags |= 0x40000000;
    makeMatrixY(&potModel->mMatrix, mAngle, &mPosition);
    f32 targetScale = mBaseScale.y;
    if (mIsTwinkling) targetScale *= 1.5f;
    mScaleSpring.update(targetScale, 0.1f, 0.9f);
    ActorModel* scaledModel = mPotModel;
    f32 scale = mScaleSpring.mValue;
    u32 flags = scaledModel->mFlags;
    scaledModel->mScale.x = scale;
    scaledModel->mFlags = flags | 0x40000000;
    scaledModel->mScale.y = scale;
    scaledModel->mScale.z = scale;
    mPotModel->updateMatrix();
    CollisionShape* shape = mShape;
    f32 shapeY = mPosition.y + mShapeOffsetY;
    z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = shapeY;
    shape->mPosition.z = z;
    mShape->update();
}

void MiniGameRSPot::resetAll()
{
    ActorBase** nextSlot;
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** firstSlot = actorMgr->findNextActor(cActorId_MiniGameRSPot, actorMgr->mTable.mActors);
    ActorBase** slot = firstSlot;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (firstSlot != end) {
        do {
            ActorBase* pot = *slot;
            pot = sead::DynamicCast<MiniGameRSPot>(pot);
            if (pot && field<u8>(pot, 0x4FC) != 0) {
                ((MiniGameRSPot*)pot)->setTwinkling(false);
                ((MiniGameRSPot*)pot)->changeState(0);
            }
            nextSlot = sActorMgr->findNextActor(cActorId_MiniGameRSPot, &slot[1]);
            slot = nextSlot;
        } while (nextSlot != end);
    }
}

void MiniGameRSPot::calc()
{
    sead::Vector3f query2;
    HitQuery query;
    f32 x;
    u8 state = mState;
    nw::eft::EmitterSet* emitterSet = NULL;
    if (state == 0) {
        query.mCorrection = (sead::Vector3f*)emitterSet;
        query.mContactDelegate = (ContactDelegate*)emitterSet;
        query.mFilterDelegate = (ContactDelegate*)emitterSet;
        query.mRoom = -1;
        query.mOwnerId = (s32)emitterSet;
        query.mCodeMask = 0xFF;
        query.mHitAttr = (HitAttr*)emitterSet;
        query.mShape = (CollisionShape*)emitterSet;
        query.unk20 = (s32)emitterSet;
        query.mOwnerId = mId;
        CollisionShape* shape = mShape;
        query.mContactDelegate = (ContactDelegate*)&mHitDelegate;
        query.mShape = shape;
        if (sCollisionMgr->checkHitInRoom(&query, 0x1000)) {
            playSE(sead::SafeString("SE_Pot_BREAK"), NULL);
            ((EventPlayerHost&)*this).playBreak();
            changeState(1);
        }
    } else if (state == 1) {
        xlink::EventELink* event = mPointsEffect.mEvent;
        if (event && event->mId == mPointsEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) == 0 && (flags & 64) == 0) {
                nw::eft::EmitterSet* pointsSet = event->mEffect.mEmitterSet;
                if (!pointsSet || event->mEffect.mCreateId != pointsSet->mCreateId || pointsSet->mEmitterNum <= 0) goto L78;
            }
            query2.setSub(mPosition, *sCameraMgr->getPosition());
            f32 x_ = query2.x;
            f32 y = query2.y;
            f32 z = query2.z;
            xlink::EventELink* pointsEvent = mPointsEffect.mEvent;
            f32 scale = __builtin_sqrtf(x_ * x_ + y * y + z * z) * 0.1f;
            if (pointsEvent && pointsEvent->mId == mPointsEffect.mId) {
                s32 pointsFlags = pointsEvent->mFlags;
                if ((pointsFlags & 4) == 0 && (pointsFlags & 64) == 0) {
                    nw::eft::EmitterSet* pointsSet2 = pointsEvent->mEffect.mEmitterSet;
                    if (!pointsSet2 || pointsEvent->mEffect.mCreateId != pointsSet2->mCreateId) goto L75;
                    if (pointsSet2->mEmitterNum <= 0) goto L78;
                }
                emitterSet = pointsEvent->mEffect.mEmitterSet;
            }
        L75:;
            if (emitterSet) {
                emitterSet->mEmissionScale.y = scale;
                emitterSet->mEmissionScale.x = scale;
            }
        }
    }
L78:;
    updateModel();
    Animator* materialAnimator = mMaterialAnimator;
    if (!materialAnimator) return;
    materialAnimator->update();
    mMaterialAnimator->apply(mPotModel, 0);
}

MiniGameRSPot::MiniGameRSPot(ActorParam* param)
    : CarryObject(param, true),
      mPotModel(NULL),
      mMaterialAnimator(NULL),
      mState(0),
      mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0))),
      mShapeOffsetY(0.5f - getShapeHalfSize(0, 1)),
      unk508(0),
      unk50C(0xFFFF),
      unk510(1.0f / 0xFFFF),
      mBaseScale(param->mScale),
      mWasBroken(false),
      mIsTwinkling(false),
      mIsBroken(false)
{
    mScaleSpring.reset(1.0f);

    mPotModel = createModel(1, 0, 0, true, 0, 0);
    mModel = mPotModel;
    mMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 i = 0; i < 2; i++) {
        mMaterialAnimator->loadResource(i, sMiniGameRSPotMaterialAnimNames[i], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mMaterialAnimator->play(&request);
    AnimTrack* track = mMaterialAnimator->mTracks;
    if (track->mFrame != 0.0f) {
        track->mFrame = 0.0f;
        track->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    updateModel();
    if (mMaterialAnimator != NULL) {
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mPotModel, 0);
    }

    mHitDelegate = MiniGameRSPotDelegate(this, &MiniGameRSPot::onHit);
}

MiniGameRSPot::~MiniGameRSPot()
{

}
