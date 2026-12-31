#include "Event/MessageFlowPlayer.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWindowNormal.hpp"
#include "Message/MessageWindowYousei.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isFieldMapReady()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->isFieldMapReady();
}

void MenuMgr::setSpeakerName(MessageInfo* name)
{
    MessageWindow* window = mMessageSlot.mWindow;
    MessageWindowNormal* messageWindowNormal = sead::DynamicCast<MessageWindowNormal>(window);
    MessageWindowNormal* messageWindowNormal2 = messageWindowNormal;
    if (!messageWindowNormal2) {
        MessageWindow* window2 = mMessageSlot.mWindow;
        MessageWindowYousei* messageWindowYousei = sead::DynamicCast<MessageWindowYousei>(window2);
        messageWindowNormal2 = (MessageWindowNormal*)messageWindowYousei;
        if (!messageWindowNormal2) return;
    }
    messageWindowNormal2->setName((s32)name);
}

void MenuMgr::setSpeakerKind(SpeakerKind kind)
{
    if (mSpeakerKind == cSpeakerKind_None) mSpeakerKind = kind;
}

void MenuMgr::disableMapTouch()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->disableMapTouch();
}
