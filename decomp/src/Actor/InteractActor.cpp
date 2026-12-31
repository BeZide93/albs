#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjBombBase.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 InteractActor::moveWithCollision(sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    return moveWithCollision(&mPosition, offset, codeMask, radius);
}

s32 InteractActor::moveWithCollision(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    sead::Vector3f vector2;
    s32 bb0[15];
    s32 b74[11];
    sead::Vector3f vector;
    f32 x;
    u8 contactOptions;
    ContactQuery contactQuery;
    new (b74) SweepQuery(&contactQuery);
    memcpy(bb0, b74, 0x2A);
    field<f32>(bb0, 0x2C) = 0.0f;
    vector2 = *&sead::Vector3f::zero;
    vector = mPrevPosition;
    ContactDelegate* contactDelegate = mContactDelegate;
    field<s32>(bb0, 0x0) = (s32)position;
    field<s32>(bb0, 0x4) = (s32)contactDelegate;
    field<s32>(bb0, 0x1C) = (s32)&mPosition;
    field<s32>(bb0, 0x20) = (s32)&vector;
    field<f32>(bb0, 0x2C) = radius;
    field<s32>(bb0, 0x30) = bits(offset->x);
    field<s32>(bb0, 0x34) = bits(offset->y);
    field<s32>(bb0, 0x38) = bits(offset->z);
    s32 id = mId;
    field<s32>(bb0, 0x14) = codeMask;
    field<s32>(bb0, 0xC) = id;
    field<u16>(bb0, 0x10) = (u16)mRoom;
    field<s32>(bb0, 0x18) = (s32)mHitAttr;
    clearContacts();
    s32 v4 = sCollisionMgr->checkSphere((SphereSweepQuery*)bb0, mCollisionMask, 2.0f, 4.0f);
    if ((mContactOptions & 1) == 0) {
        contactOptions = mContactOptions;
        if ((contactOptions & 2) != 0) goto L62;
    } else if ((mTouchedCodes & 128) == 0) {
        contactOptions = mContactOptions;
        if ((contactOptions & 2) != 0) goto L62;
    } else {
        if (!mTouchesWater) {
            if (mTouchesLava) ((EventPlayerHost&)*this).playLavaFall();
        } else {
            ((EventPlayerHost&)*this).playWaterFall();
        }
        mContactOptions &= ~1;
        contactOptions = mContactOptions;
        if ((contactOptions & 2) != 0) goto L62;
    }
    if ((contactOptions & 4) == 0) {
        mEventPlayer.setMaterial(mGroundMaterial);
    } else {
        mEventPlayer.setMaterial(mWallMaterial);
    }
L62:;
    ActorProfile* profile = mProfile;
    if (profile && profile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return v4;
}

// Called when the player does the action; returns its number, or 0 if it can't be done after all.
s32 InteractActor::startAction(ActionInfo* info)
{
    return 0;
}

void InteractActor::registerInteractCollider()
{
    if (mIsInteractRegistered) return;
    mIsInteractRegistered = true;
    sCollisionMgr->addCollider(&mInteractCollider, 0xD);
}

void ObjBombBase::enterFallValley()
{
    mShadow->setVisible(false);
    removeInteractCollider();
}

void InteractActor::removeInteractCollider()
{
    if (!mIsInteractRegistered) return;
    mIsInteractRegistered = false;
    sCollisionMgr->removeCollider(&mInteractCollider);
}

// index is that of the shape in the actor's profile.
void InteractActor::createInteractShape(s32 index)
{
    if (!mInteractShape) {
        CollisionShape* collisionShape = createShape(index);
        mInteractShape = collisionShape;
        collisionShape->update();
        mInteractCollider.mShape = mInteractShape;
    }
}

bool InteractActor::isInRange()
{
    bool v = Actor::isInRange();
    mInteractCollider.mIsEnabled = v;
    return v;
}

InteractActor::InteractActor(ActorParam* param)
    : Actor(param)
{
    s32 b10;
    mInteractShape = NULL;
    mIsInteractRegistered = false;
    b10 = mId;
    mInteractCollider.setOwner(&b10);
    mInteractCollider.mRoom = (u16)mRoom;
    mInteractCollider.mAttr.mHitKind = cHitKind_Object;
    mInteractCollider.mAttr.mDamageKind = 0;
    mInteractCollider.mAttr.mDamage = 0;
}

// The number of the action that the A button would do now, 0 for none: 1 open a chest, 2 and 3 open a door, 4 and 5 lift, 0xB talk, 0xC read.
s32 InteractActor::getAction(ActionInfo* info)
{
    return 0;
}
