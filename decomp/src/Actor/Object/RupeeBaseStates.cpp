#include "Actor/Object/RupeeBaseStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBase.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/FloorKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

void RupeeBase::enterHappyLake()
{

}

void RupeeBase::executeRupeeFountain()
{
    s32 effect[2];
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "WaterCrown");
    mStateMachine.change(cState_Rock);
}

void RupeeBase::enterFloorBreak()
{
    mCollisionKind = 2;
}

void RupeeBase::enterWaterFloat()
{
    startWaterFloat();
    if (mSerial >= 0) return;
    startVanish(-1);
}

void RupeeBase::executeRuralColosseum()
{
    f32 y;
    f32 velocityY = mVelocity.y - 0.03f;
    mVelocity.y = velocityY;
    if (velocityY < 0.0f) mCollisionMask = 0xFF;
    if (velocityY <= -0.3f) velocityY = -0.3f;
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    if (mPosition.y <= mStartPosition.y && getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
        mStateMachine.change(cState_Shrink);
        return;
    }
    if (isOnGround()) {
        y = mVelocity.y;
        if (0.0f > y) {
            mVelocity.y = -y;
            mVelocity.setMul(mVelocity, 0.5f);
            playBoundSound();
            s32 bounceNum = (u8)(mBounceNum + 1);
            mBounceNum = bounceNum;
            if ((u32)bounceNum > 2) mStateMachine.change(cState_Stop);
        }
    }
}

void RupeeBase::enterTreasureBox()
{
    mCollisionKind = 2;
    mIsTakeBlocked = true;
    mCanTake = false;
    startRise();
}

void RupeeBase::enterRuralStadium()
{
    mStadiumStep = 0;
    mVelocity.y = 0.3f;
}

void RupeeBase::enterRupeeFountain()
{

}

void RupeeBase::enterRuralColosseum()
{
    mCollisionMask = 0;
}

Actor* spawnRupee(sead::Vector3f* position, s16 kind, s16 mode, sead::Vector3f* velocity, s16 room)
{
    s32 param[177];
    RupeeBase* rupeeBase2;
    ActorBase* actorBase2;
    f32 x;
    ActorBase* actorBase;
    RupeeBase* rupeeBase;
    if ((u32)kind < 6) {
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(sRupeeActorIds[kind]);
        if (room >= 0) {
            ((ActorParam*)param)->mRoom = room;
        } else {
            ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
        }
        ((ActorParam*)param)->mArgs[0] = mode;
        ((ActorParam*)param)->mArgs[1] = kind;
        ((ActorParam*)param)->mPosition.x = position->x;
        ((ActorParam*)param)->mPosition.y = position->y;
        ((ActorParam*)param)->mPosition.z = position->z;
        ((ActorParam*)param)->mAngleY = 0;
        switch (mode) {
        case 0: case 10:
            actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
            rupeeBase = sead::DynamicCast<RupeeBase>(actorBase);
            if (!rupeeBase) return NULL;
            rupeeBase->mIsTakeBlocked = false;
            rupeeBase->mCanTake = true;
            break;
        case 1: case 3: case 5:
            sActorMgr->requestSpawn(((ActorParam*)param));
            return (Actor*)1;
        case 2: case 4: case 6: case 7: case 8: case 9: case 11:
            actorBase2 = sActorMgr->spawn(((ActorParam*)param), 0);
            rupeeBase2 = sead::DynamicCast<RupeeBase>(actorBase2);
            if (!rupeeBase2) return NULL;
            if (mode == 7) {
                rupeeBase2->mTargetPosition = *velocity;
                rupeeBase2->mFlightDrop = rupeeBase2->mPosition.y - rupeeBase2->mTargetPosition.y;
            } else {
                rupeeBase2->mVelocity = *velocity;
            }
            break;
        default:
            return NULL;
        }
        return (Actor*)1;
    }
    return NULL;
}
