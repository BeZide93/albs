#include "Actor/Boss/ObjMediumThunder.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/HitAttr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ObjMediumThunder::executeAppear()
{
    if ((s32)mStateMachine.mTimer > 0x1E) mStateMachine.change(cState_Erase);
}

void ObjMediumThunder::executePrepare()
{
    if ((s32)mStateMachine.mTimer <= 0x41) return;
    if (mArgs[1] <= 0) {
        mStateMachine.change(cState_Appear);
        return;
    }
    mStateMachine.change(cState_Erase);
}

void ObjMediumThunder::enterErase()
{
    mCollider->mIsEnabled = false;
}

void ObjMediumThunder::enterAppear()
{
    s32 handle[2];
    s32 angles[3];
    sead::Vector3f effectScale;
    sead::Matrix34f matrix;
    xlink::EventELink* id;
    f32 x;
    xlink::EventELink* event = NULL;
    mCollider->mIsEnabled = true;
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (!effects) {
        id = event;
    } else {
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, "Thunder");
        event = ((xlink::HandleELink*)handle)->mEvent;
        id = (xlink::EventELink*)((xlink::HandleELink*)handle)->mId;
    }
    f32 angle = flt(mAngle);
    angles[0] = 0;
    (f32&)angles[1] = angle;
    angles[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)angles, &mPosition);
    f32 lengthRate = mLength * 0.1f;
    effectScale.x = 1.0f;
    effectScale.y = 1.0f;
    effectScale.z = lengthRate;
    if (event && (u32)event->mId == (u32)(s32)id) event->setMatrix(&matrix, &effectScale);
    sCameraMgr->shake(5);
}

void ObjMediumThunder::exitPrepare(s32 next)
{
    xlink::EventELink* event = mPrepareEffect.mEvent;
    xlink::HandleELink* id = &mPrepareEffect;
    if (event) {
        id = (xlink::HandleELink*)id->mId;
        if ((u32)event->mId == (u32)(s32)id) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            id = (xlink::HandleELink*)(event->mFlags & ~4 | 8);
            event->mFlags = (s32)id;
        }
    }
}

void ObjMediumThunder::enterPrepare()
{
    s32 handle[2];
    sead::Matrix34f matrix;
    s32 angles[4];
    sead::Vector3f effectPosition;
    if (!mEventPlayer.mEffects) {
        mPrepareEffect.mEvent = NULL;
        mPrepareEffect.mId = 0;
    } else {
        xlink::EventELink* event = mPrepareEffect.mEvent;
        if (event && event->mId == mPrepareEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "ThunderSt");
        mPrepareEffect = (*(xlink::HandleELink*)handle);
    }
    makeVector(&effectPosition, mAngle, 0.1f);
    effectPosition.y = 2.0f;
    effectPosition.setAdd(effectPosition, mPosition);
    f32 angle = flt(mAngle);
    angles[0] = 0;
    (f32&)angles[1] = angle;
    angles[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)angles, &effectPosition);
    xlink::EventELink* event2 = mPrepareEffect.mEvent;
    if (event2 && event2->mId == mPrepareEffect.mId) event2->setMatrix(&matrix);
}

void ObjMediumThunder::updateShape()
{
    sead::Vector3f center;
    f32 sine;
    f32 cosine;
    CollisionShapeOrientedBox* shape = mShape;
    f32 lengthRate = mLength * 0.1f;
    sinCos(&sine, &cosine, mAngle);
    f32 sine2 = sine;
    f32 cosine2 = cosine;
    shape->mRotation.m[1][1] = 1.0f;
    shape->mRotation.m[2][1] = 0.0f;
    shape->mRotation.m[1][0] = 0.0f;
    shape->mRotation.m[1][2] = 0.0f;
    shape->mRotation.m[0][1] = 0.0f;
    shape->mRotation.m[0][0] = cosine2;
    shape->mRotation.m[0][2] = sine2;
    shape->mRotation.m[2][0] = -sine2;
    shape->mRotation.m[2][2] = cosine2;
    s32 angle = mAngle;
    makeVector(&center, angle, getShapeHalfSize(0, 2) * lengthRate);
    center.y = 0.0f;
    center.setAdd(center, mPosition);
    f32 shapeHalfSize7 = getShapeHalfSize(0, 1);
    f32 x14 = shapeHalfSize7 + center.y;
    shape->mPosition.x = center.x;
    shape->mPosition.y = x14;
    shape->mPosition.z = center.z;
    shape->mSize.z = mBaseLength * lengthRate;
    shape->update();
}

void requestMediumThunder(sead::Vector3f* position, s32* angle, s32* parentId, s16 kind, bool isErased)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumThunder);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleY = *angle;
    s32 parentId2 = *parentId;
    ((ActorParam*)param)->mArgs[0] = kind;
    ((ActorParam*)param)->mParentId = parentId2;
    ((ActorParam*)param)->mArgs[1] = toInt(isErased ? 1.0f : -1.0f);
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjMediumThunder::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

