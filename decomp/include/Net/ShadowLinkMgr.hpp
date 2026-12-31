#pragma once

#include "Actor/AreaLoad.hpp"
#include "Math/Vector.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkPractice.hpp"
#include "Net/ShadowLinkRegisterState.hpp"
#include "Types.hpp"

class CrossIcons;
class CrossMgr;
class EnemyShadowLink;
class RoomRingBuffer;
class ShadowLinkBattle;
class ShadowLinkListSaveData;
class ShadowLinkPacket;
class ShadowLinkProgressSaveData;
namespace sead { class Heap; }

// The shadow Links met over StreetPass and the battle against one of them.
// 0x5b4 bytes, as far as is known
class ShadowLinkMgr : public ShadowLinkList
{
public:
    ShadowLinkMgr(); // 004C78E4
    virtual void load(ShadowLinkListSaveData* data); // 004C6A08 v00
    virtual void finalize(); // 004C7A50 v04
    void prepareStage(); // 004C65B8
    void startStage(); // 004C6838
    void exitStage(); // 004C77C8
    void update(); // 004C6DD0
    EnemyShadowLink* getShadowLink(); // 005845D8
    bool requestReturn(s32 a1); // 004C6C2C
    bool fillBottle(s32 actorId, ShadowLinkItem item); // 004C6940
    void setMedalCondition(s32 medal); // 004C6654
    void addPlayerDamage(s32 damage); // 004C69DC
    void addShadowLinkDamage(s32 damage); // 004C6B40
    void startFight(s32 shadowLinkId); // 004C6A64
    void onShadowLinkDead(); // 004C6B2C
    s32 getBattleReward(); // 005844EC
    s32 getPlayerDamage(); // 005844FC
    void requestReceive(); // 004C6760
    bool registerOwn(ShadowLinkPacket* packet, s32 saveEntrance); // 004C684C
    bool changeToBattle(bool isPractice, s32 room, sead::Vector3f* returnPosition, s32 returnAngle); // 004C6C64
    void setOpponentByIndex(s32 index); // 004C6D4C
    void setOpponent(s32 room); // 004C6D68
    bool startPractice(sead::Vector3f* returnPosition, s32 returnAngle); // 004C6D7C
    bool startBattle(sead::Vector3f* returnPosition, s32 returnAngle); // 004C6D98
    void save(ShadowLinkListSaveData* out); // 0058450C
    s32 getAppleNum(); // 00584368
    ShadowLinkPacket* getOwnPacket(); // 00584428
    s32 getMedalNum(); // 00584438
    s32 getReceivableNum(); // 00584564
    void getFreeRooms(RoomRingBuffer* out); // 005845EC
    bool isRegistered(); // 00521608
    bool func_005844C4(); // 005844C4
    void loadProgress(ShadowLinkProgressSaveData* data); // 004C6A78
    void saveProgress(ShadowLinkProgressSaveData* out); // 00584740
    static void createInstance(sead::Heap* heap); // 004C6668
    void startReceiveTimer(); // 004C76D4
    const char16* getOpponentPlayerName(); // 005847EC
    const char16* getOpponentUserName(); // 005847C0
    s32 getOpponentMedalNum(); // 005847DC
    void checkAppleTreeSeen(sead::Vector3f* position); // 004C66D8
    static bool hasAppleTree(); // 00584488
    void removeOpponent(); // 004C6B5C
    void useItem(ShadowLinkItem item); // 004C6C50
    s32 getShadowLinkDamage(); // 00584788
    s32 getOpponentLife(); // 00584798

    u32 mDisposer[4]; // 504
    CrossIcons* mIcons; // 514
    CrossMgr* mCrossMgr; // 518
    ShadowLinkEntry* mOpponent; // 51C
    StageLocation mReturnLocation; // 520
    ShadowLinkEntry mPracticeEntry; // 52C
    u32 mMedals[2]; // 56C
    s32 mWinNum; // 574
    s32 mWinStreak; // 578
    s32 mReceivedNum; // 57C
    s32 mMadeUpNum; // 580
    s32 mNewNum; // 584
    u32 mVisitedRooms[4]; // 588
    s32 mPlayTime; // 598
    bool mIsLoading; // 59C
    bool mNeedsLoad; // 59D
    bool mIsReceiving; // 59E
    bool mNeedsReceive; // 59F
    bool mNeedsSave; // 5A0
    u8 unk5A1[0x1];
    u16 mReceiveTimer; // 5A2
    ShadowLinkRegisterState mRegisterState; // 5A4
    u8 unk5A5[0x3];
    s32 mSaveEntrance; // 5A8
    ShadowLinkPractice mPractice; // 5AC
    u8 unk5AD[0x3];
    ShadowLinkBattle* mBattle; // 5B0
};
