#pragma once

#include "Event/EventReceiver.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkBattleState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class EnemyShadowLink;
class ShadowLinkMedals;
class ShadowLinkMgr;
class ShadowLinkResultEvent;

// The battle against a shadow Link met over StreetPass: three minutes, the winner by hearts lost if time runs out.
// 0x84 bytes
class ShadowLinkBattle : public sead::IDisposer
{
public:
    ShadowLinkBattle(ShadowLinkMgr* mgr, u32* medals, s32 winNum, s32 winStreak, s32 reward); // 002E26E8
    ~ShadowLinkBattle(); // 002E284C
    void changeState(ShadowLinkBattleState state); // 002E1CA4
    void onEventCalc(); // 002E20A0
    void startStage(); // 0032FD98
    void storeState(u32* medals, s32* winNum, s32* winStreak); // 00554EA8
    void setMedalCondition(s32 medal); // 002E2074
    s32 judgeTimeUp(); // 002E213C
    void startFight(s32 shadowLinkId); // 002E2188
    void onShadowLinkDead(); // 002E21A4
    void refreshShadowLinkItems(); // 002E21C0
    void update(); // 002E21DC
    EnemyShadowLink* getShadowLink(); // 005486C4
    s32 getShadowLinkLife(); // 0054875C

    s32 mReward; // 10
    ShadowLinkBattleState mState; // 14
    u8 unk15[0x3];
    s32 mStateFrame; // 18
    s32 mTimeLeft; // 1C
    bool mNeedsBgm; // 20
    bool mNeedsResultEvent; // 21
    bool mIsFinished; // 22
    bool mIsPlayerDead; // 23
    bool mIsShadowLinkDead; // 24
    bool mIsTimeUp; // 25
    u8 unk26[0x2];
    sead::Vector3f mStartPosition; // 28
    s32 mPlayerDamage; // 34
    s32 mShadowLinkDamage; // 38
    EventReceiver mEventReceiver; // 3C
    s32 mShadowLinkId; // 78
    ShadowLinkMedals* mMedals; // 7C
    ShadowLinkResultEvent* mResultEvent; // 80
};
