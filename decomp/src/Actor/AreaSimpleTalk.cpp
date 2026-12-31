#include "Actor/AreaSimpleTalk.hpp"

#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Types.hpp"

s32 AreaSimpleTalk::startAction(ActionInfo* info)
{
    u8 result = mAreaTalkAction;
    mIsTalkRequested = true;
    return result;
}

void AreaSimpleTalk::calc()
{

}

void AreaSimpleTalk::onSpeakStart()
{
    if (mFlagNums[0] != 0) setFlag(0, true);
    TalkActor::onSpeakStart();
}

AreaSimpleTalk::~AreaSimpleTalk()
{

}

s32 AreaSimpleTalk::getAction(ActionInfo* info)
{
    s32 areaTalkAction = TalkActor::getAction(info);
    if (areaTalkAction != 0) {
        if (mFlagNums[1] != 0 && isFlagOn(1)) {
            areaTalkAction = 0;
        } else {
            areaTalkAction = mAreaTalkAction;
        }
    }
    return areaTalkAction;
}
