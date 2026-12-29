#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E606C_10;
class ShadowLinkBow;

// 0x4 bytes, as far as is known
struct S_C_006E606C_10
{
    u8 unk0[0x4];
};

// The bow of the shadow Link, which shoots three arrows from level 2 on.
// 0x40 bytes, as far as is known
class ShadowLinkBow : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkBow(EnemyShadowLink* owner); // 00382EE0
    virtual void update(); // 00382E3C v00
    virtual void loadModel(); // 00382A00 v04
    virtual void onTakeOut(); // 00382EB4 v08
    virtual void updateModel(); // 00382BC0 v0C
    virtual void use(s16 action); // 00382EC8 v10
    virtual void onPutAway(); // 00382B84 v14
    virtual void setModelVisible(bool isVisible); // 00382E10 v18
    void enterWait(); // 00382B9C
    void updateBow(); // 00382C20
    void executeWait(); // 00382EDC
    void enterAttack(); // 00382BB4
    void executeAttack(); // 00382B98
    void exitAttack(s32 next); // 00382BB0

    StateMachine<ShadowLinkBow> mStateMachine; // 10
    ActorModel* mBowModel; // 34
    ActorModel* mArrowModel; // 38
    bool mIsShooting; // 3C
    bool mHasArrow; // 3D
    u8 unk3E[0x2];
};
