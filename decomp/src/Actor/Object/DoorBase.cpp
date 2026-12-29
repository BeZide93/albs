#include "Actor/Object/DoorBase.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void DoorBase::setSubAnimResource(s32 index, const sead::SafeString& name)
{
    mSubAnimator->loadResource(index, name, mProfile->mModelResources[0]);
}

void Animator::loadResource(s32 index, const sead::SafeString& name, ModelResource* archive)
{
    AnimData* animData = archive->findAnim(name, 1);
    if (!animData) {
        AnimData** resources = mResources;
        if ((u32)mResourceNum > (u32)index) resources = &resources[index];
        *resources = NULL;
        return;
    }
    if (mType < 0) mType = animData->mAnimation->mType;
    AnimData** resources2 = mResources;
    if ((u32)mResourceNum > (u32)index) resources2 = &resources2[index];
    *resources2 = animData;
}

void DoorBase::setAnimResource(s32 index, const sead::SafeString& name)
{
    mAnimator->loadResource_00169688(index, name, mProfile->mModelResources[0]);
}

s32 DoorBase::startAction(ActionInfo* info)
{
    s32 action = getAction(info);
    if (action == 2) mIsOpened = true;
    return action;
}

void DoorBase::createCollisionBody(f32 back, f32 side, f32 up)
{
    sead::Vector3f position;
    sead::Vector3f vector;
    sead::Vector3f offset;
    s32 b28;
    CollisionBody* p = new CollisionBody();
    mCollisionBody = p;
    CollisionShape* shape = mShape;
    field<s32>(p, 0x18) = (s32)shape;
    updateDirections();
    position.setMulAdd(-back, mForward, mPosition);
    f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
    position.y = shapeHalfSize3 + up + position.y;
    offset.setMul(mSide, side);
    vector = offset;
    position.setAdd(position, vector);
    shape->mPosition = position;
    b28 = mId;
    mCollisionBody->setOwner(&b28);
    mCollisionBody->mShape->mAttribute = 4;
    mCollisionBody->update();
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 0);
}

void DoorBase::updateModelMatrix()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mAngleX, mAngle, &mPosition);
    mModel->updateMatrix();
}

void DoorBase::initShape(s32 index)
{
    if (mShape) return;
    CollisionShape* collisionShape = createShape(index);
    mShape = collisionShape;
    collisionShape->update();
}

void DoorBase::playAnim(s32 anim)
{
    AnimRequest animRequest(anim, 0, false);
    mAnimator->play(&animRequest);
    mAnimator->apply(mModel, 0);
}

void DoorBase::initSubAnimator(u16 num)
{
    mSubAnimator = createAnimator(num, true);
}

void DoorBase::initAnimator(u16 num)
{
    mAnimator = createAnimator(num, true);
}

void DoorBase::updateSubAnim()
{
    Animator* subAnimator = mSubAnimator;
    if (!subAnimator) return;
    subAnimator->update();
    mSubAnimator->apply(mModel, 0);
}

void DoorBase::updateAnim()
{
    Animator* animator = mAnimator;
    if (!animator) return;
    animator->update();
    mAnimator->apply(mModel, 0);
}

void DoorBase::startSubAnimator()
{
    mSubAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mSubAnimator->play(&animRequest);
    mSubAnimator->apply(mModel, 0);
}

void DoorBase::startAnimator()
{
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest animRequest(0, 0xA, false);
    mAnimator->play(&animRequest);
    mAnimator->apply(mModel, 0);
}

void DoorBase::setAnimSpeed(f32 speed)
{
    Animator* animator = mAnimator;
    if (animator) animator->mTracks->mSpeed = speed;
}

DoorBase::DoorBase(ActorParam* param)
    : InteractActor(param)
{
    mAngleX = param->mAngleX;
    mModel = NULL;
    mShape = NULL;
    mCollisionBody = NULL;
    mOpenEvent = new WaitEvent(mId, 2);
    mAnimator = NULL;
    mSubAnimator = NULL;
    mIsOpened = false;
    mHasClosed = false;
    mHasOpened = false;
    unk497 = 0;
}

void DoorBase::requestEventEnd()
{
    mOpenEvent->requestEnd();
}

bool DoorBase::isInRange()
{
    return InteractActor::isInRange();
}

s32 DoorBase::getAction(ActionInfo* info)
{
    return mIsOpened ? 0 : 2;
}

bool DoorBase::isAnimEnd()
{
    Animator* animator = mAnimator;
    if (animator) {
        AnimTrack* tracks = animator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (tracks->mFrame <= 0.0f) return true;
            } else if (tracks->mFrame == tracks->mEndFrame) {
                return true;
            }
        }
        return false;
    }
    return true;
}

f32 DoorBase::getAnimEndFrame()
{
    Animator* animator = mAnimator;
    return !animator ? 0.0f : animator->mTracks->mEndFrame;
}
