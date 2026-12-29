#pragma once

#include "Actor/Actor.hpp"
#include "Actor/TagSoundPlayerKind.hpp"
#include "Actor/TagSoundPlayerSound.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
struct S_001DF6DC_84;
struct S_001DFFC4_84;
struct S_0029A4F4;
struct S_TagSoundPlayer_444;
struct S_TagSoundPlayer_4BC;
class TagSoundPlayer;
class TagSoundPlayerNode;

// 0x4 bytes, as far as is known
struct S_001DF6DC_84
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001DFFC4_84
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_TagSoundPlayer_444
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_TagSoundPlayer_4BC
{
    u8 unk0[0x4];
};

// While it is free, mValue holds the next free node.
// 0xc bytes, as far as is known
class TagSoundPlayerNode
{
public:
    s32 mValue; // 0
    sead::ListNode mListNode; // 4
};

// 0x2e bytes, as far as is known
struct S_0029A4F4
{
    u8 unk0[0x28];
    s16 unk28; // 28
    u16 unk2A; // 2A
    u16 unk2C; // 2C
};

// Plays the sounds of things that move on rails: for starting, moving, stopping and resting.
// 0x770 bytes
class TagSoundPlayer : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(TagSoundPlayer, Actor);
    TagSoundPlayer(ActorParam* param); // 0029A4F4
    ~TagSoundPlayer(); // 0029A73C
    virtual void calc(); // 0029A038 v1C
    virtual void postCalc(s32 result); // 002999EC v20
    virtual sead::SafeString* getEventPlayerName(); // 00540E78 v48
    void updateMoverSounds(s32 room); // 00299C04
    void initialize(); // 0029A03C
    void playMoverSound(Actor* actor, TagSoundPlayerSound sound); // 0029A460

    sead::FixedSafeString<32> mName; // 40C
    TagSoundPlayerKind mKind; // 438
    u8 unk439[0x3];
    sead::ListImpl mMoverIds; // 43C
    TagSoundPlayerNode* mFreeMoverNode; // 448
    TagSoundPlayerNode* mMoverNodes; // 44C
    s32 mMoverNodeMax; // 450
    u8 mMoverNodeBuffer[96]; // 454
    sead::ListImpl mLinkedRooms; // 4B4
    TagSoundPlayerNode* mFreeRoomNode; // 4C0
    TagSoundPlayerNode* mRoomNodes; // 4C4
    s32 mRoomNodeMax; // 4C8
    u8 mRoomNodeBuffer[48]; // 4CC
    u32 mStartedMovers; // 4FC
    u32 mRestingMovers; // 500
    u32 mMovingMovers; // 504
    u32 mStoppedMovers; // 508
    xlink::LocatorSLink mLocators[5]; // 50C
    s32 mSoundIds[5]; // 570
    SoundHandle mSoundHandles[5]; // 584
    s32 mRailTurnCondition; // 764
    bool mIsInitialized; // 768
    bool mPlaysHere; // 769
    bool mPlaysInAllRooms; // 76A
    bool mIsInLinkedRoom; // 76B
    bool mCanPlay; // 76C
    bool mIsPauseWanted; // 76D
    u8 unk76E[0x2];
};
