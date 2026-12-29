#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassYukaByunState.hpp"
#include "Actor/Object/MassYukaByunUnitDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class HitAttr;
class HitInfo;
class MapRoom;
class MassYukaByun;
class MassYukaByunUnit;
class PrintfState;
struct S_C_006DE888_620;
struct S_C_006DE888_628;
struct S_C_006DE888_62C;
class Shadow;

// 0x4000 bytes, as far as is known
struct S_C_006DE888_620
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x3ff8];
};

// 0x4 bytes, as far as is known
struct S_C_006DE888_62C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DE888_628
{
    u8 unk0[0x4];
};

// One of the flying tiles.
// 0xcc bytes, as far as is known
class MassYukaByunUnit
{
public:
    MassYukaByunUnit(); // 00301834
    bool onAttackContact(ContactInfo* contact); // 00301824
    bool onHit(ContactInfo* contact); // 0034C8E4

    MassYukaByunState mState; // 0
    u8 unk1[0x3];
    s32 mAngle; // 4
    s16 mTimer; // 8
    u8 mIndex; // A
    bool mHasTouched; // B
    f32 mScale; // C
    ActorModel* mModel; // 10
    Shadow* mShadow; // 14
    CollisionShape* mShape; // 18
    HitInfo* mHit; // 1C
    HitAttr* mHitAttr; // 20
    sead::Vector3f mPosition; // 24
    sead::Vector3f mPrevPosition; // 30
    sead::Vector3f mVelocity; // 3C
    Collider mCollider; // 48
    MassYukaByunUnitDelegate mHitDelegate; // AC
    MassYukaByunUnitDelegate mAttackDelegate; // BC
};

// Floor tiles that rise one after the other, spin and fly at the player.
// 0x640 bytes
class MassYukaByun : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassYukaByun, MassBase);
    MassYukaByun(ActorParam* param); // 00301944
    ~MassYukaByun(); // 003019D0
    virtual void init(); // 00300CC8 v14
    virtual void calc(); // 003018BC v1C
    virtual sead::SafeString getMaterialAnimName(); // 00549C3C v6C
    void updateUnit(MassYukaByunUnit* unit); // 00300E80
    void updateUnitModel(MassYukaByunUnit* unit); // 003010D0
    void createUnits(); // 003011EC
    void flyUnit(MassYukaByunUnit* unit); // 0030153C
    void breakUnit(MassYukaByunUnit* unit); // 00301778

    sead::Buffer<MassYukaByunUnit> mUnits; // 61C
    f32 mUnitRadius; // 624
    s32 mBrokenNum; // 628
    MapRoom* mMapRoom; // 62C
    Animator* mAnimators[4]; // 630
};

inline MassYukaByun::~MassYukaByun()
{

}

u8** __rt_ctype_table(); // 00300E2C
s32* __aeabi_errno_addr(); // 003010C4
s32 _printf_input_wchar(PrintfState* state); // 00300E40
s32 _printf_wchar_common(const char16* format, void* out, va_list args, const void* put); // 00300E4A
void _snputwc(s32 character, char16** out); // 00300E70
s32 _mbrtowc(char16* character, u8 byte, s32* state); // 00301084

extern s32 sMassYukaByunTurnSpeed;
