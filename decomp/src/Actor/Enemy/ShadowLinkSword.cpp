#include "Actor/Enemy/ShadowLinkSwordParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjSwordBeam.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrCheckLists.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEventParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_0069A418;
extern s32 data_0069A41C;
extern s32 data_0069A420;
extern s32 data_0069A424;
extern u8 data_0069A4C0[];
extern f32 data_0069A4C4;
extern u8 data_0069A4C8[];
extern f32 data_0069A4CC[];

void ObjSwordBeam::becomeEnemyAttack()
{
    sCollisionMgr->removeCollider(&mCollider);
    sCollisionMgr->addCollider(&mCollider, 3);
    mCollider.mAttr.unk12 = 0x900;
    mLayerMask = 0x1200;
    s16 args = mArgs[0];
    mEventPlayer.setVariation((u8)((args > 0 ? args - 1 : 0) + 3));
    mHasVariation = true;
}

void ShadowLinkSword::loadModel()
{
    s32 b1060;
    s32 modelCreateArg[15];
    f32 x;
    sead::Heap* heap2;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    s8 swordLevel = mOwner->mEntry->mSwordLevel;
    if (swordLevel != 0) {
        if (swordLevel == 1) {
            mSwordIndex = 4;
            goto L20;
        }
        if (swordLevel == 2) {
            mSwordIndex = 5;
            goto L20;
        }
        if (swordLevel == 3) {
            mSwordIndex = 6;
            goto L20;
        }
    }
    mSwordIndex = 3;
L20:;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    H3dModel* models = modelResources->mModels[mSwordIndex];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    ActorModel* model = mModel;
    f32 x5 = model->mScale.x;
    f32 y = model->mScale.y;
    f32 z = model->mScale.z;
    mModelScale.z = z;
    mModelScale.x = x5;
    mModelScale.y = y;
    f32 x6 = mModelScale.x;
    f32 y2 = mModelScale.y;
    mSwordScale.z = z;
    mSwordScale.x = x6;
    mSwordScale.y = y2;
    mCollider.mShape = &mShape;
    b1060 = mOwner->mId;
    mCollider.setOwner(&b1060);
    s32 v6 = data_0069A418;
    s32 v7 = data_0069A41C;
    mContactDelegate.mOwner = this;
    mCollider.mContactDelegate = (ContactDelegate*)&mContactDelegate;
    mContactDelegate.mFunction[1] = v7;
    mContactDelegate.mFunction[0] = v6;
    mShape.mFlags |= 8;
    mCollider.mAttr.mHitKind = cHitKind_Sword;
    mCollider.mAttr.mDamageKind = 0;
    mCollider.mAttr.mDamage = 0;
    mHitJoint = mModel->findJoint("Hit");
    s32 swordIndex = mSwordIndex;
    if (swordIndex == 3) {
        mCollider.mAttr.mDamage = 2;
    } else {
        if (swordIndex != 4) {
            if (swordIndex == 5) {
                mCollider.mAttr.mDamage = 6;
                goto L78;
            }
            if (swordIndex != 6) goto L78;
            swordIndex = 8;
        }
        mCollider.mAttr.mDamage = swordIndex;
    }
L78:;
    s32 v9 = data_0069A420;
    s32 v10 = data_0069A424;
    mClashDelegate.mOwner = this;
    mClashDelegate.mFunction[0] = v9;
    mClashDelegate.mFunction[1] = v10;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkSword::enterWait, &ShadowLinkSword::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkSword::enterAttack, &ShadowLinkSword::executeAttack, &ShadowLinkSword::exitAttack);
    mStateMachine.registerState(cState_Brace, "cState_Brace", &ShadowLinkSword::enterBrace, &ShadowLinkSword::executeBrace, &ShadowLinkSword::exitBrace);
    mStateMachine.registerState(cState_Roll, "cState_Roll", &ShadowLinkSword::enterRoll, &ShadowLinkSword::executeRoll, &ShadowLinkSword::exitRoll);
    mStateMachine.registerState(cState_SpRoll, "cState_SpRoll", &ShadowLinkSword::enterSpRoll, &ShadowLinkSword::executeSpRoll, &ShadowLinkSword::exitSpRoll);
    mStateMachine.registerState(cState_Dash, "cState_Dash", &ShadowLinkSword::enterDash, &ShadowLinkSword::executeDash, &ShadowLinkSword::exitDash);
    mStateMachine.change(cState_Wait);
    H3dModel* models2 = modelResources->mModels[28];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models2;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)modelCreateArg));
    mAppleRedModel = actorModel2;
    setModelLighting(actorModel2, 1);
    H3dModel* models3 = modelResources->mModels[29];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models3;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel3 = createActorModel(((ModelCreateArg*)modelCreateArg));
    mAppleGreenModel = actorModel3;
    setModelLighting(actorModel3, 1);
    mAppleRedModel->mTiltBackRate = 0.0f;
    mAppleGreenModel->mTiltBackRate = 0.0f;
    mModel->mTiltBackRate = 0.0f;
    updateMatrices();
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkSword::onPutAway()
{
    mHasClashed = false;
    mHasPushedPlayer = false;
    mStateMachine.change(cState_Wait);
    xlink::EventELink* event = mCutEffect.mEvent;
    if (event && event->mId == mCutEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    xlink::EventELink* event2 = mRollCutEffect.mEvent;
    if (event2 && event2->mId == mRollCutEffect.mId) {
        event2->mFlags = event2->mFlags & ~0x44 | 8;
        event2->killEmitterSet();
    }
    if (!mIsColliderOn) return;
    mIsColliderOn = false;
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkSword::executeBrace()
{
    f32 x;
    if (mOwner->mStance == cShadowLinkStance_Brace) {
        mHitFrames = 2;
        if (!updateShape()) {
            EnemyShadowLink* owner = mOwner;
            owner->mStance = cShadowLinkStance_Normal;
            ShadowLinkState* currentState = owner->mStateMgr->mCurrentState;
            currentState->changeState(0, 1);
            return;
        }
        if (!mIsColliderOn) {
            mIsColliderOn = true;
            sCollisionMgr->addCollider(&mCollider, 3);
            EnemyShadowLink* owner2 = mOwner;
            f32 x9 = owner2->mFaceDirection.x;
            f32 y = owner2->mFaceDirection.y;
            mCollider.mAttr.mAttackDirection.z = owner2->mFaceDirection.z;
            mCollider.mAttr.mAttackDirection.x = x9;
            mCollider.mAttr.mAttackDirection.y = y;
        }
    } else {
        mStateMachine.change(cState_Wait);
    }
}

bool ShadowLinkSword::startEatingAppleRed()
{
    s32 isStarted;
    if ((u8)mStateMachine.mState != cState_Wait) {
        isStarted = 0;
    } else {
        mIsEatingAppleRed = true;
        mIsEatingAppleGreen = false;
        mAppleTimer = 0;
        mModel->setVisible(false);
        mAppleRedModel->setVisible(true);
        mAppleGreenModel->setVisible(false);
        isStarted = 1;
    }
    return isStarted;
}

void ShadowLinkSword::executeAttack()
{
    s32 hitFrames = mHitFrames;
    if (hitFrames > 0) mHitFrames = hitFrames - 1;
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    f32 animRate = tracks->mFrame / tracks->mEndFrame;
    mAnimRate = animRate;
    s32 cutData = (mCut << 5) + (s32)data_0069A4C8;
    if (field<f32>(cutData, 0x8) <= animRate && animRate < field<f32>(cutData, 0xC)) {
        mHitFrames = field<u8>(cutData, 0x10);
    } else {
        f32 lastRate = field<f32>(cutData, 0xC);
        if (animRate > lastRate) animRate = lastRate;
        mAnimRate = animRate;
    }
    if (!mHasClashed && updateShape() && !mHasHitPlayer) {
        if (!mIsColliderOn) {
            mIsColliderOn = true;
            sCollisionMgr->addCollider(&mCollider, 3);
            EnemyShadowLink* owner = mOwner;
            f32 x7 = owner->mFaceDirection.x;
            f32 y = owner->mFaceDirection.y;
            mCollider.mAttr.mAttackDirection.z = owner->mFaceDirection.z;
            mCollider.mAttr.mAttackDirection.x = x7;
            mCollider.mAttr.mAttackDirection.y = y;
        }
    } else if (mIsColliderOn) {
        mIsColliderOn = false;
        sCollisionMgr->removeCollider(&mCollider);
    }
    if (mCut == -1) {
        mCollider.mAttr.mDamage = 0;
    } else {
        s32 swordIndex = mSwordIndex;
        if (swordIndex == 3) {
            swordIndex = 2;
        } else if (swordIndex != 4) {
            if (swordIndex == 5) {
                swordIndex = 6;
            } else {
                if (swordIndex != 6) return;
                swordIndex = 8;
            }
        }
        mCollider.mAttr.mDamage = swordIndex;
    }
}

void ShadowLinkSword::executeSpRoll()
{
    sead::Vector3f playerDirection;
    sead::Vector3f toPlayer;
    f32 y;
    s32 hitFrames = mHitFrames;
    if (hitFrames > 0) mHitFrames = hitFrames - 1;
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    f32 animRate = tracks->mFrame / tracks->mEndFrame;
    mAnimRate = animRate;
    if ((u32)(bits(animRate) + (s32)(s32)0xC2333333) < 0x1666666) {
        mHitFrames = 6;
    } else {
        if (animRate > 0.1f) animRate = 0.1f;
        mAnimRate = animRate;
    }
    if (!mHasClashed && mHitFrames > 0) {
        s16 action = mAction;
        if (action == 3 || (s32)mStateMachine.mTimer < 0x1E) {
            s32 hitJoint = mHitJoint;
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[hitJoint];
            f32 shapeX = matrix34f->m[0][3];
            f32 shapeZ = matrix34f->m[2][3];
            EnemyShadowLink* owner = mOwner;
            f32 shapeY = owner->mPosition.y + 0.5f;
            if (action == 3) {
                shapeX = owner->mPosition.x;
                shapeZ = owner->mPosition.z;
            }
            mShape.mPosition.x = shapeX;
            mShape.mPosition.y = shapeY;
            mShape.mPosition.z = shapeZ;
            mShape.mSize.x = mRollSize.mValue * 3.0f;
            mShape.mSize.y = 2.25f;
            mShape.mSize.z = mRollSize.mValue * 3.0f;
            mShape.update();
            if ((u16)mAction != 3) {
                mRollSize.mVelocity = 0.0f;
                mRollSize.mValue = 1.0f;
            } else {
                mRollSize.update(3.25f, 0.03f, 0.8f);
            }
            makeVector(&playerDirection, *sPlayerMgr->mPlayerAngle, 1.0f);
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
            if (toPlayer.x * playerDirection.x + toPlayer.y * 0.0f + toPlayer.z * playerDirection.z < 0.0f && checkNoClash() && !mHasHitPlayer) {
                if (mIsColliderOn) goto L78;
                mIsColliderOn = true;
                sCollisionMgr->addCollider(&mCollider, 3);
                EnemyShadowLink* owner2 = mOwner;
                f32 x22 = owner2->mFaceDirection.x;
                y = owner2->mFaceDirection.y;
                mCollider.mAttr.mAttackDirection.z = owner2->mFaceDirection.z;
                mCollider.mAttr.mAttackDirection.x = x22;
                mCollider.mAttr.mAttackDirection.y = y;
                goto L78;
            }
        }
    }
    if (mIsColliderOn) {
        mIsColliderOn = false;
        sCollisionMgr->removeCollider(&mCollider);
    }
L78:;
    updateRollCutEffect();
}

void ShadowLinkSword::updateModel()
{
    f32 value;
    s32 appleTimer;
    ActorModel* appleRedModel;
    ActorModel* appleGreenModel;
    if (!mIsEatingAppleGreen) {
        if (mIsEatingAppleRed) goto L10;
        copyVisibility(mModel);
    }
    if (!mIsEatingAppleRed && !mIsEatingAppleGreen) goto L3F;
L10:;
    value = 0.8f;
    appleTimer = (s16)((u16)mAppleTimer + 1);
    mAppleTimer = appleTimer;
    if (!mAppleRedModel->mIsVisible && !mAppleGreenModel->mIsVisible) {
        mAppleScale.mValue = value;
        mAppleScale.mVelocity = 0.0f;
    } else {
        f32 scaleGoal = value;
        if (appleTimer >= 0x32) {
            scaleGoal = 0.0f;
        } else if (appleTimer >= 0x14) {
            scaleGoal = 0.56f;
        }
        mAppleScale.update(scaleGoal, 0.1f, value);
        value = mAppleScale.mValue;
        if (value < 0.01f) value = 0.01f;
    }
    appleRedModel = mAppleRedModel;
    appleRedModel->mFlags |= 0x40000000;
    appleRedModel->mScale.x = value;
    appleRedModel->mScale.y = value;
    appleRedModel->mScale.z = value;
    appleGreenModel = mAppleGreenModel;
    appleGreenModel->mFlags |= 0x40000000;
    appleGreenModel->mScale.x = value;
    appleGreenModel->mScale.y = value;
    appleGreenModel->mScale.z = value;
L3F:;
    copyColors(mModel);
    updateMatrices();
    updateCutEffect();
}

bool ShadowLinkSword::startEatingAppleGreen()
{
    s32 isStarted;
    if ((u8)mStateMachine.mState != cState_Wait) {
        isStarted = 0;
    } else {
        mIsEatingAppleGreen = true;
        mIsEatingAppleRed = false;
        mAppleTimer = 0;
        mModel->setVisible(false);
        mAppleRedModel->setVisible(false);
        mAppleGreenModel->setVisible(true);
        isStarted = 1;
    }
    return isStarted;
}

void ShadowLinkSword::exitDash(s32 next)
{
    if (mIsColliderOn) {
        mIsColliderOn = false;
        sCollisionMgr->removeCollider(&mCollider);
    }
    mShape.mAttribute = 0;
}

void ShadowLinkSword::exitRoll(s32 next)
{
    mCollider.mAttr.mDamage = mCollider.mAttr.mDamage >> 1;
    xlink::EventELink* event = mRollCutEffect.mEvent;
    if (event && event->mId == mRollCutEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    mCut = 0xFF;
    if (!mIsColliderOn) return;
    mIsColliderOn = false;
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkSword::enterDash()
{
    sead::Vector3f shapePosition3;
    sead::Vector3f shapePosition2;
    sead::Vector3f offset;
    sead::Vector3f handPosition;
    sead::Vector3f direction;
    sead::Vector3f hitPosition;
    sead::Vector3f shapePosition;
    f32 x;
    mHasClashed = false;
    mHasHitPlayer = false;
    mCut = 0xFF;
    EnemyShadowLink* owner = mOwner;
    s32 handJoint = owner->mLinkModel.mLeftHandJoint;
    sead::Matrix34f* matrix34f = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[handJoint];
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[hitJoint];
    handPosition.x = matrix34f->m[0][3];
    handPosition.y = matrix34f->m[1][3];
    handPosition.z = matrix34f->m[2][3];
    hitPosition.x = matrix34f2->m[0][3];
    hitPosition.y = matrix34f2->m[1][3];
    hitPosition.z = matrix34f2->m[2][3];
    shapePosition.setSub(hitPosition, handPosition);
    direction = shapePosition;
    direction.normalize();
    shapePosition2.setMul(direction, 0.275f);
    offset = shapePosition2;
    shapePosition3.setAdd(handPosition, offset);
    mShape.mPosition = shapePosition3;
    mShape.mPosition.y = mOwner->mPosition.y + 0.5f;
    f32 size = mSwordScale.x * 1.2f;
    mShape.mSize.x = size;
    mShape.mSize.y = size * 0.75f;
    mShape.mSize.z = size;
    mShape.update();
}

void ShadowLinkSword::enterRoll()
{
    s32 b40[7];
    f32 y;
    f32 x;
    u8 swordIndex = mSwordIndex;
    mOwner->mEventPlayer.setVariation(swordIndex == 4 ? 1 : (swordIndex == 5 ? 2 : (swordIndex != 6 ? 0 : 3)));
    if ((u16)mAction != 3) {
        EnemyShadowLink* owner = mOwner;
        if (!owner->mEventPlayer.mEffects) {
            mRollCutEffect.mEvent = NULL;
            mRollCutEffect.mId = 0;
        } else {
            xlink::EventELink* event = mRollCutEffect.mEvent;
            if (event && event->mId == mRollCutEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b40, owner->mEventPlayer.mEffects, "RollCut");
            copy<2>(&mRollCutEffect, b40);
        }
        updateRollCutEffect();
    }
    mCut = 0xFF;
    mRollSize.mValue = 1.0f;
    mRollSize.mVelocity = 0.0f;
    u16 damage = mCollider.mAttr.mDamage;
    mHasClashed = false;
    mCollider.mAttr.mDamage = (-1) & damage << 1;
    mHasHitPlayer = false;
    mHitFrames = 1;
    s16 action = mAction;
    if (action == 3 || (s32)mStateMachine.mTimer < 0x1E) {
        s32 hitJoint = mHitJoint;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[hitJoint];
        f32 shapeX = matrix34f->m[0][3];
        f32 shapeZ = matrix34f->m[2][3];
        EnemyShadowLink* owner2 = mOwner;
        f32 shapeY = owner2->mPosition.y + 0.5f;
        if (action == 3) {
            shapeX = owner2->mPosition.x;
            shapeZ = owner2->mPosition.z;
        }
        mShape.mPosition.x = shapeX;
        mShape.mPosition.y = shapeY;
        mShape.mPosition.z = shapeZ;
        mShape.mSize.x = 3.0f;
        mShape.mSize.y = 2.25f;
        mShape.mSize.z = 3.0f;
        mShape.update();
        if ((u16)mAction != 3) {
            mRollSize.mValue = 1.0f;
            mRollSize.mVelocity = 0.0f;
        } else {
            mRollSize.update(3.25f, 0.03f, 0.8f);
        }
        makeVector((sead::Vector3f*)b40, *sPlayerMgr->mPlayerAngle, 1.0f);
        field<f32>(b40, 0x4) = 0.0f;
        ((sead::Vector3f*)((s32)b40 + 0xC))->setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
        if (field<f32>(b40, 0xC) * field<f32>(b40, 0x0) + field<f32>(b40, 0x10) * field<f32>(b40, 0x4) + field<f32>(b40, 0x14) * field<f32>(b40, 0x8) < 0.0f) checkNoClash();
    }
    if (!mIsColliderOn) {
        mIsColliderOn = true;
        sCollisionMgr->addCollider(&mCollider, 3);
        EnemyShadowLink* owner3 = mOwner;
        f32 x29 = owner3->mFaceDirection.x;
        y = owner3->mFaceDirection.y;
        mCollider.mAttr.mAttackDirection.z = owner3->mFaceDirection.z;
        mCollider.mAttr.mAttackDirection.x = x29;
        mCollider.mAttr.mAttackDirection.y = y;
    }
}

void ShadowLinkSword::enterWait()
{

}

bool ShadowLinkSword::updateShape()
{
    s32 b68[20];
    f32 x;
    s32 isHitting;
    f32 x16;
    f32 shapeZ;
    EnemyShadowLink* owner = mOwner;
    s32 handJoint = owner->mLinkModel.mLeftHandJoint;
    sead::Matrix34f* matrix34f = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[handJoint];
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[hitJoint];
    field<s32>(b68, 0x18) = bits(matrix34f->m[0][3]);
    field<s32>(b68, 0x1C) = bits(matrix34f->m[1][3]);
    field<s32>(b68, 0x20) = bits(matrix34f->m[2][3]);
    field<s32>(b68, 0x34) = bits(matrix34f2->m[0][3]);
    field<s32>(b68, 0x38) = bits(matrix34f2->m[1][3]);
    field<s32>(b68, 0x3C) = bits(matrix34f2->m[2][3]);
    ((sead::Vector3f*)((s32)b68 + 0xC))->setSub(*(sead::Vector3f*)((s32)b68 + 0x34), *(sead::Vector3f*)((s32)b68 + 0x18));
    copy<3>((void*)((s32)b68 + 0x24), (void*)((s32)b68 + 0xC));
    ((sead::Vector3f*)((s32)b68 + 0x24))->normalize();
    if ((u8)mOwner->mEntry->mSwordLevel == 0) {
        ((sead::Vector3f*)((s32)b68 + 64))->setMul(*(sead::Vector3f*)((s32)b68 + 0x24), 0.275f);
        copy<3>((void*)((s32)b68 + 0xC), (void*)((s32)b68 + 64));
        ((sead::Vector3f*)((s32)b68 + 64))->setAdd(*(sead::Vector3f*)((s32)b68 + 0x18), *(sead::Vector3f*)((s32)b68 + 0xC));
        x16 = field<f32>(b68, 0x40);
        shapeZ = field<f32>(b68, 0x48);
    } else {
        ((sead::Vector3f*)((s32)b68 + 64))->setMul(*(sead::Vector3f*)((s32)b68 + 0x24), 0.4f);
        copy<3>((void*)((s32)b68 + 0xC), (void*)((s32)b68 + 64));
        ((sead::Vector3f*)((s32)b68 + 64))->setAdd(*(sead::Vector3f*)((s32)b68 + 0x18), *(sead::Vector3f*)((s32)b68 + 0xC));
        x16 = field<f32>(b68, 0x40);
        shapeZ = field<f32>(b68, 0x48);
    }
    f32 y = mOwner->mPosition.y;
    mShape.mPosition.x = x16;
    mShape.mPosition.y = y + 0.5f;
    mShape.mPosition.z = shapeZ;
    f32 size = data_0069A4CC[mCut * 8] * mSwordScale.x * 2.0f;
    mShape.mSize.x = size;
    mShape.mSize.y = size * 0.75f;
    mShape.mSize.z = size;
    mShape.update();
    if (mCut == -1 || mHitFrames <= 0) {
        isHitting = 0;
    } else {
        s32 isClear = 1;
        makeVector((sead::Vector3f*)b68, *sPlayerMgr->mPlayerAngle, 1.0f);
        field<f32>(b68, 0x4) = 0.0f;
        ((sead::Vector3f*)((s32)b68 + 16))->setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
        if (field<f32>(b68, 0x10) * field<f32>(b68, 0x0) + field<f32>(b68, 0x14) * field<f32>(b68, 0x4) + field<f32>(b68, 0x18) * field<f32>(b68, 0x8) < 0.0f) isClear = checkNoClash();
        isHitting = isClear;
    }
    return isHitting;
}

void ShadowLinkSword::exitBrace(s32 next)
{
    mShape.mFlags &= ~1;
    xlink::EventELink* event = mChargeEffect.mEvent;
    if (event && event->mId == mChargeEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    xlink::EventELink* event2 = mTerritoryEffect.mEvent;
    if (event2 && event2->mId == mTerritoryEffect.mId) {
        nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
        if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
        event2->mFlags = event2->mFlags & ~4 | 8;
    }
    mCut = 0xFF;
    if (mIsColliderOn) {
        mIsColliderOn = false;
        sCollisionMgr->removeCollider(&mCollider);
    }
    mShape.mAttribute = 0;
}

void ShadowLinkSword::enterBrace()
{
    s32 effect[2];
    mHasClashed = false;
    mCut = 0;
    mShape.mFlags |= 1;
    u8 swordIndex = mSwordIndex;
    mOwner->mEventPlayer.setVariation(swordIndex == 4 ? 1 : (swordIndex == 5 ? 2 : (swordIndex != 6 ? 0 : 3)));
    EnemyShadowLink* owner = mOwner;
    if (!owner->mEventPlayer.mEffects) {
        mChargeEffect.mEvent = NULL;
        mChargeEffect.mId = 0;
    } else {
        xlink::EventELink* event = mChargeEffect.mEvent;
        if (event && event->mId == mChargeEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), owner->mEventPlayer.mEffects, "Chargre");
        mChargeEffect = (*(xlink::HandleELink*)effect);
    }
    updateShape();
}

void ShadowLinkSword::exitAttack(s32 next)
{
    mHasHitPlayer = false;
    xlink::EventELink* event = mCutEffect.mEvent;
    if (event && event->mId == mCutEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    mCut = 0xFF;
    if (!mIsColliderOn) return;
    mIsColliderOn = false;
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkSword::exitSpRoll(s32 next)
{
    mCollider.mAttr.mDamage = mCollider.mAttr.mDamage >> 2;
    mCut = 0xFF;
    xlink::EventELink* event = mRollCutEffect.mEvent;
    if (event && event->mId == mRollCutEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
    if (!mIsColliderOn) return;
    mIsColliderOn = false;
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkSword::enterAttack()
{
    s32 actorParam[177];
    f32 x;
    mHasClashed = false;
    mHasHitPlayer = false;
    u8 swordIndex = mSwordIndex;
    mOwner->mEventPlayer.setVariation(swordIndex == 4 ? 1 : (swordIndex == 5 ? 2 : (swordIndex != 6 ? 0 : 3)));
    EnemyShadowLink* owner = mOwner;
    if (!owner->mEventPlayer.mEffects) {
        mCutEffect.mEvent = NULL;
        mCutEffect.mId = 0;
    } else {
        xlink::EventELink* event = mCutEffect.mEvent;
        if (event && event->mId == mCutEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((ActorParam*)actorParam), owner->mEventPlayer.mEffects, "SwordCut");
        copy<2>(&mCutEffect, ((ActorParam*)actorParam));
    }
    updateCutEffect();
    bool hasClashed = mHasClashed;
    mCut = 0;
    mHitFrames = 0;
    if (hasClashed) {
        mHasClashed = false;
        EnemyShadowLink* owner3 = mOwner;
        owner3->mStance = cShadowLinkStance_Normal;
        ShadowLinkState* currentState = owner3->mStateMgr->mCurrentState;
        currentState->changeState(2, 1);
        return;
    }
    if (mBeamTimer <= 0 && mOwner->canShootSwordBeam()) {
        mBeamTimer = 0x1E;
        ((ActorParam*)actorParam)->mAngleY = 0;
        ((ActorParam*)actorParam)->mAngleZ = 0;
        ((ActorParam*)actorParam)->mAngleX = 0;
        ((ActorParam*)actorParam)->mPlacementType = 0;
        ((ActorParam*)actorParam)->mParentId = 0;
        field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
        ((ActorParam*)actorParam)->reset();
        ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjSwordBeam);
        EnemyShadowLink* owner2 = mOwner;
        f32 x9 = owner2->mPosition.x;
        f32 y = owner2->mPosition.y;
        ((ActorParam*)actorParam)->mPosition.z = owner2->mPosition.z;
        ((ActorParam*)actorParam)->mPosition.x = x9;
        ((ActorParam*)actorParam)->mPosition.y = y;
        ((ActorParam*)actorParam)->mAngleY = mOwner->mAngle;
        ((ActorParam*)actorParam)->mArgs[0] = mOwner->mEntry->mSwordLevel;
        ((ActorParam*)actorParam)->mParentId = mOwner->mId;
        ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)actorParam), 0);
        if (actorBase) ((ObjSwordBeam*)actorBase)->becomeEnemyAttack();
    }
    updateShape();
}

void ShadowLinkSword::enterSpRoll()
{
    s32 b38[7];
    f32 x;
    mHasClashed = false;
    mHasHitPlayer = false;
    mCut = 0xFF;
    mHitFrames = 0;
    mRollSize.mValue = 0.1f;
    mRollSize.mVelocity = 0.0f;
    mCollider.mAttr.mDamage = (-1) & mCollider.mAttr.mDamage << 2;
    EnemyShadowLink* owner = mOwner;
    if (!owner->mEventPlayer.mEffects) {
        mRollCutEffect.mEvent = NULL;
        mRollCutEffect.mId = 0;
    } else {
        xlink::EventELink* event = mRollCutEffect.mEvent;
        if (event && event->mId == mRollCutEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)b38, owner->mEventPlayer.mEffects, "RollCutEX");
        copy<2>(&mRollCutEffect, b38);
    }
    updateRollCutEffect();
    if (mHitFrames > 0) {
        s16 action = mAction;
        if (action == 3 || (s32)mStateMachine.mTimer < 0x1E) {
            s32 hitJoint = mHitJoint;
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[hitJoint];
            f32 shapeX = matrix34f->m[0][3];
            f32 shapeZ = matrix34f->m[2][3];
            EnemyShadowLink* owner2 = mOwner;
            f32 shapeY = owner2->mPosition.y + 0.5f;
            if (action == 3) {
                shapeX = owner2->mPosition.x;
                shapeZ = owner2->mPosition.z;
            }
            mShape.mPosition.x = shapeX;
            mShape.mPosition.y = shapeY;
            mShape.mPosition.z = shapeZ;
            mShape.mSize.x = mRollSize.mValue * 3.0f;
            mShape.mSize.y = 2.25f;
            mShape.mSize.z = mRollSize.mValue * 3.0f;
            mShape.update();
            if ((u16)mAction != 3) {
                mRollSize.mVelocity = 0.0f;
                mRollSize.mValue = 1.0f;
            } else {
                mRollSize.update(3.25f, 0.03f, 0.8f);
            }
            makeVector((sead::Vector3f*)b38, *sPlayerMgr->mPlayerAngle, 1.0f);
            field<f32>(b38, 0x4) = 0.0f;
            ((sead::Vector3f*)((s32)b38 + 0xC))->setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
            if (field<f32>(b38, 0xC) * field<f32>(b38, 0x0) + field<f32>(b38, 0x10) * field<f32>(b38, 0x4) + field<f32>(b38, 0x14) * field<f32>(b38, 0x8) < 0.0f) checkNoClash();
        }
    }
}

void ShadowLinkSword::updateCutEffect()
{
    sead::Matrix34f matrix;
    f32 sinAngle;
    f32 cosAngle;
    f32 m;
    xlink::EventELink* event = mCutEffect.mEvent;
    if (event && event->mId == mCutEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
        }
        sinCos(&sinAngle, &cosAngle, mOwner->mAngle);
        f32 cosAngle2 = cosAngle;
        f32 sinAngle2 = sinAngle;
        matrix.m[1][1] = 1.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][0] = cosAngle2;
        matrix.m[0][2] = sinAngle2;
        matrix.m[2][0] = -sinAngle2;
        matrix.m[2][2] = cosAngle2;
        EnemyShadowLink* owner = mOwner;
        s32 leftShoulderJoint = owner->mLinkModel.mLeftShoulderJoint;
        sead::Matrix34f* matrix34f = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftShoulderJoint];
        m = matrix34f->m[1][3];
        f32 m2 = matrix34f->m[2][3];
        matrix.m[0][3] = matrix34f->m[0][3];
        matrix.m[1][3] = m;
        matrix.m[2][3] = m2;
        xlink::EventELink* event2 = mCutEffect.mEvent;
        if (event2 && event2->mId == mCutEffect.mId) event2->setMatrix(&matrix);
        u8 swordIndex = mSwordIndex;
        mOwner->mEventPlayer.setVariation(swordIndex == 4 ? 1 : (swordIndex == 5 ? 2 : (swordIndex != 6 ? 0 : 3)));
    }
}

