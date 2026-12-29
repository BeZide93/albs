#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActionInfo;
class Actor;
class ActorParam;
class Event;
struct S_C_006D2174_478;
struct S_C_006D2174_75C;
struct S_C_006D2174_770;
struct S_C_006D2174_770_0;
struct S_C_006D2174_774;
struct S_C_006D2174_774_0;
class TalkActor;

// 0x4c bytes, as far as is known
struct S_C_006D2174_478
{
    u8 unk0[0x40];
    s32 unk40; // 40
    u8 unk44[0x4];
    s32 unk48; // 48
};

// 0x4c bytes, as far as is known
struct S_C_006D2174_770_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
};

// 0x18 bytes, as far as is known
struct S_C_006D2174_75C
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};

// 0x24 bytes, as far as is known
struct S_C_006D2174_774_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_C_006D2174_770
{
    S_C_006D2174_770_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006D2174_774
{
    S_C_006D2174_774_0* unk0; // 0
};

// Actor that the player can talk to or read; it takes part in its talk event through its talker.
// 0x788 bytes
class TalkActor : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(TalkActor, InteractActor);
    TalkActor(ActorParam* param, u8 action); // 001E6CEC
    ~TalkActor(); // 001E6D4C
    virtual void init(); // 001E692C v14
    virtual bool preCalc(); // 001E6A0C v18
    virtual void onEventCalc(Event* event); // 001E6AB4 v28
    virtual s32 getAction(ActionInfo* info); // 00530290 v4C
    virtual s32 startAction(ActionInfo* info); // 001E68F0 v50
    virtual bool updateTalkAction(s32 action); // 001E6908 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 001E6948 v58
    virtual bool playAnimByName(const sead::SafeString& name); // 001E6A60 v5C
    virtual s32 getTalkPosition(sead::Vector3f* out); // 005302AC v60
    virtual void onSpeakStart(); // 001E6CE8 v64
    virtual void onSpeakEnd(); // 001E6CA0 v68
    virtual void onTalkLeave(); // 001E6A54 v6C
    virtual void onTalkJoin(); // 001E6CBC v70
    virtual void onTalkEnd(); // 001E6A3C v74
    virtual void warpToRail(s32 rail, s32 isAtEnd); // 001E6910 v78
    virtual bool walkRailUntilEnd(); // 001E6A58 v7C
    virtual void startRailWalk(u8 rail, u8 isReversed); // 001E6AB0 v80
    virtual void vf84() {} // never called: not in the game, v84
    virtual s32 vf88() { return 0; } // never called: not in the game, v88
    virtual s32 setTalkTarget(Actor* target, s32 turnsBody); // 001E6A68 v8C
    bool startTalk(sead::SafeString* label); // 001E6A6C
    s32 deleteUnlessFlagged(); // 001E6AF8

    TalkEvent mTalkEvent; // 478
    ActorTalker mTalker; // 75C
    u16 mTalkCooldown; // 784
    u8 mAreaTalkAction; // 786
    u8 unk787[0x1];
};

inline TalkActor::~TalkActor()
{

}
