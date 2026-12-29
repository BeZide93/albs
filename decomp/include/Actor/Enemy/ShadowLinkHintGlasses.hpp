#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;
struct S_C_006E9FCC_10;
class ShadowLinkHintGlasses;

// 0x4 bytes, as far as is known
struct S_C_006E9FCC_10
{
    u8 unk0[0x4];
};

// 0x3c bytes, as far as is known
class ShadowLinkHintGlasses : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
    };

    ShadowLinkHintGlasses(EnemyShadowLink* owner); // 003BCE6C
    virtual void update(); // 003BCD80 v00
    virtual void loadModel(); // 003BCBA4 v04
    virtual void onTakeOut(); // 003BCE20 v08
    virtual void updateModel(); // 003BCCEC v0C
    virtual void use(s16 action); // 003BCE34 v10
    virtual void onPutAway(); // 003BCCE8 v14
    virtual void setModelVisible(bool isVisible); // 003BCD74 v18
    void enterWait(); // 003BCD70
    void executeWait(); // 003BCE68

    StateMachine<ShadowLinkHintGlasses> mStateMachine; // 10
    ActorModel* mModel; // 34
    s16 mTimer; // 38
    bool mIsUsed; // 3A
    u8 unk3B[0x1];
};
