#pragma once

#include "Actor/Actor.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;

// Plays a sound when one of its two flags goes on, at the actor it is linked to.
// 0x538 bytes
class TagSwitchSoundPlayer : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(TagSwitchSoundPlayer, Actor);
    TagSwitchSoundPlayer(ActorParam* param); // 003922C0
    ~TagSwitchSoundPlayer(); // 0039243C
    virtual void calc(); // 00391F90 v1C
    virtual void postCalc(s32 result); // 00391CEC v20
    virtual sead::SafeString* getEventPlayerName(); // 0055BE10 v48
    void initialize(); // 00391F94
    void playSound(Actor* actor, s32 index); // 0039222C

    sead::FixedSafeString<32> mName; // 40C
    s32 mSoundActorId; // 438
    xlink::LocatorSLink mLocators[2]; // 43C
    s32 mSoundIds[2]; // 464
    SoundHandle mSoundHandles[2]; // 46C
    bool mHasFlag[2]; // 52C
    bool mIsDone[2]; // 52E
    bool mIsInitialized; // 530
    bool mIsContinuous; // 531
    bool mStopsFirst; // 532
    bool mPlaysAtStart; // 533
    bool mPlaysInAllRooms; // 534
    bool mIsInCurrentRoom; // 535
    u8 unk536[0x2];
};

extern u8 data_006F64F4[];
extern s32 data_00725B48;
