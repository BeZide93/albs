#include "Actor/Actor.hpp"
#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool ActorTalker::updateAction(s32 action)
{
    if (!getTalkActor()) return true;
    TalkActor* talkActor6 = getTalkActor();
    return talkActor6->updateTalkAction(action);
}

s32 ActorTalker::checkBranch(s32 a1, s32 a2, s32 branch)
{
    if (!getTalkActor()) return 0;
    TalkActor* talkActor6 = getTalkActor();
    return talkActor6->checkTalkBranch(a1, a2, branch);
}

void ActorTalker::onTalkEnd()
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->onTalkEnd();
    Talker::onTalkEnd();
}

void ActorTalker::onLeave()
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->onTalkLeave();
    Talker::onLeave();
}

s32 ActorTalker::playAnimByName(const sead::SafeString& name)
{
    if (!getTalkActor()) return 1;
    TalkActor* talkActor6 = getTalkActor();
    return talkActor6->playAnimByName(name);
}

void ActorTalker::onSpeakEnd()
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->onSpeakEnd();
    Talker::onSpeakEnd();
}

void ActorTalker::onJoin()
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->onTalkJoin();
    Talker::onJoin();
}

void ActorTalker::onSpeakStart()
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->onSpeakStart();
    Talker::onSpeakStart();
}

ActorTalker::ActorTalker(Actor* actor)
    : Talker(actor)
{
    mNumber0 = 0;
    mNumber1 = 0;
    mNumber2 = 0;
}

s32 ActorTalker::getNumber0()
{
    return mNumber0;
}

void ActorTalker::getPosition(sead::Vector3f* out)
{
    if (!getTalkActor()) return;
    TalkActor* talkActor6 = getTalkActor();
    talkActor6->getTalkPosition(out);
}

TalkActor* ActorTalker::getTalkActor()
{
    Actor* actor = sActorMgr->mTable.findById(mActorId);
    TalkActor* talkActor = sead::DynamicCast<TalkActor>(actor);
    return talkActor;
}

s32 ActorTalker::getNumber1()
{
    return mNumber1;
}

s32 ActorTalker::getNumber2()
{
    return mNumber2;
}
