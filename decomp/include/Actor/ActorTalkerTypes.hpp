#pragma once

#include "Actor/TalkerTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class TalkActor;

// Talker for an actor other than the player; its numbers can be shown in the message.
// 0x28 bytes, as far as is known
class ActorTalker : public Talker
{
public:
    ActorTalker(Actor* actor); // 0036D6F4
    virtual bool updateAction(s32 action); // 0036D51C v00
    virtual s32 checkBranch(s32 a1, s32 a2, s32 branch); // 0036D558 v04
    virtual s32 playAnimByName(const sead::SafeString& name); // 0036D610 v08
    virtual void onSpeakStart(); // 0036D6BC v0C
    virtual void onSpeakEnd(); // 0036D64C v10
    virtual void onLeave(); // 0036D5D8 v14
    virtual void onJoin(); // 0036D684 v18
    virtual void onTalkEnd(); // 0036D5A0 v1C
    virtual void getPosition(sead::Vector3f* out); // 00557AD8 v20
    virtual s32 getNumber0(); // 00557AD0 v28
    virtual s32 getNumber1(); // 00557BA4 v2C
    virtual s32 getNumber2(); // 00557BAC v30
    TalkActor* getTalkActor(); // 00557B10

    s32 mNumber0; // 1C
    s32 mNumber1; // 20
    s32 mNumber2; // 24
};
