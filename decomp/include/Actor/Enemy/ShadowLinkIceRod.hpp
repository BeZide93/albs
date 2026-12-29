#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_00511220;
struct S_C_006E74DC_10;
class ShadowLinkIceRod;

// 0x4 bytes, as far as is known
struct S_C_006E74DC_10
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00511220
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The ice rod of the shadow Link. The icicles are those of an ObjIceRod.
// 0x40 bytes, as far as is known
class ShadowLinkIceRod : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkIceRod(EnemyShadowLink* owner); // 00398E6C
    virtual void update(); // 00398D7C v00
    virtual void loadModel(); // 00398A48 v04
    virtual void onTakeOut(); // 00398E3C v08
    virtual void updateModel(); // 00398CFC v0C
    virtual void use(s16 action); // 00398E54 v10
    virtual void onPutAway(); // 00398B98 v14
    virtual void setModelVisible(bool isVisible); // 00398D70 v18
    void enterWait(); // 00398D5C
    void executeWait(); // 00398E68
    void enterAttack(); // 00398D6C
    void executeAttack(); // 00398C40
    void exitAttack(s32 next); // 00398D68

    StateMachine<ShadowLinkIceRod> mStateMachine; // 10
    ActorModel* mModel; // 34
    s32 mIceRodId; // 38
    bool mIsWaiting; // 3C
    bool mHasIceRod; // 3D
    u8 unk3E[0x2];
};
