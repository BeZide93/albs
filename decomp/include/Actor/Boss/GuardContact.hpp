#pragma once

#include "Library/StringPrintOutput.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ContactInfo;
class GuardContact;
struct S_00207A14_D44;
struct S_00207A14_D44_14;
struct S_00208AA8_CC8;
struct S_00208AA8_CC8_20;
struct S_00208C50_994;
struct S_0020DE08_D3C;
struct S_0020DE08_D3C_20;
struct S_0020E970_;
struct S_0020ECD0;
struct S_0037E580_48;
struct S_0037E580_48_24;
struct S_00490EB0_;
struct S_00490EB0_0;
namespace sead { class PrintFormatter; }
namespace sead { class PrintOutput; }

// The deepest thing that an attack of an enemy ran into in a frame: the player's shield, mostly.
// 0xc bytes, as far as is known
class GuardContact
{
public:
    GuardContact(); // 0032493C
    bool set(ContactInfo* contact); // 003248BC
    bool add(ContactInfo* contact); // 003248F8
    bool accepts(ContactInfo* contact); // 0054D758

    s32 mActorId; // 0
    f32 mDepth; // 4
    s32 mIgnoredLayers; // 8
};

// 0x18 bytes, as far as is known
struct S_00207A14_D44
{
    u8 unk0[0x14];
    S_00207A14_D44_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_00207A14_D44_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x2c bytes, as far as is known
struct S_0020E970_
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x6];
    s32 unk28; // 28
};

// 0x28 bytes, as far as is known
struct S_0037E580_48
{
    u8 unk0[0x24];
    S_0037E580_48_24* unk24; // 24
};

// 0x10 bytes, as far as is known
struct S_0037E580_48_24
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00490EB0_
{
    s32 unk0; // 0
};

// 0x20 bytes, as far as is known
class sead::PrintFormatter
{
public:
    PrintFormatter(sead::BufferedSafeString* string); // 00498130
    bool proceedToFormatMark(const char* format); // 00490CD0
    void flush(); // 00490F34
    sead::PrintFormatter* print(const char* string); // 00490F84

    const char* mFormat; // 0
    sead::PrintOutput* mOutput; // 4
    s32 mPosition; // 8
    s32 mLength; // C
    bool mRepeatsMark; // 10
    u8 unk11[0x3];
    sead::StringPrintOutput mStringOutput; // 14
};

// 0xc bytes, as far as is known
struct S_00490EB0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x40 bytes, as far as is known
struct S_00208AA8_CC8
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_00208AA8_CC8_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_00208AA8_CC8_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_00208C50_994
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_0020DE08_D3C
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_0020DE08_D3C_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_0020DE08_D3C_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x2a0 bytes, as far as is known
struct S_0020ECD0
{
    u8 unk0[0x29c];
    s32 unk29C; // 29C
};

void printInt(s32* value, const char* format, sead::PrintOutput* output); // 00490EB0

extern s32 cActorId_ObjIceFloor;
extern f32* sEnemyDeguRockBaseScale;
extern s32 sEnemyDeguRockSwingMinSpeed;
extern s32 sEnemyDeguRockSwingMaxSpeed;
extern s32 sEnemyDeguRockSwingEndAngle;
extern sead::Vector3f sEnemyDeguRockNeckShadowScale;
