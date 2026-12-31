#include "Actor/Enemy/EnemyAmosParts.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyAmos.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069501C[];
extern s32 data_00695024;
extern s32 data_00695028;
extern s32 data_0069502C;
extern s32 data_00695030;
extern u8 data_00695034[];

void EnemyAmos::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

f32 EnemyAmos::getDamageRate(HitInfo* hit)
{
    f32 rate;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireGimos) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyIceGimos) goto L20;
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Ice || hit->mElement == 3) {
            rate = 0.0f;
            return rate;
        }
        if (kind != cHitKind_Lantern) goto L20;
        if ((u32)sPlayerMgr->getItemLevel(0xC) < 3) {
            s32 lifeMax = getLifeMax();
            return (f32)lifeMax / ((f32)(u32)hit->mDamage * 2.0f);
        }
    } else if (!isFrozen() || hit->mKind != cHitKind_Hammer) {
        goto L20;
    }
    return 100.0f;
L20:;
    rate = 1.0f;
    return rate;
}

void EnemyAmos::exitStartUp(s32 next)
{
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyFireGimos) {
        setMaterialAnimFrame(0.0f);
        updateMaterialAnim(0);
    } else {
        playMaterialAnim(0, 0);
        mLavaAnimator->mTracks->mSpeed = 1.0f;
        s32 mesh = mModel->findMesh("lava");
        mModel->setMeshVisible(true, mesh);
    }
    mCollisionBody->mIsEnabled = false;
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
    enablePush();
}

void EnemyAmos::enterStartUp()
{
    s32 newEffect[2];
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelVelocityY = 0.0f;
    playAnim(0, -1, 0);
    mEnemyFlags |= 0x300;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos) {
        if (!mEventPlayer.mEffects) {
            mFireEffect.mEvent = NULL;
            mFireEffect.mId = 0;
        } else {
            xlink::EventELink* event = mFireEffect.mEvent;
            if (event && event->mId == mFireEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "Fire");
            mFireEffect = (*(xlink::HandleELink*)newEffect);
        }
    }
    playSE(sead::SafeString("SE_Amos_MOVE_START"), NULL);
}

void EnemyAmos::playLandEffect()
{
    s32 newEffect[2];
    xlink::EventELink* id;
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    xlink::EventELink* event = NULL;
    if (!effects) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), effects, "Land");
        event = ((xlink::HandleELink*)newEffect)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)newEffect)->mId;
    }
    if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&mPosition);
    playSE(sead::SafeString("SE_Amos_LAND"), NULL);
}

void EnemyAmos::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModelVelocityY = 0.0f;
}

bool EnemyAmos::onMeltContact(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Fire || (hitKind == cHitKind_Rod && otherAttr->mElement == 1)) {
            s8 state = mStateMachine.mState;
            if (state != 8 && state != 6) {
                mIsHitByFire = true;
                return true;
            }
        }
    }
    return false;
}

bool EnemyAmos::onFilterHit(ContactInfo* contact)
{
    return filterHit(contact);
}

bool EnemyAmos::onGroundContact(ContactInfo* contact)
{
    s32 isSlope;
    mIsSlopeAhead = false;
    if (bits(contact->mNormal.y) != 0x3F800000) {
        mIsSlopeAhead = true;
        isSlope = 1;
    } else {
        isSlope = 0;
    }
    return isSlope;
}

bool EnemyAmos::isInRange()
{
    s32 result;
    s32 isInBaseRange = EnemyBase::isInRange();
    if (!isOnGround()) {
        result = 1;
    } else {
        result = isInBaseRange;
    }
    return result;
}

// A cooled Fire Gimos shows its stone body instead of the lava.
void EnemyAmos::setCooled(bool isCooled)
{
    s32 lavaMesh = mModel->findMesh("lava");
    mModel->setMeshVisible(isCooled ^ 1, lavaMesh);
    s32 stoneMesh = mModel->findMesh("Gimos2");
    mModel->setMeshVisible(isCooled, stoneMesh);
}

