#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Math/Vector.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 TalkActor::startAction(ActionInfo* info)
{
    u8 v = unk475;
    mIsTalkRequested = true;
    return v;
}

// Does the talk event's numbered action of this actor, called every frame until it returns true.
bool TalkActor::updateTalkAction(s32 action)
{
    return true;
}

void TalkActor::warpToRail(s32 rail, s32 isAtEnd)
{

}

void TalkActor::init()
{
    registerEventReceiver();
    ActorBase::init();
}

// Answers the talk event's numbered question, which decides how the talk goes on.
s32 TalkActor::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    return 0;
}

bool TalkActor::preCalc()
{
    u16 talkCooldown = mTalkCooldown;
    if (talkCooldown != 0) mTalkCooldown = talkCooldown - 1;
    return Actor::preCalc();
}

// After a talk the actor can't be talked to for a second.
void TalkActor::onTalkEnd()
{
    mTalkCooldown = 0x1E;
}

void TalkActor::onTalkLeave()
{

}

bool TalkActor::walkRailUntilEnd()
{
    return true;
}

bool TalkActor::playAnimByName(const sead::SafeString& name)
{
    return true;
}

// Turns to the one it talks to; without a target it looks ahead again.
s32 TalkActor::setTalkTarget(Actor* target, s32 turnsBody)
{
    return (s32)this;
}

bool TalkActor::startTalk(sead::SafeString* label)
{
    u8 b10;
    mTalkEvent.mFlowPlayer.setSpeakerKind(cSpeakerKind_Default);
    initTalkOption(&b10);
    return mTalkEvent.TalkEvent::requestTalk(&mTalker, &b10, label);
}

void TalkActor::startRailWalk(u8 rail, u8 isReversed)
{

}

void TalkActor::onEventCalc(Event* event)
{
    u8 b10;
    if (mIsTalkRequested) {
        initTalkOption(&b10);
        mTalkEvent.TalkEvent::requestTalk(&mTalker, &b10, NULL);
        mIsTalkRequested = false;
    }
}

// Deletes the actor unless the flags of its placement let it appear; returns true if it was deleted.
s32 TalkActor::deleteUnlessFlagged()
{
    s32 v3;
    if (!((ActorParam*)&mParamProfile)->isEraseFlagOn() && ((ActorParam*)&mParamProfile)->isAppearFlagOn()) {
        v3 = 0;
    } else {
        v3 = 1;
        mIsDead = true;
    }
    return v3;
}

void TalkActor::onSpeakEnd()
{

}

void TalkActor::onTalkJoin()
{

}

void TalkActor::onSpeakStart()
{

}

TalkActor::TalkActor(ActorParam* param, u8 action)
    : InteractActor(param), mTalker(this)
{
    unk475 = action;
    mIsTalkRequested = false;
    mTalkCooldown = 0;
}

s32 TalkActor::getAction(ActionInfo* info)
{
    return mTalkCooldown == 0 ? unk475 : 0;
}

s32 TalkActor::getTalkPosition(sead::Vector3f* out)
{
    TalkActor* self = this;
    if (out) {
        out->x = self->mPosition.x;
        out->y = self->mPosition.y;
        self = (TalkActor*)bits(self->mPosition.z);
        out->z = flt((s32)self);
    }
    return (s32)self;
}