void ShadowLinkSword::updateRollCutEffect()
{
    sead::Vector3f direction;
    xlink::EventELink* event = mRollCutEffect.mEvent;
    if (event && event->mId == mRollCutEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
        }
        EnemyShadowLink* owner = mOwner;
        s32 rootJoint = owner->mLinkModel.mRootJoint;
        sead::Matrix34f* matrix34f = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[rootJoint];
        direction.x = matrix34f->m[0][2];
        direction.y = matrix34f->m[1][2];
        direction.z = matrix34f->m[2][2];
        mOwner->mLinkModel.mTiltScale = sWorldRenderer->getTiltRate(&direction, 1.0f, 0.5f);
    }
}

void ShadowLinkSword::updateMatrices()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 handJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[handJoint]);
    ActorModel* model2 = mModel;
    EnemyReaction* reaction = mOwner->mReaction;
    model2->mFlags |= 0x40000000;
    model2->mScale = reaction->mScale;
    mModel->updateMatrix();
    ActorModel* appleRedModel = mAppleRedModel;
    if (appleRedModel->mIsVisible) {
        appleRedModel->mFlags |= 0x40000000;
        EnemyShadowLink* owner2 = mOwner;
        s32 leftHandJoint2 = owner2->mLinkModel.mLeftHandJoint;
        copyMatrix(&appleRedModel->mMatrix, &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint2]);
        mAppleRedModel->updateMatrix();
    }
    ActorModel* appleGreenModel = mAppleGreenModel;
    if (!appleGreenModel->mIsVisible) return;
    appleGreenModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner3 = mOwner;
    s32 leftHandJoint3 = owner3->mLinkModel.mLeftHandJoint;
    copyMatrix(&appleGreenModel->mMatrix, &owner3->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint3]);
    mAppleGreenModel->updateMatrix();
}

