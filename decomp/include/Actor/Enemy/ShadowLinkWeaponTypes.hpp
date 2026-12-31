#pragma once

#include "Actor/ActorHeap.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E8B70_0;
class ShadowLinkWeapon;

// 0x1c bytes, as far as is known
struct S_C_006E8B70_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// A weapon or an item that Shadow Link can hold.
// 0x10 bytes, as far as is known
class ShadowLinkWeapon
{
public:
    ShadowLinkWeapon(EnemyShadowLink* a1); // 003ABA3C
    virtual void update(); // 003ABA30 v00
    virtual void loadModel() {} // never called: not in the game, v04
    virtual void onTakeOut(); // 003ABA34 v08
    virtual void updateModel(); // 003AB8D8 v0C
    virtual void use(s16 action); // 003ABA38 v10
    virtual void onPutAway(); // 003AB8D4 v14
    virtual void setModelVisible(bool isVisible) {} // never called: not in the game, v18
    virtual bool canUse(); // 0055ECB8 v1C
    void copyColors(ActorModel* model); // 003AB8DC
    void copyVisibility(ActorModel* model); // 003AB994
    void setModelLighting(ActorModel* model, s32 isOn); // 003AB9D8

    EnemyShadowLink* mOwner; // 4
    ActorHeap unk8; // 8
    s8 mLevel; // C
    bool mIsVisible; // D
    u8 unkE[0x2];
};
