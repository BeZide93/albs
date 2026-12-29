#include "Event/BellEventStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/ObjMaple.hpp"
#include "Actor/Object/MapleStep.hpp"
#include "Actor/Object/MojTelephone.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/BellEvent.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Message/SpeakerKind.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

bool BellEvent::onFlowEvent(s32 kind)
{
    if (kind == 0) {
        Actor* maple = sActorMgr->mTable.findById(mMapleId);
        if (maple) {
            ObjMaple* objMaple = sead::DynamicCast<ObjMaple>(maple);
            if (objMaple) objMaple->playTalkAnim();
        }
    }
    return true;
}

void BellEvent::executeTakeOff()
{
    ActorBase* candidate;
    f32 x;
    if (!mHasFoundTelephone) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->findNextActor(cActorId_MojTelephone, sActorMgr2->mTable.mActors);
        ActorBase* telephone = *actors;
        ActorBase** nextActors = actors;
        telephone = sead::DynamicCast<MojTelephone>(telephone);
        if (sActorMgr->mTable.mEnd != nextActors) {
            for (;;) {
                candidate = *nextActors;
                candidate = sead::DynamicCast<MojTelephone>(candidate);
                if (candidate) {
                    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                    f32 x5 = playerPosition->x - field<f32>(candidate, 0x3D0);
                    f32 x6 = playerPosition->z - field<f32>(candidate, 0x3D8);
                    if (10000.0f > x5 * x5 + x6 * x6) break;
                }
                nextActors = sActorMgr->findNextActor(cActorId_MojTelephone, &nextActors[1]);
                if (sActorMgr->mTable.mEnd == nextActors) goto L61;
            }
            telephone = candidate;
            goto L63;
        }
    L61:;
        if (!telephone) goto L6A;
    L63:;
        addActiveActor(telephone->mId);
        mHasFoundTelephone = true;
    }
L6A:;
    Actor* actor = sActorMgr->mTable.findById(mMapleId);
    if (actor) {
        ObjMaple* objMaple = sead::DynamicCast<ObjMaple>(actor);
        if (objMaple && objMaple->mStep == cMapleStep_End) mStateMachine.change(cState_End);
    }
}

void BellEvent::exitWarp(s32 next)
{
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    if (flowMgr->mPlayer == &mFlowPlayer) flowMgr->mPlayer = NULL;
    mFlowPlayer.FlowPlayer::end();
}

void BellEvent::enterMiss()
{

}

void BellEvent::enterWarp()
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMaple);
    ((ActorParam*)param)->mArgs[0] = 0;
    ActorBase* maple = sActorMgr->spawn(((ActorParam*)param), 0);
    if (maple) mMapleId = maple->mId;
    mFlowPlayer.MessageFlowPlayer::start("WarpEvent_Maple");
    mFlowPlayer.setSpeakerKind(cSpeakerKind_Maple);
    sMessageMgr->mFlowMgr->mPlayer = &mFlowPlayer;
}

void BellEvent::executeSwingBell()
{
    if ((s32)mStateMachine.mTimer <= 0x78) return;
    mStateMachine.change(cState_Warp);
}

void BellEvent::enterTakeOff()
{
    s32 param[178];
    mIsDeparture = true;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjMaple);
    ((ActorParam*)param)->mArgs[0] = 1;
    ActorBase* maple = sActorMgr->spawn(((ActorParam*)param), 0);
    if (maple) mMapleId = maple->mId;
    mHasFoundTelephone = false;
    sMenuMgr->skipWipe();
}

void BellEvent::enterSwingBell()
{
    sMenuMgr->closeTopWindow();
    sPlayerMgr->startRingBell();
}
