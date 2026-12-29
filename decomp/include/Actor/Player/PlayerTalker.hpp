#pragma once

#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerObject;
class PlayerTalker;
struct S_001DBF54;
struct S_0028F2F0_14;
struct S_003772FC_8;

// 0x8 bytes, as far as is known
struct S_001DBF54
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_0028F2F0_14
{
    u8 unk0[0x24];
    f32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_003772FC_8
{
    u8 unk0[0x4];
};

// 0x20 bytes
class PlayerTalker : public Talker
{
public:
    PlayerTalker(PlayerObject* player); // 0038F174
    virtual s32 playAnimByName(const sead::SafeString& name); // 0038F160 v08
    virtual void onSpeakStart(); // 0035D694 v0C
    virtual void onSpeakEnd(); // 0035D680 v10
    virtual void onLeave(); // 0035D668 v14
    virtual void onJoin(); // 0028F2D4 v18
    virtual void onTalkEnd(); // 0028FC24 v1C
    virtual void getPosition(sead::Vector3f* out); // 0055BA2C v20

    PlayerObject* mPlayer; // 1C
};

PlayerAnimId findPlayerAnim(const sead::SafeString& name); // 0028DFA4
bool isAngleBehind(s32 angle, s32 otherAngle); // 0028F344
