#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class DoorCheck;
struct S_TagDoorOpenCloseChecker_328;
class TagDoorOpenCloseChecker;

// 0x4 bytes, as far as is known
struct S_TagDoorOpenCloseChecker_328
{
    u8 unk0[0x4];
};

// Sets its flag when all doors linked to it have closed, or opened.
// 0x940 bytes
class TagDoorOpenCloseChecker : public ActorBase
{
public:
    TagDoorOpenCloseChecker(ActorParam* param) : ActorBase(param), mFreeDoor((DoorCheck*)mDoorBuffer), mDoorMemory((DoorCheck*)mDoorBuffer), mDoorMax(96), mWaitsForOpening(param->mArgs[0]), mHasDoors(false), mIsDone(false), mDoorNum(1) { for (s32 i = 0; i < 96; i++) *(void**)&mDoorBuffer[i * 16] = i < 95 ? &mDoorBuffer[(i + 1) * 16] : NULL; }
    SEAD_RTTI_OVERRIDE(TagDoorOpenCloseChecker, ActorBase);
    ~TagDoorOpenCloseChecker(); // 003AEEAC
    virtual void calc(); // 003AEE48 v1C
    void checkOpened(); // 003AEB00
    void checkClosed(); // 003AEBF8
    void findDoors(); // 003AECF0

    sead::ListImpl mDoors; // 320
    DoorCheck* mFreeDoor; // 32C
    DoorCheck* mDoorMemory; // 330
    s32 mDoorMax; // 334
    u8 mDoorBuffer[1536]; // 338
    u16 mWaitsForOpening; // 938
    bool mHasDoors; // 93A
    bool mIsDone; // 93B
    u8 mDoorNum; // 93C
    u8 unk93D[0x3];
};

extern s32 cActorId_MojDoorHolocaust;
extern s32 cActorId_MojDoorSwitch;
extern s32 cActorId_MojDoorSwitchGanon;