void ShadowLinkSword::setModelVisible(bool isVisible)
{
    if (!isVisible) {
        mModel->setVisible(isVisible);
        mAppleRedModel->setVisible(isVisible);
        mAppleGreenModel->setVisible(isVisible);
        return;
    }
    if (mIsEatingAppleGreen || mIsEatingAppleRed) return;
    mModel->setVisible(isVisible);
}

// Returns false when the player's sword is in the way; both are then thrown back.
bool ShadowLinkSword::checkNoClash()
{
    s32 bd4[46];
    f32 x;
    field<s32>(bd4, 0x78) = 0;
    field<s32>(bd4, 0x7C) = 0;
    field<s32>(bd4, 0x80) = 0;
    field<s16>(bd4, 0x88) = -1;
    field<s32>(bd4, 0x84) = 0;
    field<s32>(bd4, 0x8C) = 0xFF;
    field<s32>(bd4, 0x90) = 0;
    field<s32>(bd4, 0x94) = 0;
    field<u8>(bd4, 0x98) = 0;
    mShape.mFlags |= 0x70;
    new (bd4) CollisionShapeCylinder();
    f32 radius = mShape.mRadius;
    field<f32>(bd4, 0x64) = radius;
    copy<3>((void*)((s32)bd4 + 0x58), &mShape.mSize);
    field<s32>(bd4, 0x68) = bits(mShape.mHalfHeight);
    field<s32>(bd4, 0x4) = bits(mShape.mPosition.x);
    field<s32>(bd4, 0x8) = bits(mShape.mPosition.y);
    field<s32>(bd4, 0xC) = bits(mShape.mPosition.z);
    field<s32>(bd4, 0x1C) = bits(mShape.mPrevPosition.x);
    field<s32>(bd4, 0x20) = bits(mShape.mPrevPosition.y);
    field<s32>(bd4, 0x24) = bits(mShape.mPrevPosition.z);
    field<s32>(bd4, 0x10) = bits(mShape.mPrevPosition.x);
    field<s32>(bd4, 0x14) = bits(mShape.mPrevPosition.y);
    field<s32>(bd4, 0x18) = bits(mShape.mPrevPosition.z);
    field<u16>(bd4, 0x28) = mShape.mAttribute;
    field<s32>(bd4, 0x2C) = mShape.mFlags;
    field<u16>(bd4, 0x54) = mShape.mType;
    field<s32>(bd4, 0x34) = bits(mShape.mMin.x);
    field<s32>(bd4, 0x38) = bits(mShape.mMin.y);
    field<s32>(bd4, 0x3C) = bits(mShape.mMin.z);
    field<s32>(bd4, 0x40) = bits(mShape.mMax.x);
    field<s32>(bd4, 0x44) = bits(mShape.mMax.y);
    field<s32>(bd4, 0x48) = bits(mShape.mMax.z);
    field<f32>(bd4, 0x64) = radius * 0.8f;
    ((sead::Vector3f*)((s32)bd4 + 0xA0))->setSub(*(sead::Vector3f*)((s32)bd4 + 4), mOwner->mPosition);
    copy<3>((void*)((s32)bd4 + 0x6C), (void*)((s32)bd4 + 0xA0));
    ((sead::Vector3f*)((s32)bd4 + 0x6C))->setMul(*(sead::Vector3f*)((s32)bd4 + 0x6C), 0.8f);
    ((sead::Vector3f*)((s32)bd4 + 0x6C))->setAdd(*(sead::Vector3f*)((s32)bd4 + 0x6C), mOwner->mPosition);
    field<s32>(bd4, 0x4) = field<s32>(bd4, 0x6C);
    field<s32>(bd4, 0x8) = field<s32>(bd4, 0x70);
    field<s32>(bd4, 0xC) = field<s32>(bd4, 0x74);
    ((sead::Vector3f*)((s32)bd4 + 0xA0))->setSub(*(sead::Vector3f*)((s32)bd4 + 16), mOwner->mPosition);
    copy<3>((void*)((s32)bd4 + 0x6C), (void*)((s32)bd4 + 0xA0));
    ((sead::Vector3f*)((s32)bd4 + 0x6C))->setMul(*(sead::Vector3f*)((s32)bd4 + 0x6C), 0.8f);
    ((sead::Vector3f*)((s32)bd4 + 0x6C))->setAdd(*(sead::Vector3f*)((s32)bd4 + 0x6C), mOwner->mPosition);
    s32 v = field<s32>(bd4, 0x6C);
    s32 v2 = field<s32>(bd4, 0x70);
    s32 v3 = field<s32>(bd4, 0x74);
    field<s32>(bd4, 0x1C) = v;
    field<s32>(bd4, 0x20) = v2;
    field<s32>(bd4, 0x24) = v3;
    field<s32>(bd4, 0x10) = v;
    field<s32>(bd4, 0x14) = v2;
    field<s32>(bd4, 0x18) = v3;
    field<s32>(bd4, 0x7C) = (s32)&mClashDelegate;
    field<s32>(bd4, 0x94) = (s32)bd4;
    field<s32>(bd4, 0x84) = mOwner->mId;
    field<s32>(bd4, 0x8C) = 1;
    if (!sCollisionMgr->checkHitInRoomInSteps((HitQuery*)((s32)bd4 + 0x78), 0x200) || mHasClashed) return true;
    if (sPlayerMgr->startSwordRecoil(true, 0.3f)) {
        mOwner->startClash();
        ((sead::Vector3f*)((s32)bd4 + 0x9C))->setSub(mOwner->mPosition, *sPlayerMgr->mPlayerPosition);
        field<f32>(bd4, 0xA0) = 0.0f;
        ((sead::Vector3f*)((s32)bd4 + 0x9C))->normalize();
        ((sead::Vector3f*)((s32)bd4 + 0x9C))->setMul(*(sead::Vector3f*)((s32)bd4 + 0x9C), 0.1f);
        f32 x42 = field<f32>(bd4, 0xA0);
        f32 x43 = field<f32>(bd4, 0xA4);
        sead::Vector3f* vector3f = &mOwner->mVelocity;
        vector3f->x = field<f32>(bd4, 0x9C);
        vector3f->y = x42;
        vector3f->z = x43;
        mHasPushedPlayer = true;
    }
    mClashTimer = 0x1E;
    mOwner->startInvalidEffect(&mHitInfo);
    sSoundMgr->playShadowLinkSEAt("SE_PL_Sword_HIT_SWORD", &mShape.mPosition);
    mHasClashed = true;
    mHitFrames = 0;
    return false;
}

