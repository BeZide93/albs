#pragma once

#include "Actor/Npc/NpcFortuneShopBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class LMS_Block;
class LMS_Message;
class NpcAnimEntry;
class NpcFortuneBase;

// A file of texts (.msbt) that Message Studio, Nintendo's tool for a game's texts, has made.
// 0x20 bytes, as far as is known
class LMS_Message
{
public:
    void* mData; // 0
    s32 mDataSize; // 4
    u8 mEncoding; // 8
    u8 unk9[0x1];
    u16 mBlockNum; // A
    LMS_Block* mBlocks; // C
    s32 mLabelBlock; // 10
    s32 mTextBlock; // 14
    s32 mAttributeBlock; // 18
    s32 mStyleBlock; // 1C
};

// The fortune tellers with their crystal ball: they sell the next hint for a dungeon or for the story.
// 0xa2c bytes
class NpcFortuneBase : public NpcFortuneShopBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_ShopBaseWait = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcFortuneBase, NpcFortuneShopBase);
    NpcFortuneBase(ActorParam* param); // 002830F8
    ~NpcFortuneBase(); // 00283528
    virtual void onEventCalc(Event* event); // 00282FA0 v28
    virtual bool updateTalkAction(s32 action); // 00282780 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00282B40 v58
    virtual void updateNpc(); // 00652624 v90
    s32 selectHint(s32 topic); // 00282C7C
    void initTopicFlags(); // 00282FC0
    bool updateWait(bool looksAtPlayer); // 0061EEF0
    void enterWait(); // 0061F244
    void executeWait(); // 0061F7EC
    void enterWalk(); // 0061F2E4
    void executeWalk(); // 0061F7FC
    void enterEvent(); // 0061F46C
    void executeEvent(); // 0061EB70
    void enterEventEnd(); // 0061F680
    void executeEventEnd(); // 0061F18C
    void exitEventEnd(s32 next); // 0061F67C
    void enterHide(); // 0061F1F8
    void executeHide(); // 0061F7E8
    void exitHide(s32 next); // 0061F1D0
    void executeShopBaseWait(); // 004C12FC

    s32 mTopicFlags[18]; // 9D8
    s32 mCrystalBallId; // A20
    s32 mHintMessage; // A24
    bool mIsTopicDone; // A28
    u8 unkA29[0x3];
};

bool LMS_GetLabelByTextIndex(LMS_Message* message, s32 index, const char* label); // 0011E9EC
void LMSi_MemCopy(const char* dst, const char* src, s32 size); // 0011F278

extern s32 cActorId_ObjCrystalBall;
extern sead::SafeString sHintGlassesItemName;
extern NpcAnimEntry sNpcFortuneGirlAnimTable[2];
