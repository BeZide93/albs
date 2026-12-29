#include "Actor/Enemy/EnemyBigIceGimosParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBigIceGimos.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

s64 func_004FC244(void*, void*, s32, s32, s32);
extern s32 data_0069535C;
extern s32 data_00695360;
extern s32 data_00695364;
extern s32 data_00695368;
extern s32 data_0069536C;
extern s32 data_00695370;

void EnemyBigIceGimos::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

f32 EnemyBigIceGimos::getDamageRate(HitInfo* hit)
{
    f32 rate;
    HitKind kind = hit->mKind;
    if (kind == cHitKind_Lantern) {
        s32 itemLevel = sPlayerMgr->getItemLevel(0xC);
        if ((u32)itemLevel < 3) {
            s32 lifeMax = getLifeMax();
            return (f32)lifeMax / ((f32)(u32)hit->mDamage * 3.0f);
        }
        rate = 100.0f;
    } else {
        rate = kind == cHitKind_Ice || hit->mElement == 3 ? 0.0f : 1.0f;
    }
    return rate;
}

void EnemyBigIceGimos::exitStartUp()
{
    setMaterialAnimFrame(0.0f);
    updateMaterialAnim(0);
    mCollisionBody->mIsEnabled = false;
    enablePush();
}

void EnemyBigIceGimos::enterStartUp()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(0, -1, 0);
    mEnemyFlags |= 0x300;
    playSE(sead::SafeString("SE_BigIceGimos_MOVE_START"), NULL);
}

void EnemyBigIceGimos::enterStore()
{
    playAnim(1, -1, 0);
    playLandEffect();
}

void EnemyBigIceGimos::playLandEffect()
{
    s32 handle[2];
    xlink::EventELink* id;
    xlink::UserInstanceELink* user = mEventPlayer.mEffects;
    xlink::EventELink* event = NULL;
    if (!user) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), user, "Land");
        event = ((xlink::HandleELink*)handle)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)handle)->mId;
    }
    if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&mPosition);
    playSE(sead::SafeString("SE_BigIceGimos_LAND"), NULL);
}

void EnemyBigIceGimos::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

bool EnemyBigIceGimos::onMeltContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Fire || (hitKind == cHitKind_Rod && otherAttr->mElement == 1)) {
            s8 state = mStateMachine.mState;
            if (state != 8 && state != 6) {
                mStateMachine.change(6);
                return true;
            }
        }
    }
    return false;
}

bool EnemyBigIceGimos::onFallContact(ContactInfo* contact)
{
    s32 isHit;
    if (isPlayerId(&contact->mOtherId)) {
        isHit = 0;
    } else {
        isHit = 1;
    }
    return isHit;
}

bool EnemyBigIceGimos::isInRange()
{
    s32 result;
    s32 isInRange = EnemyBase::isInRange();
    if (!isOnGround()) {
        result = 1;
    } else {
        result = isInRange;
    }
    return result;
}

void EnemyBigIceGimos::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    mScale = 1.0f;
    if (reaction == cRT_None && damage->unk2A != 0) {
        s32 kind = damage->mKind;
        if (kind != 0x1F && kind != 0xA && kind != 9 && kind != 0xB) {
            if (kind == 3) {
                kind = damage->mElement;
                if (kind == 2) return;
            }
            playAnim(2, func_002B200C(kind), 0);
        }
    }
}

void EnemyBigIceGimos::updateShapes()
{
    CollisionShape* blockShape = mBlockShape;
    f32 x = mPosition.x;
    f32 shapeHalfSize3 = getShapeHalfSize(1, 1);
    f32 z = mPosition.z;
    f32 blockCenterY = shapeHalfSize3 + mPosition.y;
    blockShape->mPosition.x = x;
    blockShape->mPosition.y = blockCenterY;
    blockShape->mPosition.z = z;
    mBlockShape->update();
    CollisionShape* meltShape = mMeltShape;
    f32 x7 = mPosition.x;
    f32 shapeHalfSize8 = getShapeHalfSize(2, 1);
    f32 z2 = mPosition.z;
    f32 meltCenterY = shapeHalfSize8 + mPosition.y;
    meltShape->mPosition.x = x7;
    meltShape->mPosition.y = meltCenterY;
    meltShape->mPosition.z = z2;
    mMeltShape->update();
}

EnemyReactionKind EnemyBigIceGimos::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s8 kind = damage->mKind;
    s16 life = mLife;
    if ((life > 0 || kind != 0xD) && kind != 1 && (kind != 3 || damage->mElement != 1)) {
        if (life > 0) {
            if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
                if (damage->mDamage != 0) playAnim(2, func_002B200C(func_004FC244(this, mHit, 0xF, 1, 1)), 0);
                setInvincible(kind, (s8)damage->mElement);
                return cRT_None;
            }
            if (reaction == cRT_AttackBack || reaction == cRT_DalianFaint || kind == 2 || damage->mElement == 3) return cRT_None;
        }
        mStatus |= 128;
        return reaction;
    }
    mStateMachine.change(6);
    return cRT_None;
}