void ShadowLinkSword::update()
{
    s16 beamTimer = mBeamTimer;
    if (beamTimer > 0) mBeamTimer = beamTimer - 1;
    s16 clashTimer = mClashTimer;
    if (clashTimer > 0) mClashTimer = clashTimer - 1;
    mStateMachine.execute();
}

bool ShadowLinkSword::onContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_PlayerObject) mHasHitPlayer = true;
    }
    return true;
}

void ShadowLinkSword::onTakeOut()
{
    mClashTimer = 0;
    mIsEatingAppleGreen = false;
    mIsEatingAppleRed = false;
    mModel->setVisible(true);
    mAppleRedModel->setVisible(false);
    mAppleGreenModel->setVisible(false);
    mStateMachine.change(cState_Wait);
}

bool ShadowLinkSword::onClash(ContactInfo* contact)
{
    mHitInfo.add(NULL, contact);
    return true;
}

void ShadowLinkSword::use(s16 action)
{
    mHasClashed = false;
    mIsEatingAppleRed = false;
    mIsEatingAppleGreen = false;
    mModel->setVisible(true);
    mAppleRedModel->setVisible(false);
    mAppleGreenModel->setVisible(false);
    mAction = action;
    if (action == 0) {
        mStateMachine.change(cState_Attack);
        return;
    }
    if (action == 1) {
        mStateMachine.change(cState_Brace);
        return;
    }
    if (action == 2) {
        mStateMachine.change(cState_Roll);
        return;
    }
    if (action == 3) {
        mStateMachine.change(cState_SpRoll);
        return;
    }
    if (action == 4) mStateMachine.change(cState_Dash);
}

