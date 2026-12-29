#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/AreaEventTalkActorDelegate.hpp"
#include "Event/AreaEventTalkEndDelegate.hpp"
#include "Event/AreaEventTalkSoundDelegate.hpp"
#include "Event/TalkEventTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorBase;
class ActorParam;
class AreaEventTalk;
class CollisionShape;
class Event;
struct S_AreaEventTalk_788;
class SoundMgr;

// 0x4 bytes, as far as is known
struct S_AreaEventTalk_788
{
    u8 unk0[0x4];
};

// Starts a talk when the player walks into its area, once its first flag is on and as long as its second one is off.
// 0xaf0 bytes
class AreaEventTalk : public TalkActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Start = 1,
        cState_Event = 2,
        cState_End = 3,
    };

    SEAD_RTTI_OVERRIDE(AreaEventTalk, TalkActor);
    AreaEventTalk(ActorParam* param); // 001E70EC
    ~AreaEventTalk(); // 001E76EC
    virtual void calc(); // 001E6F84 v1C
    virtual void onEventCalc(Event* event); // 001E6E60 v28
    virtual sead::SafeString* getEventPlayerName(); // 0053042C v48
    virtual s32 getAction(ActionInfo* info); // 00530424 v4C
    bool isLinkedActor(ActorBase* actor); // 001E6EC8
    void onAreaTalkEnd(); // 001E6F44
    s32 applySoundArg(); // 001E7000
    void executeWait(); // 001E704C
    void executeStart(); // 001E6E24
    void executeEvent(); // 001E6DA4
    void executeEnd(); // 001E6FFC

    StateMachine<AreaEventTalk> mStateMachine; // 788
    CollisionShape* mShape; // 7AC
    AreaEventTalkSoundDelegate mSoundDelegate; // 7B0
    AreaEventTalkActorDelegate mActorDelegate; // 7C0
    AreaEventTalkEndDelegate mEndDelegate; // 7D0
    TalkEvent mAreaTalkEvent; // 7E0
    ActorTalker mAreaTalker; // AC4
    bool mIsTalkWanted; // AEC
    u8 unkAED[0x3];
};

inline AreaEventTalk::~AreaEventTalk()
{

}

void func_004EB514(SoundMgr* a0, s32 a1); // 004EB514
