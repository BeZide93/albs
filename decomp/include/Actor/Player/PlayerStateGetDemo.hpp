#pragma once

#include "Actor/Item/GetItem.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GetItemModel;
class PlayerObject;
class PlayerStateArg;
class PlayerStateChange;
class PlayerStateGetDemo;
struct S_0028F218;
struct S_00363750_30;
struct S_C_006DA464_70;
struct S_C_006DA464_70_0;

// 0x4 bytes, as far as is known
struct S_C_006DA464_70
{
    S_C_006DA464_70_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_006DA464_70_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xe8 bytes, as far as is known
struct S_00363750_30
{
    u8 unk0[0xb0];
    sead::Vector3f unkB0; // B0
    u8 unkBC[0x28];
    s32 unkE4; // E4
};

// The player gets an item: turns to the camera, holds it up and waits until its message is read.
// 0x94 bytes, as far as is known
class PlayerStateGetDemo : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateGetDemo, PlayerState);
    PlayerStateGetDemo(PlayerStateArg* arg); // 0028F108
    ~PlayerStateGetDemo(); // 0028F15C
    virtual void enter(PlayerStateChange* change); // 0028E480 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0028ED74 v14
    void startAnim(bool playsSound); // 0028EC10
    bool isSwimming(); // 0053EFC4

    u8 unk64[0xc];
    GetItemModel* mItemModel; // 70
    GetItem mItem; // 74
    s32 mGiverId; // 78
    bool mIsMessageClosed; // 7C
    bool mIsRental; // 7D
    u8 unk7E[0x2];
    s16 mPrevState; // 80
    u8 unk82[0x2];
    S_0028F218* unk84; // 84
    s32 mStartAngle; // 88
    const char* mFanfareName; // 8C
    s32 mAngleToCamera; // 90
};

bool isItemScreenItem(GetItem item); // 003446B4
bool giveItem(GetItem item, PlayerObject* player); // 00344834