void ShadowLinkSword::executeDash()
{
    sead::Vector3f shapePosition3;
    sead::Vector3f shapePosition2;
    sead::Vector3f offset;
    sead::Vector3f handPosition;
    sead::Vector3f direction;
    sead::Vector3f hitPosition;
    sead::Vector3f shapePosition;
    f32 x;
    s32 y;
    EnemyShadowLink* owner = mOwner;
    s32 handJoint = owner->mLinkModel.mLeftHandJoint;
    sead::Matrix34f* matrix34f = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[handJoint];
    s32 hitJoint = mHitJoint;
    sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[hitJoint];
    handPosition.x = matrix34f->m[0][3];
    handPosition.y = matrix34f->m[1][3];
    handPosition.z = matrix34f->m[2][3];
    hitPosition.x = matrix34f2->m[0][3];
    hitPosition.y = matrix34f2->m[1][3];
    hitPosition.z = matrix34f2->m[2][3];
    shapePosition.setSub(hitPosition, handPosition);
    direction = shapePosition;
    direction.normalize();
    shapePosition2.setMul(direction, 0.275f);
    offset = shapePosition2;
    shapePosition3.setAdd(handPosition, offset);
    mShape.mPosition = shapePosition3;
    mShape.mPosition.y = mOwner->mPosition.y + 0.5f;
    f32 size = mSwordScale.x * 1.2f;
    mShape.mSize.x = size;
    mShape.mSize.y = size * 0.75f;
    mShape.mSize.z = size;
    mShape.update();
    CollisionMgr** p = &sCollisionMgr;
    if (!mHasHitPlayer) {
        if (!mIsColliderOn) {
            mIsColliderOn = true;
            (*p)->addCollider(&mCollider, 3);
            EnemyShadowLink* owner2 = mOwner;
            p = (CollisionMgr**)&mCollider.mAttr.mAttackDirection;
            s32 x21 = bits(owner2->mFaceDirection.x);
            y = bits(owner2->mFaceDirection.y);
            mCollider.mAttr.mAttackDirection.z = owner2->mFaceDirection.z;
            *p = (CollisionMgr*)x21;
            p[1] = (CollisionMgr*)y;
        }
    } else if (mIsColliderOn) {
        mIsColliderOn = false;
        (*p)->removeCollider(&mCollider);
    }
}