void EnemyAmos::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 newEffect[3];
    mScale = 1.0f;
    if (reaction == cRT_None) {
        u8 v = damage->unk2A;
        if (v != 0) playAnim(2, func_002B200C(v), 0);
    }
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos) {
        if ((u8)damage->mKind == 2 || damage->mElement == 3) {
            setCooled(true);
            playMaterialAnim(1, 1);
            setMaterialAnimFrame(getMaterialAnimFrameMax());
            mLavaAnimator->mTracks->mSpeed = 0.0f;
            xlink::EventELink* event2 = mFireEffect.mEvent;
            if (event2 && event2->mId == mFireEffect.mId) {
                nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
                if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
                event2->mFlags = event2->mFlags & ~4 | 8;
            }
        } else if (reaction == cRT_None || (reaction != cRT_Comeback && isFrozen())) {
            setCooled(false);
            playMaterialAnim(0, 0);
            setMaterialAnimFrame(getMaterialAnimFrameMax());
            mLavaAnimator->mTracks->mSpeed = 1.0f;
            xlink::EventELink* event = mFireEffect.mEvent;
            if (event && event->mId == mFireEffect.mId) {
                s32 flags = event->mFlags;
                if ((flags & 4) != 0 || (flags & 64) != 0) return;
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) return;
            }
            if (!mEventPlayer.mEffects) {
                mFireEffect.mEvent = NULL;
                mFireEffect.mId = 0;
            } else {
                if (event && event->mId == mFireEffect.mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), mEventPlayer.mEffects, "Fire");
                mFireEffect = (*(xlink::HandleELink*)newEffect);
            }
        }
    }
}

void EnemyAmos::updateShapes()
{
    CollisionShape* blockShape = mBlockShape;
    f32 x = mPosition.x;
    f32 halfHeight = getShapeHalfSize(1, 1);
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    blockShape->mPosition.x = x;
    blockShape->mPosition.y = halfHeight + y;
    blockShape->mPosition.z = z;
    mBlockShape->update();
    CollisionShape* upperBlockShape = mUpperBlockShape;
    f32 x6 = mPosition.x;
    f32 halfHeight2 = getShapeHalfSize(1, 1);
    f32 z2 = mPosition.z;
    f32 upperY = mPosition.y + halfHeight2 * 2.0f;
    upperBlockShape->mPosition.x = x6;
    upperBlockShape->mPosition.y = upperY;
    upperBlockShape->mPosition.z = z2;
    mUpperBlockShape->update();
    CollisionShape* blockShape2 = mBlockShape;
    CollisionShape* meltShape = mMeltShape;
    meltShape->mPosition = blockShape2->mPosition;
    s32 blockSize = (s32)((u8*)mBlockShape + 0x58);
    f32 x12 = field<f32>(blockSize, 0x4) + 0.1f;
    f32 x13 = field<f32>(blockSize, 0x8) + 0.1f;
    field<f32>(meltShape, 0x58) = field<f32>(blockSize, 0x0) + 0.1f;
    field<f32>(meltShape, 0x5C) = x12;
    field<f32>(meltShape, 0x60) = x13;
    meltShape->update();
}

EnemyReactionKind EnemyAmos::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 newReaction;
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyIceGimos) {
        s32 element = (s8)damage->mElement;
        s8 kind = damage->mKind;
        if ((mLife > 0 || kind != 0xD) && kind != 1) {
            if (kind == 3) {
                if (element == 1) goto L25;
            } else if (kind == 2) {
                return cRT_None;
            }
            if (element != 3) goto L17;
            return cRT_None;
        }
    L25:;
        mStateMachine.change(cState_Melt);
        newReaction = 0;
        return (EnemyReactionKind)newReaction;
    }