ObjMediumThunder::ObjMediumThunder(ActorParam* param)
    : Actor(param)
{
    s32 ownerId[2];
    s32 b5c[11];
    f32 x;
    s32 v;
    ObjMediumThunder* objMediumThunder;
    F3 q1;
    mStateMachine.mOwner = NULL;
    mShape = (CollisionShapeOrientedBox*)createShape(0);
    mCollider = new Collider();
    mPrepareEffect.mEvent = NULL;
    mLength = 10.0f;
    CollisionShape* collisionShape = createShape(0);
    mBaseLength = field<f32>(collisionShape, 0x60);
    s16 kind = param->mArgs[0];
    mCollider->mIsEnabled = false;
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    field<s32>(ownerId, 0x0) = mId;
    initCollider(mCollider, mShape, mHitAttr, (s32*)ownerId, param->mRoom, NULL, 0xFFFF);
    if (kind == 0) {
        Collider* collider7 = mCollider;
        collider7->mAttr.mDamage = collider7->mAttr.mDamage >> 1;
    }
    CollisionShapeOrientedBox* shape = mShape;
    s32 v7 = shape->mFlags & ~8;
    shape->mFlags = v7;
    mShape->mFlags = v7 | 0x40000;
    mShape->mFlags = v7 | 0x60000;
    sead::Vector3f* vector3f = &mCollider->mAttr.mAttackDirection;
    makeVector(vector3f, mAngle, 1.0f);
    vector3f->y = 0.0f;
    Actor* actor6 = sActorMgr->mTable.findById(param->mParentId);
    if (!actor6) {
        objMediumThunder = this;
        mIsDead = true;
    } else {
        EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actor6);
        EnemyMediumGanon* enemyMediumGanon = sead::DynamicCast<EnemyMediumGanon>(actor6);
        if (((s32)enemyMedium | (s32)enemyMediumGanon) == 0) {
            mIsDead = true;
        } else {
            q1 = (enemyMedium ? &enemyMedium->mWallRing : &enemyMediumGanon->mWallRing)->castRay(&mPosition, mAngle, NULL);
            f32 wallX = q1.v[0];
            f32 wallZ = q1.v[2];
            s32 direction = (u32)(mAngle + 0x20000000) >> 0x1E;
            if (kind == 1 && (direction == 3 || direction == 1)) {
                mLength = 10.0f;
            } else {
                f32 toWallX = mPosition.x - wallX;
                f32 toWallZ = mPosition.z - wallZ;
                mLength = __builtin_sqrtf(toWallX * toWallX + toWallZ * toWallZ);
            }
            field<s32>(b5c, 0x28) = (s32)&mStateMachine;
            mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
            mEventPlayer.mStateNum = 3;
            mStateMachine.initialize(this, 3);
            mStateMachine.registerState(cState_Prepare, "cState_Prepare", &ObjMediumThunder::enterPrepare, &ObjMediumThunder::executePrepare, &ObjMediumThunder::exitPrepare);
            mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjMediumThunder::enterAppear, &ObjMediumThunder::executeAppear, NULL);
            mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjMediumThunder::enterErase, &ObjMediumThunder::executeErase, NULL);
            new (b5c) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
            ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b5c, NULL);
            mEventPlayer.setVariation(!enemyMediumGanon ? ((u32)kind >= 3 ? 1 : kind) : 2);
            ((StateMachine<ObjMediumThunder>*)field<s32>(b5c, 0x28))->change(cState_Prepare);
            updateShape();
        }
        objMediumThunder = this;
    }
}

ObjMediumThunder::~ObjMediumThunder()
{
    xlink::EventELink* event = mPrepareEffect.mEvent;
    if (event && event->mId == mPrepareEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) goto L29;
        }
        nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
        if (emitterSet2 && event->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
L29:;
}

void xlink::EventELink::setMatrix(sead::Matrix34f* matrix)
{
    sead::Matrix34f assetMatrix;
    sead::Matrix34f effectMatrix;
    sead::Vector3f assetScale;
    f32 x;
    xlink::ResAssetELink* asset = mAsset;
    if (asset) {
        f32 scale = asset->mScale;
        assetScale.x = scale;
        assetScale.y = scale;
        assetScale.z = scale;
        makeSrtMatrix(&assetMatrix, &assetScale, &asset->mRotation, &asset->mOffset);
        multiplyMatrix(&effectMatrix, matrix, &assetMatrix);
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->setMatrix(&effectMatrix);
    }
    mFlags &= ~1;
}

void xlink::EventELink::setMatrix(sead::Matrix34f* matrix, sead::Vector3f* scale)
{
    sead::Vector3f assetScaleArg;
    sead::Vector3f assetScale;
    sead::Vector3f assetOffset;
    sead::Matrix34f assetMatrix;
    sead::Matrix34f effectMatrix;
    f32 x;
    f32 y;
    f32 z;
    xlink::ResAssetELink* asset = mAsset;
    if (asset) {
        assetOffset.x = asset->mOffset.x * scale->x;
        assetOffset.y = asset->mOffset.y * scale->y;
        assetOffset.z = asset->mOffset.z * scale->z;
        assetScale.setMul(*scale, asset->mScale);
        y = assetScale.y;
        z = assetScale.z;
        assetScaleArg.x = assetScale.x;
        assetScaleArg.y = y;
        assetScaleArg.z = z;
        makeSrtMatrix(&assetMatrix, &assetScaleArg, &asset->mRotation, &assetOffset);
        multiplyMatrix(&effectMatrix, matrix, &assetMatrix);
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->setMatrix(&effectMatrix);
    }
    mFlags &= ~1;
}
