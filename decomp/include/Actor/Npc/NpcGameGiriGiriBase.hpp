#pragma once

#include "Actor/Npc/NpcGameGiriGiriStateBase.hpp"
#include "Minigame/GiriGiriEnd.hpp"
#include "Minigame/GiriGiriPhase.hpp"
#include "Minigame/GiriGiriTalker.hpp"
#include "Minigame/MiniGameCheckDelegate.hpp"
#include "Minigame/MiniGameEnd.hpp"
#include "Minigame/MiniGameEndDelegate.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Minigame/MiniGameStartDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;
class MiniGameMgr;
class NpcGameGiriGiriBase;
struct S_C_006E5278_9A0;
namespace sead { class Heap; }

// 0x2f8 bytes, as far as is known
class MiniGameMgr
{
public:
    void writeSaveData(void* dest); // 0010E3B0
    bool updateKokko(); // 00171670
    bool updateTower(); // 0017173C
    static s32 toCentiseconds(s32 frames); // 00171744
    void onKokkoStart(); // 001717B0
    void onTowerStart(); // 00171874
    void setRecord(s32 kind, s32 record); // 00171888
    void onRaceEnd(MiniGameEnd end); // 001718C8
    bool updateRS(); // 00171B2C
    void onRSStart(); // 00171B54
    bool isRaceRunning(); // 00171C14
    void onKokkoEnd(MiniGameEnd end); // 00171C1C
    void onTowerEnd(MiniGameEnd end); // 00171D64
    bool updateGiriGiri(); // 00171D88
    bool updateTreasure(); // 00171D90
    void onGiriGiriStart(); // 00171D98
    void onTreasureStart(); // 00171E48
    bool isKokkoRunning(); // 00171E4C
    bool isTowerRunning(); // 00171E54
    void cancel(); // 00171E74
    static void createInstance(sead::Heap* heap); // 00171E8C
    void resetScore(s32 ballNum); // 00171EF0
    void endByTimeUp(); // 00171F00
    void onRSEnd(MiniGameEnd end); // 00171F08
    void endByPlayerDown(); // 00172010
    void end(MiniGameEnd reason); // 00172018
    bool isRSRunning(); // 001720C0
    void endByFileSelect(); // 001720C8
    void onGiriGiriEnd(MiniGameEnd end); // 001720D0
    void onTreasureEnd(MiniGameEnd end); // 001721F4
    void finish(); // 00172210
    bool isGiriGiriRunning(); // 00172218
    bool isTreasureRunning(); // 00172220
    void startGame(MiniGameKind kind, s32 timeLimit, s32 timeLimitHigh); // 00172228
    void start(MiniGameKind kind, s32 timeLimit, s32 timeLimitHigh); // 0017222C
    void startRace(u8 level); // 001722A4
    void addRupees(s32 num); // 00172380
    void startGiriGiri(); // 001723A0
    void addScore(s32 score); // 0017244C
    void setRaceCleared(s32 level); // 0017247C
    void recordTower(s32 kind); // 00172498
    void startKokko(); // 0017254C
    static s32 toSeconds(s32 frames); // 001725AC
    void update(); // 001725D0
    void loadSaveData(void* data); // 001726E0
    bool updateRace(); // 00172704
    void onRaceStart(); // 00172778
    MiniGameMgr* construct(); // 00172828
    void reset(); // 00320D34
    static void clearSaveData(void* data); // 00320D48
    s32 getTime(); // 005237F8
    s32 getTimeLeft(); // 00523800
    s32 getTreasureItem(s32 index); // 005238E4
    f32 getProgress(); // 00523958
    s32 getGiriGiriSecondsOver(); // 00523AD0
    s32 getRecord(s32 kind); // 005236EC
    f32 getSeconds(); // 00523700
    f32 getSecondsLeft(); // 00523718
    bool hasRecord(s32 kind); // 00523774
    f32 getLastSeconds(); // 00523848
    s32 getRaceSecondsPart(); // 005237A8
    s32 getRaceCentisecondsPart(); // 00523894
    s32 getKokkoSecondsPart(); // 00523934
    s32 getKokkoCentisecondsPart(); // 00523C78
    s32 getKokkoRecordSecondsPart(); // 00523910
    s32 getKokkoRecordCentisecondsPart(); // 00523C08
    s32 getKokkoSecondsPartLeft(); // 00523860
    s32 getKokkoCentisecondsPartLeft(); // 00523B24
    s32 getGiriGiriSecondsPartLeft(); // 00523A64
    s32 getGiriGiriCentisecondsPartLeft(); // 00523CE8
    s32 getTowerRecordMinutesPart(s32 kind); // 005239DC
    s32 getTowerRecordSecondsPart(s32 kind); // 00523A1C
    s32 getTowerMinutesPart(); // 00523BA0
    s32 getTowerSecondsPart(); // 00523BD0
    f32 getRaceRecordSeconds(); // 005237CC
    bool isRaceCleared(s32 level); // 00523ABC
    void startTreasure(s8 boxNum, s8 treasureNum, sead::PtrArrayImpl* items); // 00172428
    s32 getGiriGiriTimeCentisecondsPart(); // 00523D88