L17:;
    s32 actorId2 = getActorId();
    if (actorId2 == cActorId_EnemyFireGimos && !isFrozen()) {
        s8 kind2 = damage->mKind;
        if (kind2 == 5 || kind2 == 8 || kind2 == 0xE) {
            s32 attackAngle = angleOf(damage->mAttackDirection);
            sPlayerMgr->damageWithFire(false, attackAngle, -((s16)mHitAttr->mAttack), 0.3f);
        }
    }
    if (mLife <= 0 || ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3)) {
        mStatus |= 128;
        return reaction;
    }
    newReaction = 16;
    return (EnemyReactionKind)newReaction;
}

void EnemyAmos::calc()
{
    f32 groundVelocityY;
    s32 recoilTimer = mRecoilTimer - 1;
    if (recoilTimer < 0) recoilTimer = 0;
    mRecoilTimer = recoilTimer;
    if (updateDamage()) {
        if (mCollisionBody->mIsEnabled) {
            checkHitInRoom(mBlockShape, (ContactDelegate*)&mWeaponDelegate, 0x1600, NULL, NULL);
            s32 actorId = getActorId();
            if (actorId == cActorId_EnemyIceGimos) checkHitInRoom(mMeltShape, (ContactDelegate*)&mMeltDelegate, 0x1000, NULL, NULL);
        }
        s8 state = mStateMachine.mState;
        if ((state == 2 || state == 3) && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        if (!(mModelY <= mPosition.y) || !isOnGround()) {
            groundVelocityY = -0.45f;
        } else {
            groundVelocityY = getGroundVelocityY();
        }
        mMinVelocityY = groundVelocityY;
        f32 minVelocityY = mMinVelocityY;
        f32 velocityY = mVelocity.y - mGravity;
        if (velocityY < minVelocityY) velocityY = minVelocityY;
        mVelocity.y = velocityY;
        f32 minVelocityY2 = mMinVelocityY;
        f32 modelVelocityY = mModelVelocityY - mGravity;
        if (modelVelocityY < minVelocityY2) modelVelocityY = minVelocityY2;
        mModelVelocityY = modelVelocityY;
        mModelY += modelVelocityY;
        stopFall(&mVelocity.y);
        f32 offsetY = mModelY - mPosition.y;
        if (offsetY < 0.0f) offsetY = 0.0f;
        mModelOffset.y = offsetY;
        move();
        s32 actorId2 = getActorId();
        if (actorId2 == cActorId_EnemyFireGimos) {
            mLavaAnimator->update();
            mLavaAnimator->apply(mModel, 0);
        }
        updateShapes();
        updateCollision();
        updateModel(NULL, 0);
        xlink::EventELink* event = mFireEffect.mEvent;
        if (event && event->mId == mFireEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) == 0 && (flags & 64) == 0) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
            }
            playSE2(sead::SafeString("SE_FireGimos_FRAME"), NULL);
        }
    }
}

void EnemyAmos::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyAmos::executeFall()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos && isMaterialAnimEnd()) {
        if (!mStaysAwake) {
            s32 lavaMesh = mModel->findMesh("lava");
            mModel->setMeshVisible(false, lavaMesh);
        } else {
            s32 stoneMesh = mModel->findMesh("Gimos2");
            mModel->setMeshVisible(false, stoneMesh);
        }
    }
    f32 hopScaleRate = getHopScaleRate();
    f32 scale = 1.0f + (mModelY - mStartHeight) * hopScaleRate;
    mScale = scale;
    if (scale < 1.0f) mScale = 1.0f;
    EnemyAmos* enemyAmos = this;
    if (mModelY <= mPosition.y) {
        enemyAmos = (EnemyAmos*)enemyAmos->isOnGround();
        if (enemyAmos) {
            s32 nextState = mStaysAwake;
            if (nextState != 0) nextState = 3;
            mStateMachine.change(nextState);
        }
    }
}

void EnemyAmos::executeMelt()
{
    s32 framesLeft = 0x2D - mStateMachine.mTimer;
    f32 scale = mScale;
    f32 newScale = scale + (0.3f - scale) * (1.0f / (f32)(framesLeft > 1 ? framesLeft : 1));
    mScale = newScale;
    mShadowScale = newScale;
    if (framesLeft == 0) mStateMachine.change(cState_Die);
}