void ShadowLinkSword::executeRoll()
{
    sead::Vector3f playerDirection;
    sead::Vector3f toPlayer;
    f32 y;
    s32 hitFrames = mHitFrames;
    if (hitFrames > 0) mHitFrames = hitFrames - 1;
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    f32 animRate = tracks->mFrame / tracks->mEndFrame;
    mAnimRate = animRate;
    if ((u32)(bits(animRate) + (s32)(s32)0xC2333333) < 0x1666666) {
        mHitFrames = 6;
    } else {
        if (animRate > 0.1f) animRate = 0.1f;
        mAnimRate = animRate;
    }
    if (!mHasClashed && mHitFrames > 0) {
        s16 action = mAction;
        if (action == 3 || (s32)mStateMachine.mTimer < 0x1E) {
            s32 hitJoint = mHitJoint;
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[hitJoint];
            f32 shapeX = matrix34f->m[0][3];
            f32 shapeZ = matrix34f->m[2][3];
            EnemyShadowLink* owner = mOwner;
            f32 shapeY = owner->mPosition.y + 0.5f;
            if (action == 3) {
                shapeX = owner->mPosition.x;
                shapeZ = owner->mPosition.z;
            }
            mShape.mPosition.x = shapeX;
            mShape.mPosition.y = shapeY;
            mShape.mPosition.z = shapeZ;
            mShape.mSize.x = mRollSize.mValue * 3.0f;
            mShape.mSize.y = 2.25f;
            mShape.mSize.z = mRollSize.mValue * 3.0f;
            mShape.update();
            if ((u16)mAction != 3) {
                mRollSize.mVelocity = 0.0f;
                mRollSize.mValue = 1.0f;
            } else {
                mRollSize.update(3.25f, 0.03f, 0.8f);
            }
            makeVector(&playerDirection, *sPlayerMgr->mPlayerAngle, 1.0f);
            toPlayer.setSub(*sPlayerMgr->mPlayerPosition, mOwner->mPosition);
            if (toPlayer.x * playerDirection.x + toPlayer.y * 0.0f + toPlayer.z * playerDirection.z < 0.0f && checkNoClash() && !mHasHitPlayer) {
                if (mIsColliderOn) goto L78;
                mIsColliderOn = true;
                sCollisionMgr->addCollider(&mCollider, 3);
                EnemyShadowLink* owner2 = mOwner;
                f32 x22 = owner2->mFaceDirection.x;
                y = owner2->mFaceDirection.y;
                mCollider.mAttr.mAttackDirection.z = owner2->mFaceDirection.z;
                mCollider.mAttr.mAttackDirection.x = x22;
                mCollider.mAttr.mAttackDirection.y = y;
                goto L78;
            }
        }
    }
    if (mIsColliderOn) {
        mIsColliderOn = false;
        sCollisionMgr->removeCollider(&mCollider);
    }
L78:;
    updateRollCutEffect();
}