    sead::IDisposer mDisposer; // 0
    s32 mRecords[9]; // 10
    u8 mRecordFlags; // 34
    u8 mClearedRaces; // 35
    u8 mRecordFlagsHigh; // 36
    u8 unk37[0x39];
    MiniGameKind mKind; // 70
    u8 unk71[0x3];
    MiniGameStartDelegate mStartDelegates[9]; // 74
    MiniGameCheckDelegate mRunningDelegates[9]; // 104
    MiniGameCheckDelegate mUpdateDelegates[9]; // 194
    MiniGameEndDelegate mEndDelegates[9]; // 224
    s32 mFlags; // 2B4
    sead::PtrArrayImpl* mTreasureItems; // 2B8
    u8 unk2BC[0x4];
    s32 mTimeLimit; // 2C0
    s32 mTimeLimitHigh; // 2C4
    s32 mTime; // 2C8
    s32 mScore; // 2CC
    s32 mBallNum; // 2D0
    u8 mLastEnd; // 2D4
    u8 unk2D5[0x3];
    s32 mLastTime; // 2D8
    s32 mLastTimeLeft; // 2DC
    bool mIsNewRecord; // 2E0
    s8 mTreasureBoxNum; // 2E1
    s8 mTreasureNumMax; // 2E2
    s8 mTreasureNum; // 2E3
    u8 mRaceLevel; // 2E4
    u8 unk2E5[0x1];
    u16 mRaceSeconds; // 2E6
    u16 mHardRaceSeconds; // 2E8
    bool mHasRungBell; // 2EA
    bool mIsRaceOver; // 2EB
    bool mHasStartedRace; // 2EC
    u8 unk2ED[0x1];
    GiriGiriEnd mGiriGiriResult; // 2EE
    u8 unk2EF[0x1];
    s32 mGiriGiriTime; // 2F0
    u8 mKokkoLevel; // 2F4
    u8 mKokkoTalk; // 2F5
    u8 unk2F6[0x2];
};

// 0x4 bytes, as far as is known
struct S_C_006E5278_9A0
{
    u8 unk0[0x4];
};

// Runs Rupee Rush in Hyrule and Lorule: collect rupees and come back as close to 30 seconds as possible.
// 0x9d4 bytes
class NpcGameGiriGiriBase : public NpcGameGiriGiriStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_Main = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcGameGiriGiriBase, NpcGameGiriGiriStateBase);
    NpcGameGiriGiriBase(ActorParam* param); // 00372A1C
    ~NpcGameGiriGiriBase(); // 00372EEC
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 00371D6C v24
    virtual void onEventCalc(Event* event); // 00372798 v28
    virtual bool isInRange(); // 00372964 v34
    virtual bool updateTalkAction(s32 action); // 00371DE4 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 003722B8 v58
    virtual void onTalkEnd(); // 0062AE10 v74
    virtual void updateNpc(); // 0037252C v90
    virtual void playAnim(u8 anim, s32 blendFrames); // 00372780 vAC
    void updateRecord(s32 rupeeNum); // 003725D4
    bool updateWait(bool looksAtPlayer); // 0062B014
    void enterWait(); // 0062B368
    void executeWait(); // 0062BB04
    void enterWalk(); // 0062B408
    void executeWalk(); // 0062BB14
    void enterEvent(); // 0062B590
    void executeEvent(); // 0062AC50
    void enterEventEnd(); // 0062B7A4
    void executeEventEnd(); // 0062B2B0
    void exitEventEnd(s32 next); // 0062B7A0
    void enterHide(); // 0062B31C
    void executeHide(); // 0062BB00
    void exitHide(s32 next); // 0062B2F4
    void enterMain(); // 003725B4
    void executeMain(); // 0037297C

    u8 mTalkPhase; // 988
    u8 mStageChangeStep; // 989
    u8 mStartTalkStep; // 98A
    u8 mTimeUpTalkStep; // 98B
    GiriGiriPhase mPhase; // 98C
    u8 unk98D[0x3];
    s32 mStartRupeeNum; // 990
    s32 mCollectedRupeeNum; // 994
    s32 mEntrance; // 998
    s32 mTalkAction; // 99C
    s32 mTalkActionTimer; // 9A0
    GiriGiriTalker mGameTalker; // 9A4
    bool mIsNewRecord; // 9D0
    u8 mBonusLevel; // 9D1
    bool mIsCounterShown; // 9D2
    u8 unk9D3[0x1];
};

extern s32 sGiriGiriTime;
extern s32 sGiriGiriUraTime;
