#include "Actor/Talker.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TalkFlowPlayer::removeTalker(Talker* talker)
{
    talker->mFlowPlayer = NULL;
    sead::ListNode* listNode = (sead::ListNode*)((u8*)talker + mTalkersOffset);
    if (listNode->mNext || listNode->mPrev) {
        listNode->erase();
        mTalkers.mCount--;
    }
}

bool Talker::updateAction(s32 action)
{
    return true;
}

s32 Talker::checkBranch(s32 a1, s32 a2, s32 branch)
{
    return -1;
}

void Talker::onTalkEnd()
{
    mTalkTarget = NULL;
}

void Talker::onLeave()
{
    mTalkTarget = NULL;
}

s32 Talker::playAnimByName(const sead::SafeString& name)
{
    return 1;
}

void Talker::onSpeakEnd()
{

}

void Talker::onJoin()
{
    mTalkTarget = NULL;
}

void Talker::onSpeakStart()
{

}

Talker::Talker(Actor* actor)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mActorId = 0;
    mTurnsBody = false;
    mFlowPlayer = NULL;
    mTalkTarget = NULL;
    mActorId = actor->mId;
}

Talker::~Talker()
{
    TalkFlowPlayer* flowPlayer = mFlowPlayer;
    if (flowPlayer) flowPlayer->removeTalker(this);
}

const char* Talker::getStringFile()
{
    return NULL;
}

s32 Talker::getNumber0()
{
    return 0;
}

const char* Talker::getStringLabel()
{
    return NULL;
}

void Talker::getPosition(sead::Vector3f* out)
{
    Actor* actor = sActorMgr->mTable.findById(mActorId);
    Actor* actor2 = sead::DynamicCast<Actor>(actor);
    *out = actor2->mPosition;
}

s32 Talker::getNumber1()
{
    return 0;
}

s32 Talker::getNumber2()
{
    return 0;
}