void ShadowLinkSword::executeWait()
{

}

ShadowLinkSword::ShadowLinkSword(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mIsColliderOn = false;
    mHasClashed = false;
    mHasPushedPlayer = false;
    mHasHitPlayer = false;
    mIsEatingAppleRed = false;
    mIsEatingAppleGreen = false;
    mCut = 0xFF;
    mSwordIndex = 3;
    mModel = NULL;
    mAppleRedModel = NULL;
    mAppleGreenModel = NULL;
    mAnimRate = 0.0f;
    mAppleScale.reset(1.0f);
    mHitFrames = 0;
    mHitJoint = 0;
    mBeamTimer = 0;
    mClashTimer = 0;
    mAppleTimer = 0;
    mAction = 0;
    mContactDelegate.mOwner = NULL;
    copy<2>((void*)mContactDelegate.mFunction, (void*)data_0069A4C0);
    mClashDelegate.mOwner = NULL;
    f32 x2 = data_0069A4C4;
    (f32&)mClashDelegate.mFunction[0] = (f32&)data_0069A4C0;
    (f32&)mClashDelegate.mFunction[1] = x2;
    mCutEffect.mEvent = NULL;
    mRollCutEffect.mEvent = NULL;
    unk1CC = 0;
    mChargeEffect.mEvent = NULL;
    mTerritoryEffect.mEvent = NULL;
}

