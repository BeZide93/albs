#pragma once

#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class BlockedDirection;
class BlockedDirections;
class ByamlHeader;
struct S_00323E88;
struct S_003241A4_;
struct S_003243A8_80;
struct S_003243A8_88;
struct S_0032473C;
struct S_0032473C_0;
class SpringAngle;

// 0x4 bytes, as far as is known
struct S_00323E88
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
class BlockedDirection
{
public:
    BlockedDirection() {} // 00323DEC

    bool mIsBlocked; // 0
    u8 unk1[0x3];
    sead::Vector3f mPosition; // 4
};

// Remembers in which of the eight directions a walking enemy got stuck, and finds a free one.
// 0x110 bytes, as far as is known
class BlockedDirections
{
public:
    BlockedDirections() : mPositions(mPositionBuffer), mPositionNumMax(10), mFirstPosition(0), mPositionNum(0), mRadius(0.0f), mSpeed(0.0f) {}
    void initialize(f32 radius, f32 speed); // 0032427C
    bool update(sead::Vector3f* position, sead::Vector3f* velocity); // 003243A8
    void getLastMove(sead::Vector3f* out); // 003242F8
    bool isBlocked(s32 direction, s32* blockedNum); // 00323DFC
    s32 chooseDirection(s32 direction, sead::Random* random); // 00324030
    void forgetFarDirections(sead::Vector3f* position, f32 radius); // 003241A4
    bool isBlocked4(s32 direction, s32* blockedNum); // 00323DF0
    s32 chooseDirection4(s32 direction, sead::Random* random); // 00323E88

    BlockedDirection mDirections[8]; // 0
    sead::Vector3f* mPositions; // 80
    s32 mPositionNumMax; // 84
    s32 mFirstPosition; // 88
    s32 mPositionNum; // 8C
    sead::Vector3f mPositionBuffer[10]; // 90
    f32 mRadius; // 108
    f32 mSpeed; // 10C
};

// 0xc bytes, as far as is known
struct S_003241A4_
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_003243A8_80
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0032473C_0
{
    S_0032473C_0* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0032473C
{
    S_0032473C_0* unk0; // 0
    S_0032473C_0 unk4; // 4
};

// An angle that swings to its target and past it.
// 0x8 bytes, as far as is known
class SpringAngle
{
public:
    void update(s32* target, f32 rate, f32 damping); // 00324610

    s32 mAngle; // 0
    s32 mVelocity; // 4
};

// 0x4 bytes, as far as is known
struct S_003243A8_88
{
    u8 unk0[0x4];
};

bool isValidByaml(ByamlHeader* header); // 0032465C
bool isValidByamlStringTable(u32* table); // 0032473C
