#pragma once

#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class PlayerItems;
class PlayerObject;
class PlayerPart;
struct S_002D439C;
struct S_002D439C_;
struct S_002D439C_4;
struct S_002D43C8;

// 0x8 bytes, as far as is known
struct S_002D439C
{
    u8 unk0[0x4];
    S_002D439C_4* unk4; // 4
};

// 0xc bytes, as far as is known
struct S_002D439C_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x19 bytes, as far as is known
struct S_002D43C8
{
    u8 unk0[0x18];
    u8 unk18; // 18
};

// 0x168 bytes, as far as is known
struct S_002D439C_4
{
    u8 unk0[0x74];
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    u8 unk80[0xe4];
    s32 unk164; // 164
};

// A model that belongs to the player and is only shown at times, such as a thing in Link's hand.
// 0x1c bytes
class PlayerPart
{
public:
    SEAD_RTTI_BASE(PlayerPart);
    PlayerPart(PlayerItems* items); // 002D43C8
    virtual void loadModel(); // 002D4388 v08
    virtual void clearModel(); // 002D4390 v0C
    virtual void calc(PlayerObject* player); // 002D438C v10
    virtual void setColor(s32 kind, void* color); // 002D429C v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual void restoreColor(s32 kind); // 002D433C v1C
    void saveColors(); // 002D42E8
    void setModelScale(sead::Vector3f* scale); // 002D439C
    void setVisible(bool isVisible); // 002D4188
    void setGroundMaterial(s32 material, s32 kind); // 002D41B0
    void setLightSet(s32 lightSet); // 002D4194
    sead::Vector3f* getModelScale(); // 00546488
    void setDrawnOverDarkness(bool isOn); // 002D41D4
    void setGlowEnabled(bool isEnabled); // 002D4210

    ActorModel* mModel; // 4
    PlayerItems* mItems; // 8
    u32 mSavedColors[3]; // C
    bool mIsShown; // 18
    u8 unk19[0x3];
};
