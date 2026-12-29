#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
struct S_C_006E3FAC_0;
class TalkFlowPlayer;
class Talker;

// 0x1c bytes, as far as is known
struct S_C_006E3FAC_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// One who takes part in a talk event.
// 0x1c bytes
class Talker
{
public:
    Talker(Actor* actor); // 0035D69C
    ~Talker(); // 0035D6D0
    virtual bool updateAction(s32 action); // 0035D64C v00
    virtual s32 checkBranch(s32 a1, s32 a2, s32 branch); // 0035D654 v04
    virtual s32 playAnimByName(const sead::SafeString& name); // 0035D678 v08
    virtual void onSpeakStart(); // 0035D698 v0C
    virtual void onSpeakEnd(); // 0035D684 v10
    virtual void onLeave(); // 0035D66C v14
    virtual void onJoin(); // 0035D688 v18
    virtual void onTalkEnd(); // 0035D65C v1C
    virtual void getPosition(sead::Vector3f* out); // 00555FB0 v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 getNumber0(); // 00555FA0 v28
    virtual s32 getNumber1(); // 00556050 v2C
    virtual s32 getNumber2(); // 00556058 v30
    virtual const char* getStringFile(); // 00555F98 v34
    virtual const char* getStringLabel(); // 00555FA8 v38
    Actor* getActor(); // 00556068

    sead::ListNode mListNode; // 4
    s32 mActorId; // C
    bool mTurnsBody; // 10
    u8 unk11[0x3];
    TalkFlowPlayer* mFlowPlayer; // 14
    Talker* mTalkTarget; // 18
};
