#include "Actor/Object/ObjCreepeeBomb.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyCreepee.hpp"
#include "Actor/Enemy/EnemyCreepeeStates.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

extern s32 data_006A0E50;
extern s32 data_006A0E54;
extern s32 data_006A0E58;
extern s32 data_006A0E5C;

bool ObjCreepeeBomb::preCalc()
{
    s32 result;
    s32 isNear = isInRange();
    s32 isActive = Actor::preCalc();
    s32 v5 = 0;
    if (isActive != v5) {
        isActive = isNear;
        v5 = 0;
    }
    if (isActive == v5) {
        mIsDead = true;
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

void ObjCreepeeBomb::enterMove()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 diffX = mPosition.x - playerPosition->x;
    f32 diffZ = mPosition.z - playerPosition->z;
    f32 distance = __builtin_sqrtf(diffX * diffX + diffZ * diffZ);
    if (distance > 5.0f) {
        s32 angle = mAngle;
        f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 cos = sinCos[2];
        f32 cosStep = sinCos[3];
        mVelocity.x = (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.15f;
        mVelocity.y = 0.03f;
        mVelocity.z = (cos + cosStep * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) * 0.2f;
    } else {
        s32 angle2 = mAngle;
        f32 speed = distance * 0.035714287f;
        f32* sinCos2 = &sSinCosTable[((u32)angle2 >> 0x18) * 4];
        f32 cos2 = sinCos2[2];
        f32 cosStep2 = sinCos2[3];
        mVelocity.x = (*sinCos2 + sinCos2[1] * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * speed;
        mVelocity.y = 0.03f;
        mVelocity.z = (cos2 + cosStep2 * ((f32)(u32)(angle2 & 0xFFFFFF) * 5.9604645e-8f)) * speed;
    }
    mAngle = 0;
}

void ObjCreepeeBomb::executeExplosion()
{
    if (mStateMachine.mTimer >= 0xA) mIsDead = true;
}

void ObjCreepeeBomb::enterExplosion()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mModel->setVisible(false);
    s32 shapeSize = (s32)((u8*)mShape + 0x58);
    field<f32>(shapeSize, 0x0) = 1.0f;
    field<f32>(shapeSize, 0x4) = 1.0f;
    field<f32>(shapeSize, 0x8) = 1.0f;
}

void spawnCreepeeBomb(sead::Vector3f* position, s32* angle, s32 parentId, bool isIce)
{
    s32 param[177];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(field<s32>(isIce ? (void*)&cActorId_ObjIceCreepeeBomb : (void*)&cActorId_ObjCreepeeBomb, 0x0));
    ((ActorParam*)param)->mParentId = parentId;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mPosition.y = y - 0.25f;
    ((ActorParam*)param)->mAngleY = *angle;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

bool ObjCreepeeBomb::onMoveContact(ContactInfo* contact)
{
    if ((contact->mAttribute & 0x7E0) == 0x240) return false;
    return onContact(contact);
}

void ObjCreepeeBomb::calc()
{
    CollisionShape* shape = mShape;
    mHasHitIron = false;
    if (shape && mCollider->mIsEnabled) {
        f32 x = mPosition.x;
        f32 y = mPosition.y;
        f32 z = mPosition.z;
        if ((u8)mStateMachine.mState == cState_Move) y = y - field<f32>(shape, 0x5C) * 0.5f;
        shape->mPosition.x = x;
        shape->mPosition.y = y;
        shape->mPosition.z = z;
        mShape->update();
    }
    mStateMachine.execute();
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->followActor();
}

bool ObjCreepeeBomb::onAttackContact(ContactInfo* contact)
{
    if (mHasHitIron || contact->mOtherId == mParentId) return false;
    if ((u8)mStateMachine.mState != cState_Explosion) mStateMachine.change(cState_Explosion);
    mHasHitIron = (s32)((u32)(contact->mAttribute & 0x7E0) >> 5) == 7 ? 1 : 0;
    return true;
}

void ObjCreepeeBomb::executeMove()
{
    sead::Vector3f correction;
    f32 radius = field<f32>(mShape, 0x58);
    if (moveAndCollide(&correction, &sCreepeeBombMoveOffset, 0xDDF, radius) == 0) {
        f32 maxFallSpeed = radius * -2.0f;
        f32 velocityY = mVelocity.y - 0.005f;
        mVelocity.y = velocityY;
        if (!(velocityY > maxFallSpeed)) velocityY = maxFallSpeed;
        mVelocity.y = velocityY;
        mPosition.setAdd(mPosition, mVelocity);
        return;
    }
    if (touchesWater()) {
        mIsDead = true;
        ((EventPlayerHost&)*this).playWaterFall();
        return;
    }
    if (!touchesValley()) {
        mStateMachine.change(cState_Explosion);
        return;
    }
    mIsDead = true;
    ((EventPlayerHost&)*this).playValley();
}

ObjCreepeeBomb::ObjCreepeeBomb(ActorParam* param)
    : Actor(param)
{
    s32 modelCreateArg[15];
    s32 b2c[2];
    ObjCreepeeBomb* objCreepeeBomb;
    ActorProfile* actorProfile;
    f32 x;
    mStateMachine.mOwner = NULL;
    mCollider = NULL;
    mShape = NULL;
    s32 v = data_006A0E50;
    s32 v2 = data_006A0E54;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v;
    mAttackDelegate.mFunction[1] = v2;
    s32 v3 = data_006A0E58;
    s32 v4 = data_006A0E5C;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v3;
    mMoveDelegate.mFunction[1] = v4;
    mModel = NULL;
    mShadow = NULL;
    mHasHitIron = false;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjIceCreepeeBomb) {
        actorProfile = ActorProfile::get(cActorId_EnemyIceCreepee);
    } else {
        actorProfile = ActorProfile::get(cActorId_EnemyCreepee);
    }
    if (!actorProfile) {
        objCreepeeBomb = this;
        mIsDead = true;
    } else {
        ModelResource* modelResources = actorProfile->mModelResources[0];
        if (modelResources) {
            ModelData* modelData = modelResources->findModel("Creepee_bomb");
            new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
            new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
            ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
            ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
            ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
            ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
            ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
            ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
            ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
            ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
            ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
            ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
            ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
            ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
            ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
            mModel = actorModel;
            mEventPlayer.mModel = actorModel;
            mShadow = createShadow(0);
            CollisionShape* collisionShape = createShape(0);
            f32 z = mPosition.z;
            f32 x17 = mPosition.y - field<f32>(collisionShape, 0x5C) * 0.5f;
            collisionShape->mPosition.x = mPosition.x;
            collisionShape->mPosition.y = x17;
            collisionShape->mPosition.z = z;
            collisionShape->update();
            mShape = collisionShape;
            mCollider = new Collider();
            HitAttr* attr = getHitAttr(0);
            mHitAttr = attr;
            mDefaultHitAttr = attr;
            field<s32>(b2c, 0x0) = mId;
            initCollider(mCollider, mShape, mHitAttr, (s32*)b2c, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
            sead::Vector3f* attackDirection = &mCollider->mAttr.mAttackDirection;
            makeVector(attackDirection, param->mAngleY, 1.0f);
            attackDirection->y = 0.0f;
            mContactDelegate = (ContactDelegate*)&mMoveDelegate;
            mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
            mEventPlayer.mStateNum = 2;
            mStateMachine.initialize(this, 2);
            mStateMachine.registerState(cState_Move, "cState_Move", &ObjCreepeeBomb::enterMove, &ObjCreepeeBomb::executeMove, NULL);
            mStateMachine.registerState(cState_Explosion, "cState_Explosion", &ObjCreepeeBomb::enterExplosion, &ObjCreepeeBomb::executeExplosion, NULL);
            mStateMachine.change(cState_Move);
        } else {
            mIsDead = true;
        }
        objCreepeeBomb = this;
    }
}

ObjCreepeeBomb::~ObjCreepeeBomb()
{

}
