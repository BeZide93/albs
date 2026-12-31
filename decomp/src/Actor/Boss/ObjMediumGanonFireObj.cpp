#include "Actor/Boss/ObjMediumGanonFireObj.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006A2134[];

void ObjMediumGanonFireObj::updateMatrix()
{
    sead::Vector3f shadowScale;
    f32 x;
    if (mScale.x != 0.0f || mScale.y != 0.0f || mScale.z != 0.0f) {
        makeMatrixY(&mMatrix, mAngle, &mPosition);
        mShadow->setPosition(&mPosition);
        f32 scaleZ = mScale.z;
        shadowScale.x = mScale.x;
        shadowScale.y = 1.0f;
        shadowScale.z = scaleZ;
        mShadow->setScale(&shadowScale);
    }
}

void ObjMediumGanonFireObj::calc()
{
    mShadow->setVisible(false);
    mStateMachine.execute();
    mPosition.setAdd(mPosition, mVelocity);
    updateMatrix();
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
}

bool ObjMediumGanonFireObj::onContact(ContactInfo* contact)
{
    s32 isAccepted;
    s32 otherId = contact->mOtherId;
    if (otherId == mParentId) {
        isAccepted = 0;
    } else {
        if (sActorMgr->mTable.findById(otherId)) {
            HitAttr* queryAttr = contact->mQueryAttr;
            if (queryAttr && ((u8)queryAttr->mLayer != 0xC || (u16)queryAttr->mWeapon != 4) && (u16)queryAttr->mWeapon == 0x11) mIsDead = true;
        }
        isAccepted = 1;
    }
    return isAccepted;
}

ObjMediumGanonFireObj::ObjMediumGanonFireObj(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    f32 x;
    mStateMachine.mOwner = NULL;
    mShadow = createShadow(0);
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_006A2134);
    mOwnContactDelegate.mOwner = this;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    unk45C = 0;
    unk460 = 0;
    unk464 = 1.0f;
    unk468 = 0.0f;
    unk46C = 0.5f;
    unk470 = 0.0f;
    s32 x5 = bits(sead::Vector3f::zero.x);
    s32 y = bits(sead::Vector3f::zero.y);
    unk47C = bits(sead::Vector3f::zero.z);
    unk474 = x5;
    unk478 = y;
    mScale = *&sead::Vector3f::ones;
    mSpeed = 0.0f;
    updateMatrix();
    CollisionShape* collisionShape = createShape(0);
    mShape = collisionShape;
    s32 shapeFlags = collisionShape->mFlags | 8;
    collisionShape->mFlags = shapeFlags;
    mShape->mFlags = shapeFlags | 0x10000;
    mCollider = new Collider();
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mOwnContactDelegate, 0xFFFF);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjMediumGanonFireObj::enterAppear, &ObjMediumGanonFireObj::executeAppear, &ObjMediumGanonFireObj::exitAppear);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ObjMediumGanonFireObj::enterAttack, &ObjMediumGanonFireObj::executeAttack, &ObjMediumGanonFireObj::exitAttack);
    mStateMachine.change(cState_Appear);
    updateMatrix();
}

ObjMediumGanonFireObj::~ObjMediumGanonFireObj()
{

}