void EnemyAmos::executeWait()
{
    s32 actorId = getActorId();
    if (actorId == cActorId_EnemyFireGimos && isMaterialAnimEnd()) {
        s32 mesh = mModel->findMesh("lava");
        mModel->setMeshVisible(false, mesh);
    }
    f32 y = mPosition.y;
    mModelY = y;
    mStartHeight = y;
    if (!mIsHitByFire) {
        if ((u16)mArgs[1] == 2) {
            bool isWoken = isFlagOn(0);
            if (!isWoken) return;
        } else {
            sead::Vector3f* playerPosition = EnemyBase::getPlayerPosition();
            EnemyAmos* state = (EnemyAmos*)(u8)mStateMachine.mState;
            f32 playerHeight = playerPosition->y - (mStartHeight + 0.0f);
            f32 minHeight = !state ? -0.5f : -2.0f;
            if (!(minHeight < playerHeight)) return;
            state = (EnemyAmos*)bits(playerHeight);
            if ((s32)state >= 0x40000000) return;
            state = this;
            f32 playerDistanceSq2 = state->getPlayerDistanceSq();
            if (!(playerDistanceSq2 < 12.25f)) return;
        }
        mStateMachine.change(cState_StartUp);
        return;
    }
    mStateMachine.change(cState_Melt);
}

