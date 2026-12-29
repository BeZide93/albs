#pragma once

#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class EnemyShadowLink;

// Shadow Link's boomerang; the nice one is thrown three times before the first is back.
// 0x4c bytes, as far as is known
class ShadowLinkBoomerang : public ShadowLinkWeapon
{
public:
    enum State {
        cState_Wait = 0,
        cState_Attack = 1,
    };

    ShadowLinkBoomerang(EnemyShadowLink* owner); // 003AF6EC
    virtual void update(); // 003AF648 v00
    virtual void loadModel(); // 003AF248 v04
    virtual void onTakeOut(); // 003AF6C0 v08
    virtual void updateModel(); // 003AF43C v0C
    virtual void use(s16 action); // 003AF6D4 v10
    virtual void onPutAway(); // 003AF35C v14
    virtual void setModelVisible(bool isVisible); // 003AF63C v18
    void enterWait(); // 003AF374
    void updateHand(); // 003AF488
    void executeWait(); // 003AF6E8
    void enterAttack(); // 003AF430
    void executeAttack(); // 003AF370
    void exitAttack(s32 next); // 003AF42C
    bool canThrow(); // 003AF388

    StateMachine<ShadowLinkBoomerang> mStateMachine; // 10
    ActorModel* mModel; // 34
    bool mIsThrowWanted; // 38
    bool mIsInHand; // 39
    u8 unk3A[0x2];
    s32* mThrownIds; // 3C
    s32 mThrownNumMax; // 40
    s32 mFirstThrown; // 44
    s32 mThrownNum; // 48
};
