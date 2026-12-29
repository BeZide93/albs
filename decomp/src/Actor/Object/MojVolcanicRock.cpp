#include "Actor/Object/MojVolcanicRock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern s32 data_0069DCD8;
extern s32 data_0069DCDC;

void spawnBombRupees(sead::Vector3f* position)
{
    sead::Vector3f velocity;
    s32 rupeeNum = (s32)sPadMgr->mRandom.getU32(6) + 5;
    for (s32 i = 0; i < rupeeNum; i++) {
        u32 angle = sPadMgr->mRandom.getU32();
        f32 speed = 0.02f + sPadMgr->mRandom.getF32() * 0.02f;
        f32* sinEntry = &sSinCosTable[(angle >> 0x18) * 4];
        f32 velocityX = (*sinEntry + sinEntry[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        f32 velocityY = 0.3f + sPadMgr->mRandom.getF32() * 0.19999999f;
        f32* cosEntry = &sSinCosTable[(angle >> 0x18) * 4];
        f32 p22 = cosEntry[3];
        f32 p23 = cosEntry[2];
        velocity.x = velocityX;
        velocity.y = velocityY;
        velocity.z = (p23 + p22 * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        if (sPadMgr->mRandom.getU32(0x64) >= 5) {
            spawnRupee(position, 0, 2, &velocity, -1);
        } else {
            spawnRupee(position, 1, 2, &velocity, -1);
        }
    }
    if (rupeeNum == 1) {
        sSoundMgr->playSEAt("SE_Rupee_APPEAR_1", position);
        return;
    }
    if (rupeeNum == 2) {
        sSoundMgr->playSEAt("SE_Rupee_APPEAR_2", position);
        return;
    }
    if (rupeeNum == 3) {
        sSoundMgr->playSEAt("SE_Rupee_APPEAR_3", position);
        return;
    }
    sSoundMgr->playSEAt("SE_Rupee_APPEAR_A_LOT", position);
}

void MojVolcanicRock::breakApart()
{
    s32 effect[2];
    if (mModel->mIsVisible) {
        playSE(sead::SafeString("SE_VolcanicRock_BREAK"), NULL);
        xlink::UserInstanceELink* user = mEventPlayer.mEffects;
        if (user) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), user, "Break");
        xlink::EventELink* event = mTwinkleEffect.mEvent;
        if (event && event->mId == mTwinkleEffect.mId) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            event->mFlags = event->mFlags & ~4 | 8;
        }
        mCollisionBody->mIsEnabled = false;
        mModel->setVisible(false);
        setFlag(0, true);
        if ((u16)mArgs[0] != 0) spawnBombRupees(&mPosition);
        mIsDead = true;
        ((EventPlayerHost&)*this).playBreak();
    }
}

bool MojVolcanicRock::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_ObjVolcanicBomb) goto L20;
    }
    otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Hammer || hitKind == cHitKind_Bomb) goto L20;
    }
    if (mHit->add(mHitAttr, contact)) startHookShotReturn(contact);
    return true;
L20:;
    breakApart();
    return true;
}

void MojVolcanicRock::calc()
{
    s32 effect[2];
    if (!mHasTwinkled) {
        mHasTwinkled = true;
        if (!mEventPlayer.mEffects) {
            mTwinkleEffect.mEvent = NULL;
            mTwinkleEffect.mId = 0;
        } else {
            xlink::EventELink* event = mTwinkleEffect.mEvent;
            if (event && event->mId == mTwinkleEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Twinkle");
            mTwinkleEffect = (*(xlink::HandleELink*)effect);
        }
    }
    mHit->clear();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x160C, NULL, NULL);
    s32 recoilTimer = mRecoilTimer;
    s32 hit = (s32)&mRecoilTimer;
    if (recoilTimer != 0) {
        field<s32>(hit, 0x0) = recoilTimer - 1;
    } else {
        hit = (s32)mHit;
        if (field<s32>(hit, 0x0) != 0) {
            s8 hitKind = field<s8>(hit, 0x21);
            hit = (s32)&sPlayerMgr;
            if (hitKind == 5) {
                ((PlayerMgr*)field<s32>(hit, 0x0))->startSwordRecoil(&mPosition, false, 0.4f);
                mRecoilTimer = 0x16;
                return;
            }
            if (hitKind == 0xE) {
                ((PlayerMgr*)field<s32>(hit, 0x0))->startNetRecoil(&mPosition, 0.4f);
                hit = 0x16;
                mRecoilTimer = hit;
            }
        }
    }
}

MojVolcanicRock::MojVolcanicRock(ActorParam* param)
    : Actor(param)
{
    s32 b24;
    mModel = createModel(0, param->mArgs[0], 0, true, 0, 0);
    mShape = createShape(0);
    mCollisionBody = new CollisionBody();
    mHit = new HitInfo();
    s32 v5 = data_0069DCD8;
    mHitDelegate.mFunction[1] = data_0069DCDC;
    mHitDelegate.mFunction[0] = v5;
    mHitDelegate.mOwner = this;
    mTwinkleEffect.mEvent = NULL;
    mRecoilTimer = 0;
    mHasTwinkled = false;
    bool v6 = isFlagOn(0);
    if (v6) {
        mIsDead = true;
    } else {
        ActorModel* model = mModel;
        if (!model) {
            mIsDead = true;
        } else {
            mHasTwinkled = (u16)param->mArgs[0] == 0 ? 1 : 0;
            model->mFlags |= 0x40000000;
            makeMatrixY(&model->mMatrix, mAngle, &mPosition);
            ActorModel* model2 = mModel;
            model2->setPriority(0x24);
            CollisionShape* shape = mShape;
            shape->mPosition = mPosition;
            mShape->update();
            CollisionShape* shape2 = mShape;
            shape2->mAttribute = 0xA4;
            shape2->mFlags &= ~0x1F00;
            mCollisionBody->mShape = mShape;
            mCollisionBody->update();
            b24 = mId;
            mCollisionBody->setOwner(&b24);
            mCollisionBody->mRoom = (u16)mRoom;
            sCollisionMgr->addStaticBody(mCollisionBody, 2);
        }
    }
}

MojVolcanicRock::~MojVolcanicRock()
{

}
