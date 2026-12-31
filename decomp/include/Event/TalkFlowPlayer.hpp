#pragma once

#include "Event/MessageFlowPlayer.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class TalkActor;
class Talker;

// The flowchart of a conversation: keeps a list of everybody who takes part, and lets them turn to one another.
// 0x15c bytes, as far as is known
class TalkFlowPlayer : public MessageFlowPlayer
{
public:
    SEAD_RTTI_OVERRIDE(TalkFlowPlayer, MessageFlowPlayer);
    TalkFlowPlayer(); // 0030E0A0
    ~TalkFlowPlayer(); // 0030E0F0
    virtual void start(const sead::SafeString& label); // 003A4C38 v10
    virtual void end(); // 0030C874 v14
    virtual bool isMessageDone(); // 003A5350 v18
    virtual s32 executeEvent(); // 0030D384 v1C
    virtual s32 evaluateBranch(); // 0030D8E4 v20
    virtual void beginNode(); // 0030DB7C v24
    virtual bool isAtEnd(); // 0054B3F0 v28
    virtual void finish(); // 0030D8B4 v2C
    virtual bool isActorInvolved(Actor* actor); // 0054B430 v40
    virtual void setMessageNumbers(); // 0030D960 v4C
    s32 getActorId(s32 id); // 0030B134
    TalkActor* findSceneActor(s32 id); // 0030C710
    bool setSpeaker(s32 id); // 0030D120
    void clearTalkTarget(s32 id); // 0030D510
    void setTalkTarget(s32 id, s32 targetId, s32 turnsBody); // 0030D6D0
    TalkActor* findTalkActor(s32 id); // 0030DAE0
    Talker* findTalker(s32 id); // 0030DC44
    void removeTalker(s32 id); // 0030DE28
    void clearTalkers(); // 0030DF20
    void addTalker(s32 id); // 0030DFA0
    s32 getParamPart(s32 index); // 0054B238
    s32 getParamByte(s32 index); // 0054B260
    void removeTalker(Talker* talker); // 0030DAA0
    void initTalkers(Talker* talker); // 0030DCCC

    sead::ListImpl mTalkers; // 148
    s32 mTalkersOffset; // 154
    bool mPlayerTurnsBody; // 158
    u8 unk159[0x3];
};
