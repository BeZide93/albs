#include "Actor/EventPlayerHost.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Types.hpp"

void TalkEvent::start()
{
    FlowEvent::start();
    mFlowPlayer.initTalkers(mTalker);
}

TalkEvent::TalkEvent()
    : FlowEvent(sEmptyString, 0, -1, true)
{
    mTalker = NULL;
}

TalkEvent::~TalkEvent()
{

}
