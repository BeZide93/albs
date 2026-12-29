#pragma once

#include "Event/FlowPlayer.hpp"
#include "Message/SpeakerKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MessageFile;
class MessageFlowPlayer;
class MessageInfo;

// One text out of a message file, as the message manager hands it out.
// 0x10 bytes, as far as is known
class MessageInfo
{
public:
    MessageInfo() : mText(NULL), mFile(NULL), mSize(0), mIndex(-1) {}
    s32 copyText(sead::WBufferedSafeString* out); // 00583794

    const char16* mText; // 0
    MessageFile* mFile; // 4
    s32 mSize; // 8
    s32 mIndex; // C
};

// A flowchart whose messages are shown in the window that fits the speaker.
// 0x148 bytes, as far as is known
class MessageFlowPlayer : public FlowPlayer
{
public:
    SEAD_RTTI_OVERRIDE(MessageFlowPlayer, FlowPlayer);
    MessageFlowPlayer(); // 003A55A0
    virtual void start(const sead::SafeString& label); // 003A4C3C v10
    virtual bool isMessageDone(); // 003A5354 v18
    virtual s32 executeEvent(); // 003A4C94 v1C
    virtual void finish(); // 003A52EC v2C
    virtual void closeMessage(); // 0030BC80 v30
    virtual bool showMessage(); // 003A5400 v34
    virtual bool showSingleMessage(const sead::SafeString& fileName, const sead::SafeString& label); // 003A4C48 v48
    virtual void setMessageNumbers(); // 003A534C v4C
    void updateSpeakerKind(); // 003A4E00
    void getMessage(MessageInfo* out); // 0054B1A8
    bool setSpeakerKind(SpeakerKind kind); // 003A53B0

};

bool isTelepathySpeaker(SpeakerKind kind); // 0051BF18

extern s32 cActorId_NpcMedium;
extern s32 cActorId_NpcSahasrahla;
extern s32 cActorId_NpcFairyBig;
extern s32 cActorId_NpcFairyBigRupee;
