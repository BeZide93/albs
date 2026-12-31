#include "Actor/Boss/ObjMediumSummons.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void ObjMediumSummons::executeAppear()
{
    if ((s32)mStateMachine.mTimer > 0x1E) mStateMachine.change(cState_Summon);
}

void ObjMediumSummons::executeSummon()
{
    if (mReplacesSoldiers) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        s32 index = 1;
        s32 tableSize = (s32)((u8*)sActorMgr2->mTable.mEnd + -(s32)actors);
        if ((tableSize >> 2) + 1 > 1) {
            do {
                ActorBase* actors2 = *actors;
                if (actors2 && actors2->mParentId == mParentId) {
                    ActorBase* actors3 = *actors;
                    actors3->mFlags |= 2;
                }
                index++;
                actors = &actors[1];
            } while ((tableSize >> 2) + 1 > index);
        }
    }
    mStateMachine.change(cState_Erase);
}

void ObjMediumSummons::spawnSoldier()
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    switch (mKind) {
    case 0:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierDagger);
        break;
    case 1:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierBlue);
        break;
    case 2:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierRedSpear);
        break;
    case 3:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierGreen);
        break;
    case 4:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierGreenSpear);
        break;
    case 5:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyShooterArrow);
        break;
    case 6:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyShooterSpear);
        break;
    case 7:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemySoldierGreat);
        break;
    case 8:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyMoriblinSword);
        break;
    case 9:
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_EnemyMoriblinSpear);
        break;
    default:
        return;
    }
    ((ActorParam*)param)->mPlacementId = -1;
    ((ActorParam*)param)->mRoom = (u16)mRoom;
    ((ActorParam*)param)->mPosition = mPosition;
    s32 angle = mAngle;
    ((ActorParam*)param)->mArgs[1] = -1;
    ((ActorParam*)param)->mArgs[2] = 1;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mArgs[3] = 1;
    ((ActorParam*)param)->mParentId = mParentId;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjMediumSummons::enterErase()
{

}

void ObjMediumSummons::enterAppear()
{
    s32 handle[2];
    sead::Vector3f effectPosition;
    s32 angles[3];
    sead::Matrix34f matrix;
    f32 x;
    const char* effectName = sObjMediumSummonsAnimNames[mKind].cstr();
    if (!mEventPlayer.mEffects) {
        mEffect.mEvent = NULL;
        mEffect.mId = 0;
    } else {
        xlink::EventELink* event = mEffect.mEvent;
        if (event && event->mId == mEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, effectName);
        mEffect = (*(xlink::HandleELink*)handle);
    }
    effectPosition.x = 0.0f;
    effectPosition.y = 1.5f;
    effectPosition.z = 0.0f;
    effectPosition.setAdd(effectPosition, mPosition);
    s32 angle = mAngle;
    angles[0] = mStartAngleX;
    angles[1] = angle;
    angles[2] = 0;
    makeMatrixXYZ(&matrix, (s32*)angles, &effectPosition);
    xlink::EventELink* event2 = mEffect.mEvent;
    if (event2 && event2->mId == mEffect.mId) event2->setMatrix(&matrix);
    if (mArgs[1] <= 0) {
        playSEAt("SE_Soldier_APPEAR_FROM_WALL_MAGIC", &effectPosition, NULL);
        return;
    }
    playSEAt("SE_Soldier_APPEAR_FROM_WALL_PAINT", &effectPosition, NULL);
}

void ObjMediumSummons::enterSummon()
{
    spawnSoldier();
    ActorBase** replacesSoldiers = (ActorBase**)mReplacesSoldiers;
    if (replacesSoldiers) {
        ActorMgr* sActorMgr2 = sActorMgr;
        replacesSoldiers = sActorMgr2->mTable.mActors;
        s32 v3 = 1;
        s32 v4 = (s32)((u8*)sActorMgr2->mTable.mEnd + -(s32)replacesSoldiers);
        if ((v4 >> 2) + 1 > 1) {
            do {
                ActorBase* replacesSoldiers2 = *replacesSoldiers;
                if (replacesSoldiers2 && replacesSoldiers2->mParentId == mParentId) {
                    ActorBase* replacesSoldiers3 = *replacesSoldiers;
                    replacesSoldiers3->mFlags |= 2;
                }
                v3++;
                replacesSoldiers = &replacesSoldiers[1];
            } while ((v4 >> 2) + 1 > v3);
        }
    }
}

void ObjMediumSummons::fadeEffect()
{
    ObjMediumSummons* self = this;
    xlink::EventELink* event = self->mEffect.mEvent;
    if (event) {
        self = (ObjMediumSummons*)self->mEffect.mId;
        if ((u32)event->mId == (u32)(s32)self) {
            s32 flags = event->mFlags;
            if ((flags & 4) == 0 && (flags & 64) == 0) {
                self = (ObjMediumSummons*)event->mEffect.mEmitterSet;
                if (!self || event->mEffect.mCreateId != bits(self->mStartPosition.y)) return;
                self = (ObjMediumSummons*)self->mParamProfile;
                if ((s32)self <= 0) return;
            }
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
            self = (ObjMediumSummons*)(event->mFlags & ~4 | 8);
            event->mFlags = (s32)self;
        }
    }
}

void requestMediumSummons(sead::Vector3f* position, s32* angle, s32* parentId, s16 kind, bool isPaint, s32* angleX, bool replacesSoldiers)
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
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMediumSummons);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    ((ActorParam*)param)->mPosition.z = position->z;
    ((ActorParam*)param)->mAngleX = *angleX;
    ((ActorParam*)param)->mAngleY = *angle;
    s32 parentId2 = *parentId;
    ((ActorParam*)param)->mArgs[0] = kind;
    ((ActorParam*)param)->mParentId = parentId2;
    ((ActorParam*)param)->mArgs[1] = isPaint ? 1 : -1;
    ((ActorParam*)param)->mArgs[2] = replacesSoldiers ? 1 : -1;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjMediumSummons::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

ObjMediumSummons::ObjMediumSummons(ActorParam* param)
    : Actor(param)
{
    s32 eventPlayerArg[9];
    mStateMachine.mOwner = NULL;
    mEffect.mEvent = NULL;
    mKind = param->mArgs[0];
    s32 kind = mKind;
    mReplacesSoldiers = param->mArgs[2] > 0 ? 1 : 0;
    if ((u32)kind >= 0xA) mKind = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjMediumSummons::enterAppear, &ObjMediumSummons::executeAppear, NULL);
    mStateMachine.registerState(cState_Summon, "cState_Summon", &ObjMediumSummons::enterSummon, &ObjMediumSummons::executeSummon, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjMediumSummons::enterErase, &ObjMediumSummons::executeErase, NULL);
    new (eventPlayerArg) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(eventPlayerArg, 0x18) = param->mArgs[1] > 0 ? 1 : 0;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventPlayerArg, NULL);
    mStateMachine.change(cState_Appear);
    if (mReplacesSoldiers) mFlags |= 2;
}

ObjMediumSummons::~ObjMediumSummons()
{

}
