#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActiveActorNode;
class ActorParam;
class PlayerMgr;
struct S_TagHolocaustChecker_328;
class TagHolocaustChecker;

// 0x4 bytes, as far as is known
struct S_TagHolocaustChecker_328
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
class ActiveActorNode
{
public:
    s32 mActorId; // 0
    sead::ListNode unk4; // 4
};

// Sets its flag when all enemies it is linked to are gone, or all but a few. In a battle room the music for the end plays first.
// 0x7c4 bytes
class TagHolocaustChecker : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(TagHolocaustChecker, ActorBase);
    TagHolocaustChecker(ActorParam* param); // 0037A860
    ~TagHolocaustChecker(); // 0037A92C
    virtual void calc(); // 0037A4D4 v1C
    void checkEnemies(); // 0037A4D8
    void listEnemies(); // 0037A634
    void setLinks(ActorParam* param); // 0037A730

    sead::ListImpl mEnemies; // 320
    ActiveActorNode* mFreeNode; // 32C
    ActiveActorNode* mNodes; // 330
    s32 mNodeNum; // 334
    u8 mNodeBuffer[1152]; // 338
    s16 mAllowedEnemyNum; // 7B8
    s16 mWaitFrames; // 7BA
    s32 mEndFrames; // 7BC
    bool mHasListedEnemies; // 7C0
    bool mSkipsBgmEnd; // 7C1
    bool mHasEndedBgm; // 7C2
    u8 unk7C3; // 7C3
};

extern PlayerMgr* sPlayerMgr;
inline TagHolocaustChecker::~TagHolocaustChecker()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2 && (u16)mArgs[2] == 0) sPlayerMgr2->setEscapeDisabled(false);
}
