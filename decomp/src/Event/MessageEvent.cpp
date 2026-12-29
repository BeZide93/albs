#include "Event/MessageEvent.hpp"

#include "Event/CameraEvent.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/FlowPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageFlowMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

FlowPlayer* MessageEvent::getFlowPlayer()
{
    return &mFlowPlayer;
}

bool MessageEvent::requestFlow(const sead::SafeString& startLabel, bool canInterrupt)
{
    mStartLabel.copy(startLabel);
    return CameraEvent::requestWithoutCamera(canInterrupt);
}

void MessageEvent::abort()
{
    MessageFlowMgr* flowMgr = sMessageMgr->mFlowMgr;
    FlowPlayer* flowPlayer = getFlowPlayer();
    if (flowMgr->mPlayer == flowPlayer) {
        flowMgr->mPlayer = NULL;
        sMenuMgr->closeMessage();
    }
    FlowEvent::abort();
}

MessageEvent::MessageEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear)
    : FlowEvent(name, actorId, priority, endsOnClear)
{

}

MessageEvent::~MessageEvent()
{

}