EnemyAmos::EnemyAmos(ActorParam* param)
    : EnemyBase(param, param->getActorId() == cActorId_EnemyIceGimos ? &sEnemyIceGimosParam : &sEnemyAmosParam)
{
    s32 ownerId2;
    AnimRequest request;
    s32 ownerId;
    mLavaAnimator = NULL;
    mBlockShape = createShape(1);
    mUpperBlockShape = createShape(2);
    mMeltShape = createShape(1);
    mCollisionBody = new CollisionBody();
    mUpperCollisionBody = new CollisionBody();
    mStateMachine.mOwner = NULL;
    mWaitHitAttr = getHitAttr(1);
    mFireEffect.mEvent = NULL;
    mGravity = 0.1f;
    mStartHeight = mPosition.y;
    mMinVelocityY = -0.45f;
    mModelY = mPosition.y;
    mModelVelocityY = 0.0f;
    mRecoilTimer = 0;
    mIsSlopeAhead = false;
    mStaysAwake = false;
    mIsHitByFire = false;
    copy<2>((void*)mFilterDelegate.mFunction, (void*)data_0069501C);
    mFilterDelegate.mOwner = this;
    s32 v6 = data_00695024;
    s32 v7 = data_00695028;
    mWeaponDelegate.mOwner = this;
    mWeaponDelegate.mFunction[0] = v6;
    mWeaponDelegate.mFunction[1] = v7;
    s32 v8 = data_0069502C;
    s32 v9 = data_00695030;
    mMeltDelegate.mOwner = this;
    mMeltDelegate.mFunction[0] = v8;
    mMeltDelegate.mFunction[1] = v9;
    copy<2>((void*)mGroundDelegate.mFunction, (void*)data_00695034);
    mGroundDelegate.mOwner = this;
    bool isKilled = isFlagOn(1);
    if (isKilled) {
        mIsDead = true;
    } else {
        createAnim(6);
        for (s32 i = 0; i < 6; i++) {
            addAnim(i, sEnemyGimosAnimNames[i]);
        }
        startAnim();
        playAnim(0, -1, 0);
        setAnimFrame(0.0f);
        setAnimSpeed(1.0f);
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyFireGimos) {
            createMaterialAnim(1);
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_EnemyAmos) {
                s32 actorId4 = getActorId();
                if (actorId4 != cActorId_EnemyIceGimos) {
                    addMaterialAnim(0, "Gimos");
                } else {
                    addMaterialAnim(0, "Ice_Gimos");
                }
            } else {
                addMaterialAnim(0, "Amos");
            }
            startMaterialAnim();
            setMaterialAnimFrame(0.0f);
            setMaterialAnimSpeed(0.0f);
            updateMaterialAnim(0);
        } else {
            createMaterialAnim(2);
            for (s32 j = 0; j < 2; j++) {
                addMaterialAnim(j, sEnemyGimosMaterialAnimNames[j]);
            }
            startMaterialAnim();
            playMaterialAnim(1, 0);
            setMaterialAnimFrame(getMaterialAnimFrameMax());
            updateMaterialAnim(0);
            mLavaAnimator = createAnimator(1, true);
            mLavaAnimator->loadResource(0, "Fire_Gimos", mProfile->mModelResources[0]);
            mLavaAnimator->bind(0, mModel);
            mLavaAnimator->createBuffers(-1, -1, NULL);
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mTrackNum = 1;
            request.mBlendFrames = 0xA;
            request.mKeepsPrevMoving = false;
            request.mTrackBuffer[0].mAnim = 0;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            mLavaAnimator->play(&request);
            mLavaAnimator->mTracks->mSpeed = 0.0f;
            mLavaAnimator->apply(mModel, 0);
            mFlashAlpha = 0x28;
        }
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 9;
        mStateMachine.initialize(this, 9);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyAmos::enterWait, &EnemyAmos::executeWait, &EnemyAmos::exitWait);
        mStateMachine.registerState(cState_StartUp, "cState_StartUp", &EnemyAmos::enterStartUp, &EnemyAmos::executeStartUp, &EnemyAmos::exitStartUp);
        mStateMachine.registerState(cState_Chase, "cState_Chase", &EnemyAmos::enterChase, &EnemyAmos::executeChase, &EnemyAmos::exitChase);
        mStateMachine.registerState(cState_Store, "cState_Store", &EnemyAmos::enterStore, &EnemyAmos::executeStore, NULL);
        mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyAmos::enterFall, &EnemyAmos::executeFall, &EnemyAmos::exitFall);
        mStateMachine.registerState(cState_Fixed, "cState_Fixed", &EnemyAmos::enterFixed, &EnemyAmos::executeFixed, NULL);
        mStateMachine.registerState(cState_Melt, "cState_Melt", &EnemyAmos::enterMelt, &EnemyAmos::executeMelt, &EnemyAmos::exitMelt);
        mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyAmos::enterReaction, &EnemyAmos::executeReaction, NULL);
        mStateMachine.registerState(cState_Die, "cState_Die", &EnemyAmos::enterDie, &EnemyAmos::executeDie, NULL);
        updateShapes();
        mCollisionBody->mShape = mBlockShape;
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        mCollisionBody->mRoom = (u16)param->mRoom;
        sCollisionMgr->addBody(mCollisionBody, 2);
        field<u16>(&request, 0x4) = 0xA4;
        mBlockShape->mAttribute = 0xA4;
        mUpperCollisionBody->mShape = mUpperBlockShape;
        ownerId2 = mId;
        mUpperCollisionBody->setOwner(&ownerId2);
        mUpperCollisionBody->mRoom = (u16)param->mRoom;
        sCollisionMgr->addBody(mUpperCollisionBody, 2);
        mUpperBlockShape->mAttribute = 0xA4;
        s16 args = param->mArgs[1];
        if (args != 0 && args == 1) {
            mStateMachine.change(cState_Fixed);
        } else {
            mStateMachine.change(cState_Wait);
        }
        mEnemyFlags |= 0x4008030;
        updateModel(NULL, 0);
        mHitFilter = (EnemyBaseDelegate*)&mFilterDelegate;
        setLaunchAnim(4, 0xF);
        mStunAnim = 5;
        mStunSwing = 0xFF;
        mFloatsWhileStunned = false;
        setKnockBackAnim(2, 0, 0x7FFF);
        setDieTurn(-1, 0x7FFF, false);
        setDieKnockBack(3, -1, -1, 0.3f, 0.0f, 0xC, false, 0x7FFF);
        mBreakMaterial = 1;
    }
}

EnemyAmos::~EnemyAmos()
{

}
