#pragma once

#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class Collider;
class CollisionShape;
class ContactDelegate;
class HitAttr;
struct S_004EDD4C;
struct S_004EDD4C_1C;
struct S_004EDD4C_4;
struct S_004EDD4C_8;
struct S_004EDEFC;
struct S_004EDEFC_;
struct S_C_006ED898_5C;

// 0x24 bytes, as far as is known
struct S_004EDD4C
{
    u8 unk0[0x4];
    S_004EDD4C_4* unk4; // 4
    S_004EDD4C_8* unk8; // 8
    s32 unkC; // C
    u8 unk10[0x8];
    HitAttr* unk18; // 18
    S_004EDD4C_1C* unk1C; // 1C
    u8 unk20; // 20
    u8 unk21[0x3];
};

// 0x34 bytes, as far as is known
struct S_004EDEFC
{
    s32 unk0; // 0
    sead::Matrix34f unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_004EDEFC_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
};

// 0x4c bytes, as far as is known
struct S_004EDD4C_1C
{
    u8 unk0[0x34];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
};

// 0x4 bytes, as far as is known
struct S_004EDD4C_8
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004EDD4C_4
{
    s32* unk0; // 0
};

// A shape that an actor registers with the collision manager for a frame, so that others can hit it.
// 0x64 bytes
class Collider : public sead::IDisposer
{
public:
    Collider(); // 004EE484
    ~Collider(); // 004EE540
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10(s32 a1, S_004EDD4C* a2); // 004EDD4C v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18(S_004EDEFC* a1, S_004EDD4C* a2); // 004EDEDC v18
    s32 func_004EDEFC(S_004EDEFC_* a1, S_004EDEFC* a2, S_004EDD4C* a3); // 004EDEFC
    s32 func_00589DFC(S_004EDD4C* a1); // 00589DFC
    void setOwner(s32* actorId); // 004EDEA0

    CollisionShape* mShape; // 10
    s32 mOwnerId; // 14
    s16 mRoom; // 18
    u8 unk1A[0x2];
    ContactDelegate* mContactDelegate; // 1C
    ColliderAttr mAttr; // 20
    s32 mUserData; // 38
    f32 unk3C; // 3C
    sead::ListNode mListNode; // 40
    Collider* mListObject; // 48
    sead::ListImpl* mList; // 4C
    sead::ListNode unk50; // 50
    Collider* unk58; // 58
    S_C_006ED898_5C* unk5C; // 5C
    u8 unk60; // 60
    bool mIsEnabled; // 61
    u8 unk62[0x2];
};