void EnemyBigIceGimos::calc()
{
    f32 groundVelocityY;
    s32 recoilTimer = mRecoilTimer - 1;
    if (recoilTimer < 0) recoilTimer = 0;
    mRecoilTimer = recoilTimer;
    if (!updateDamage()) return;
    setDieKnockBack(3, -1, -1, 0.3f, 0.0f, 0xC, false, 0x7FFF);
    if (mCollisionBody->mIsEnabled) {
        checkHitInRoom(mBlockShape, (ContactDelegate*)&mWeaponDelegate, 0x1600, NULL, NULL);
        checkHitInRoom(mMeltShape, (ContactDelegate*)&mMeltDelegate, 0x1000, NULL, NULL);
    }
    s8 state = mStateMachine.mState;
    if ((state == 2 || state == 4 || state == 3) && checkReaction(0, NULL)) mStateMachine.change(7);
    mStateMachine.execute();
    if (!isOnGround()) {
        groundVelocityY = -0.8f;
    } else {
        groundVelocityY = getGroundVelocityY();
    }
    mMinVelocityY = groundVelocityY;
    f32 velocityY = mVelocity.y - mGravity;
    if (velocityY < groundVelocityY) velocityY = groundVelocityY;
    mVelocity.y = velocityY;
    if (mIsHovering) mVelocity.y = 0.0f;
    move();
    updateShapes();
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyBigIceGimos::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyBigIceGimos::executeFall()
{
    f32 newScale = 1.0f + (mPosition.y - mStartHeight) * 0.075f;
    mScale = newScale;
    if (newScale < 1.0f) mScale = 1.0f;
    if (isOnGround()) {
        if (isPlayerOutOfRange(0.0f)) {
            f32 distanceX = mPosition.x - mStartPosition.x;
            f32 distanceZ = mPosition.z - mStartPosition.z;
            if (distanceX * distanceX + distanceZ * distanceZ < 0.01f) {
                playLandEffect();
                mStateMachine.change(0);
                return;
            }
        }
        mStateMachine.change(4);
    }
}

void EnemyBigIceGimos::executeJump()
{
    f32 newScale = 1.0f + (mPosition.y - mStartHeight) * 0.075f;
    mScale = newScale;
    if (newScale < 1.0f) mScale = 1.0f;
    if (!(mVelocity.y <= 0.0f)) return;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIsHovering = true;
    u32 time = mHoverTimer.mTime;
    if (mHoverTimer.mDuration > time) {
        mHoverTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(3);
}

void EnemyBigIceGimos::executeMelt()
{
    s32 framesLeft = 0x4B - mStateMachine.mTimer;
    f32 scale = mScale;
    f32 newScale = scale + (0.3f - scale) * (1.0f / (f32)(framesLeft > 1 ? framesLeft : 1));
    mScale = newScale;
    mShadowScale = newScale;
    if (framesLeft == 0) mStateMachine.change(8);
}

void EnemyBigIceGimos::executeWait()
{
    mStartHeight = mPosition.y;
    if ((u16)mArgs[1] != 2 || isFlagOn(0)) {
        sead::Vector3f* playerPosition = EnemyBase::getPlayerPosition();
        f32 heightDiff = playerPosition->y - (mStartPosition.y + 0.0f);
        f32 x2 = (u8)mStateMachine.mState == 0 ? -1.0f : -10.0f;
        if (x2 < heightDiff && heightDiff < 10.0f) {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 distanceX = mStartPosition.x - playerPosition2->x;
            f32 distanceZ = mStartPosition.z - playerPosition2->z;
            if (distanceX * distanceX + distanceZ * distanceZ < 30.25f) mStateMachine.change(1);
        }
    }
}

EnemyBigIceGimos::EnemyBigIceGimos(ActorParam* param)
    : EnemyBase(param, &sEnemyBigIceGimosParam), mBlockShape(createShape(1)), mMeltShape(createShape(2)), mCollisionBody(new CollisionBody()), mFallCollider(new Collider())
{
    s32 b1044;
    s32 b44;
    mStateMachine.mOwner = NULL;
    mWaitHitAttr = getHitAttr(1);
    mFallHitAttr = getHitAttr(3);
    mHoverTimer.mTime = 0;
    mHoverTimer.mDuration = 0;
    mHoverTimer.mRate = 1.0f;
    mGravity = 0.1f;
    mStartHeight = mPosition.y;
    mMinVelocityY = -0.8f;
    mChaseRadius = (f32)param->mArgs[2];
    mRecoilTimer = 0;
    mIsHovering = false;
    s32 v5 = data_0069535C;
    s32 v6 = data_00695360;
    mWeaponDelegate.mOwner = this;
    mWeaponDelegate.mFunction[0] = v5;
    mWeaponDelegate.mFunction[1] = v6;
    s32 v8 = data_00695364;
    s32 v7 = data_00695368;
    mMeltDelegate.mOwner = this;
    mMeltDelegate.mFunction[0] = v8;
    mMeltDelegate.mFunction[1] = v7;
    s32 v9 = data_0069536C;
    s32 v10 = data_00695370;
    mFallDelegate.mOwner = this;
    mFallDelegate.mFunction[0] = v9;
    mFallDelegate.mFunction[1] = v10;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        createAnim(5);
        for (s32 i = 0; i < 5; i++) {
            addAnim(i, sEnemyBigIceGimosAnimNames[i]);
        }
        startAnim();
        playAnim(0, -1, 0);
        setAnimFrame(0.0f);
        setAnimSpeed(1.0f);
        createMaterialAnim(1);
        addMaterialAnim(0, "Big_Ice_Gimos");
        startMaterialAnim();
        setMaterialAnimFrame(0.0f);
        setMaterialAnimSpeed(0.0f);
        updateMaterialAnim(0);
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 9;
        mStateMachine.initialize(this, 9);
        mStateMachine.registerState(0, "cState_Wait", &EnemyBigIceGimos::enterWait, &EnemyBigIceGimos::executeWait, (void (EnemyBigIceGimos::*)(s32))&EnemyBigIceGimos::exitWait);
        mStateMachine.registerState(1, "cState_StartUp", &EnemyBigIceGimos::enterStartUp, &EnemyBigIceGimos::executeStartUp, (void (EnemyBigIceGimos::*)(s32))&EnemyBigIceGimos::exitStartUp);
        mStateMachine.registerState(2, "cState_Jump", &EnemyBigIceGimos::enterJump, &EnemyBigIceGimos::executeJump, (void (EnemyBigIceGimos::*)(s32))&EnemyBigIceGimos::exitJump);
        mStateMachine.registerState(3, "cState_Fall", &EnemyBigIceGimos::enterFall, &EnemyBigIceGimos::executeFall, (void (EnemyBigIceGimos::*)(s32))&EnemyBigIceGimos::exitFall);
        mStateMachine.registerState(4, "cState_Store", &EnemyBigIceGimos::enterStore, &EnemyBigIceGimos::executeStore, NULL);
        mStateMachine.registerState(5, "cState_Fixed", &EnemyBigIceGimos::enterFixed, &EnemyBigIceGimos::executeFixed, NULL);
        mStateMachine.registerState(6, "cState_Melt", &EnemyBigIceGimos::enterMelt, &EnemyBigIceGimos::executeMelt, (void (EnemyBigIceGimos::*)(s32))&EnemyBigIceGimos::exitMelt);
        mStateMachine.registerState(7, "cState_Reaction", &EnemyBigIceGimos::enterReaction, &EnemyBigIceGimos::executeReaction, NULL);
        mStateMachine.registerState(8, "cState_Die", &EnemyBigIceGimos::enterDie, &EnemyBigIceGimos::executeDie, NULL);
        CollisionShape* bodyShape = mBodyShape;
        s32 v36 = bodyShape->mFlags | 16;
        bodyShape->mFlags = v36;
        mBodyShape->mFlags = v36 & ~0x700 | 0x500;
        updateShapes();
        mBlockShape->mAttribute = 0x124;
        mFallCollider->mIsEnabled = false;
        HitAttr* hitAttr4 = getHitAttr(2);
        b44 = mId;
        initCollider(mFallCollider, mAttackShape, hitAttr4, &b44, param->mRoom, (ContactDelegate*)&mFallDelegate, 0xFFFF);
        mCollisionBody->mShape = mBlockShape;
        b1044 = mId;
        mCollisionBody->setOwner(&b1044);
        mCollisionBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mCollisionBody, 2);
        s16 args = param->mArgs[1];
        if (args != 0 && args == 1) {
            mStateMachine.change(5);
        } else {
            mStateMachine.change(0);
        }
        mEnemyFlags |= 0x4068030;
        updateModel(NULL, 0);
        setLaunchAnim(4, 0xF);
        setDieTurn(-1, 0x7FFF, false);
        setDieKnockBack(2, -1, -1, 0.3f, 0.0f, 0xC, false, 0x7FFF);
        mBreakMaterial = 4;
        f32 chaseRadius = mChaseRadius;
        if (chaseRadius == 0.0f) chaseRadius = 7.0f;
        mChaseRadius = chaseRadius;
    }
}

EnemyBigIceGimos::~EnemyBigIceGimos()
{

}

bool EnemyBigIceGimos::isPlayerOutOfRange(f32 height)
{
    s32 isOutOfRange;
    sead::Vector3f* playerPosition = EnemyBase::getPlayerPosition();
    f32 heightDiff = playerPosition->y - (mStartPosition.y + height);
    f32 minHeightDiff = (u8)mStateMachine.mState == 0 ? -1.0f : -10.0f;
    if (minHeightDiff < heightDiff && heightDiff < 10.0f) {
        f32 chaseRadius = mChaseRadius;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 distanceX = mStartPosition.x - playerPosition2->x;
        f32 distanceZ = mStartPosition.z - playerPosition2->z;
        if (distanceX * distanceX + distanceZ * distanceZ < chaseRadius * chaseRadius) {
            isOutOfRange = 0;
            return isOutOfRange;
        }
    }
    isOutOfRange = 1;
    return isOutOfRange;
}
