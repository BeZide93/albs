#include "Actor/Boss/ObjMediumGanonBallChild.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void ObjMediumGanonBallChild::calc()
{
    sead::Vector3f shadowScale;
    s32 newEffect[2];
    sead::Vector3f* position;
    f32 z;
    f32 x;
    xlink::EventELink* event = mBallEffect.mEvent;
    if (!event) {
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        if (!effectUser) {
            mBallEffect.mId = 0;
        } else {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)newEffect), effectUser, "Ball");
            mBallEffect = (*(xlink::HandleELink*)newEffect);
        }
        xlink::EventELink* event2 = mBallEffect.mEvent;
        if (event2 && event2->mId == mBallEffect.mId) {
            event2->mColor[0] = mColor.r;
            event2->mColor[1] = mColor.g;
            event2->mColor[2] = mColor.b;
            event2->mFlags |= 16;
        }
        event = mBallEffect.mEvent;
        position = &mPosition;
        if (!event || event->mId != mBallEffect.mId) goto LF;
    } else {
        position = &mPosition;
        if (event->mId != mBallEffect.mId) goto LF;
    }
    event->setPosition(position);
LF:;
    mShadow->setVisible(true);
    mStateMachine.execute();
    mPosition.setAdd(mPosition, mVelocity);
    if (mShadowScale.x != 0.0f || mShadowScale.y != 0.0f || mShadowScale.z != 0.0f) {
        mShadow->setPosition(&mPosition);
        z = mShadowScale.z;
        shadowScale.x = mShadowScale.x;
        shadowScale.y = 1.0f;
        shadowScale.z = z;
        mShadow->setScale(&shadowScale);
    }
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
}

bool ObjMediumGanonBallChild::onContact(ContactInfo* contact)
{
    s32 isAccepted;
    s32 otherId = contact->mOtherId;
    if (otherId == mParentId) {
        isAccepted = 0;
    } else {
        sActorMgr->mTable.findById(otherId);
        s32 playerId = sPlayerMgr->getPlayerId();
        if (contact->mOtherId == playerId && (contact->mOtherFlags & 0x400000) == 0) mStateMachine.change(cState_Delete);
        isAccepted = 1;
    }
    return isAccepted;
}

static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

ObjMediumGanonBallChild::ObjMediumGanonBallChild(ActorParam* param)
    : Actor(param),
      mShadow(createShadow(0)),
      mOwnContactDelegate(this, &ObjMediumGanonBallChild::onContact),
      unk484(sead::Vector3f::zero),
      mShadowScale(sead::Vector3f::ones),
      mSpeed(0.0f),
      mPlayerHeight(mStartPosition.y),
      mHasHitWall(false),
      mLifeTimer(0, 1.0f),
      mSlowdownTimer(0xFFFF, 1.0f / 65535.0f),
      unk46C(0, 1.0f)
{
    set(&mCollisionOffset, 0.0f, 0.5f, 0.0f);
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
    mBallEffect.mEvent = NULL;

    mShape = createShape(0);
    mShape->mFlags |= 8;
    mShape->mFlags |= 0x10000;
    mCollider = new Collider();
    mShape->mPosition = mPosition;
    mShape->update();
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mOwnContactDelegate, 0xFFFF);

    mStateMachine.initialize(this, 2);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ObjMediumGanonBallChild::enterAttack, &ObjMediumGanonBallChild::executeAttack, &ObjMediumGanonBallChild::exitAttack);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjMediumGanonBallChild::enterDelete, &ObjMediumGanonBallChild::executeDelete, &ObjMediumGanonBallChild::exitDelete);
    mStateMachine.change(cState_Attack);

    if (mShadowScale.x != 0.0f || mShadowScale.y != 0.0f || mShadowScale.z != 0.0f) {
        mShadow->setPosition(&mPosition);
        sead::Vector3f shadowScale;
        set(&shadowScale, mShadowScale.x, 1.0f, mShadowScale.z);
        mShadow->setScale(&shadowScale);
    }

    // The color and the height of the ball that it comes from.
    Actor* parent = sActorMgr->mTable.findById(mParentId);
    if (parent != NULL && parent->getActorId() == cActorId_ObjMediumGanonBall) {
        const ObjMediumGanonBall* ball = sead::DynamicCast<ObjMediumGanonBall>(parent);
        mColor = ball->mColor;
        mPlayerHeight = ball->mPlayerHeight;
    }
}

ObjMediumGanonBallChild::~ObjMediumGanonBallChild()
{

}
