#pragma once

#include "Actor/ActivateCondition.hpp"
#include "Actor/ActorBase.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActivateTarget;
class ActorParam;
struct S_TagActivateChecker_328;
struct S_TagActivateChecker_32C;
class TagActivateChecker;

// 0x4 bytes, as far as is known
struct S_TagActivateChecker_328
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_TagActivateChecker_32C
{
    S_TagActivateChecker_32C* unk0; // 0
    u16 unk4; // 4
    u8 unk6; // 6
    u8 unk7[0x1];
    sead::ListNode unk8; // 8
};

// Sets its own flag, or clears it, when the flags of the actors linked to it are on.
// 0x940 bytes
class TagActivateChecker : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(TagActivateChecker, ActorBase);
    TagActivateChecker(ActorParam* param); // 00367A18
    ~TagActivateChecker(); // 00367AD0
    virtual void calc(); // 003674CC v1C
    void update(); // 003674D0
    void checkInOrder(); // 0036772C
    void checkAll(); // 003677EC
    void findTargets(); // 003678E0

    sead::ListImpl mTargets; // 320
    ActivateTarget* mFreeTarget; // 32C
    ActivateTarget* mTargetMemory; // 330
    s32 mTargetMax; // 334
    u8 mTargetBuffer[1536]; // 338
    ActivateCondition mCondition; // 938
    s16 mDelay; // 93A
    bool mHasTargets; // 93C
    bool mIsFulfilled; // 93D
    bool mIsDone; // 93E
    u8 mNeededNum; // 93F
};

inline TagActivateChecker::~TagActivateChecker()
{

}