// Like checkHitInRoom, but follows the shape from where it was to where it is now with a sphere.
bool CollisionMgr::checkHitInRoomInSteps(HitQuery* query, s32 layerMask)
{
    s32 bfc[47];
    s32 result;
    CollisionShape* collisionShape2;
    sead::Vector3f* vector3f;
    s32 y;
    CollisionShape* collisionShape;
    s16 room;
    f32 distance = 0.0f;
    ((sead::BoundBox3f*)((s32)bfc + 0xA4))->set(distance, distance, distance, distance, distance, distance);
    s32 hits = 0;
    s32 isEveryRoom = hits;
    CollisionLists* collisionLists = (CollisionLists*)hits;
    Actor* actor = sActorMgr->mTable.findById(query->mOwnerId);
    if (actor) {
        room = actor->mRoom;
        if (room >= 0) goto L22;
    }
    room = sMapMgr->mRooms->mCurrentRoom;
L22:;
    if (room >= 0) {
        MapRoom* mapRoom = &sMapMgr->mRooms->mRooms[room];
        collisionLists = &mapRoom->mCollisionLists;
        if (&mapRoom->mCollisionLists) goto L2E;
    }
    isEveryRoom = 1;
L2E:;
    field<s32>(bfc, 0x5C) = 0;
    field<s32>(bfc, 0x70) = 0xFF;
    field<s32>(bfc, 0x60) = 0;
    field<s32>(bfc, 0x64) = 0;
    field<s32>(bfc, 0x68) = 0;
    field<s16>(bfc, 0x6C) = -1;
    field<s32>(bfc, 0x74) = 0;
    field<s32>(bfc, 0x78) = 0;
    field<u8>(bfc, 0x7C) = 0;
    memcpy((void*)((s32)bfc + 0x5C), query, 0x24);
    s32 v5 = field<s32>(bfc, 0x78);
    copy<3>((void*)((s32)bfc + 0x8C), (void*)(v5 + 4));
    ((sead::Vector3f*)((s32)bfc + 0x8C))->setSub(*(sead::Vector3f*)((s32)bfc + 0x8C), *(sead::Vector3f*)(v5 + 16));
    f32 radius = distance;
    u16 shapeType = field<u16>(field<s32>(bfc, 0x78), 0x54);
    if (shapeType == 6) {
        radius = field<f32>(field<s32>(bfc, 0x78), 0x58);
    } else if (shapeType == 7) {
        radius = field<f32>(field<s32>(bfc, 0x78), 0x64);
    }
    new (bfc) CollisionShapeSphere();
    CollisionShape* shape = query->mShape;
    field<s32>(bfc, 0x4) = bits(shape->mPrevPosition.x);
    field<s32>(bfc, 0x8) = bits(shape->mPrevPosition.y);
    field<s32>(bfc, 0xC) = bits(shape->mPrevPosition.z);
    CollisionShape* shape2 = query->mShape;
    field<s32>(bfc, 0x1C) = bits(shape2->mPrevPosition.x);
    field<s32>(bfc, 0x20) = bits(shape2->mPrevPosition.y);
    field<s32>(bfc, 0x24) = bits(shape2->mPrevPosition.z);
    field<s32>(bfc, 0x10) = bits(shape2->mPrevPosition.x);
    field<s32>(bfc, 0x14) = bits(shape2->mPrevPosition.y);
    field<s32>(bfc, 0x18) = bits(shape2->mPrevPosition.z);
    field<f32>(bfc, 0x58) = radius;
    field<u16>(bfc, 0x28) = query->mShape->mAttribute;
    field<s32>(bfc, 0x2C) = query->mShape->mFlags;
    ((CollisionShape*)bfc)->update();
    field<s32>(bfc, 0x78) = (s32)bfc;
    f32 x15 = field<f32>(bfc, 0x8C);
    f32 x16 = field<f32>(bfc, 0x90);
    f32 x17 = field<f32>(bfc, 0x94);
    f32 length = __builtin_sqrtf(x15 * x15 + x16 * x16 + x17 * x17);
    ((sead::Vector3f*)((s32)bfc + 0x8C))->normalize();
    ((sead::Vector3f*)((s32)bfc + 0x8C))->setMul(*(sead::Vector3f*)((s32)bfc + 0x8C), radius);
    if (length <= 3.0f) {
        if (isEveryRoom == 0) {
            for (;;) {
                for (s32 i = 0; i < 0xF; i++) {
                    if ((layerMask & lsl(1, i)) != 0) hits = hits | checkLists(collisionLists, (sead::BoundBox3f*)((s32)bfc + 0xA4), i, (HitQuery*)((s32)bfc + 0x5C));
                }
                if (hits != 0) break;
                if (distance >= length) goto LD0;
                distance += radius;
                if (!(distance >= length)) {
                    ((sead::Vector3f*)((s32)bfc + 4))->setAdd(*(sead::Vector3f*)((s32)bfc + 4), *(sead::Vector3f*)((s32)bfc + 0x8C));
                    collisionShape = (CollisionShape*)bfc;
                } else {
                    CollisionShape* shape3 = query->mShape;
                    s32 x34 = bits(shape3->mPosition.x);
                    y = bits(shape3->mPosition.y);
                    field<s32>(bfc, 0xC) = bits(shape3->mPosition.z);
                    collisionShape = (CollisionShape*)bfc;
                    field<s32>(bfc, 0x4) = x34;
                    field<s32>(bfc, 0x8) = y;
                }
                collisionShape->update();
            }
        } else {
            for (;;) {
                for (s32 j = 0; j < 0xF; j++) {
                    if ((layerMask & lsl(1, j)) != 0) hits = hits | checkGlobalList((sead::BoundBox3f*)((s32)bfc + 0xA4), j, (HitQuery*)((s32)bfc + 0x5C));
                }
                if (hits != 0) break;
                if (distance >= length) goto LD0;
                distance += radius;
                if (!(distance >= length)) {
                    ((sead::Vector3f*)((s32)bfc + 4))->setAdd(*(sead::Vector3f*)((s32)bfc + 4), *(sead::Vector3f*)((s32)bfc + 0x8C));
                    collisionShape2 = (CollisionShape*)bfc;
                } else {
                    CollisionShape* shape4 = query->mShape;
                    s32 x55 = bits(shape4->mPosition.x);
                    s32 y2 = bits(shape4->mPosition.y);
                    field<s32>(bfc, 0xC) = bits(shape4->mPosition.z);
                    collisionShape2 = (CollisionShape*)bfc;
                    field<s32>(bfc, 0x4) = x55;
                    field<s32>(bfc, 0x8) = y2;
                }
                collisionShape2->update();
            }
        }
        vector3f = (sead::Vector3f*)field<s32>(bfc, 0x5C);
        if (vector3f) {
            vector3f->setAdd(*vector3f, *(sead::Vector3f*)((s32)bfc + 0xA4));
            sead::Vector3f* vector3f2 = (sead::Vector3f*)field<s32>(bfc, 0x5C);
            vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)((s32)bfc + 0xB0));
        }
    LD0:;
        result = hits;
    } else {
        result = checkHitInRoom(query, layerMask);
    }
    return result;
}

bool ShadowLinkSword::canUse()
{
    return mClashTimer <= 0 ? 1 : 0;
}
