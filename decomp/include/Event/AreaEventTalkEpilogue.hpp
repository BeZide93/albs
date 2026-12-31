#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Event/AreaEventTalkEpilogueBranchDelegate.hpp"
#include "Event/AreaEventTalkEpilogueEventDelegate.hpp"
#include "Math/Vector.hpp"
#include "Scene/ColorFade.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class AreaEventTalkEpilogue;
class Event;
struct S_0039433C;

// 0x2a0 bytes, as far as is known
struct S_0039433C
{
    u8 unk0[0x29c];
    s32 unk29C; // 29C
};

// The player puts the Master Sword back into its pedestal while the camera moves along a rail; then the end of the epilogue is shown and the play record follows.
// 0xbbc bytes
class AreaEventTalkEpilogue : public AreaEventTalk
{
public:
    SEAD_RTTI_OVERRIDE(AreaEventTalkEpilogue, AreaEventTalk);
    AreaEventTalkEpilogue(ActorParam* param); // 0039433C
    ~AreaEventTalkEpilogue(); // 00394674
    virtual void init(); // 00393844 v14
    virtual void calc(); // 001E6F80 v1C
    virtual void onEventCalc(Event* event); // 003939F8 v28
    virtual sead::SafeString* getEventPlayerName(); // 0055C21C v48
    virtual s32 vf90() { return 0; } // never called: not in the game, v90
    bool updateSwordReplace(); // 00393850
    s32 checkBranch(s32 branchNum, s32 branch); // 003939F0
    bool handleEvent(s32 event); // 00393BE0
    bool handleEventAlone(s32 event); // 00393BF8
    bool handleEventWithNpcs(s32 event); // 00393D7C
    static void prepareNpcs(); // 00394234

    AreaEventTalkEpilogueBranchDelegate mBranchDelegate; // AF0
    AreaEventTalkEpilogueEventDelegate mEventDelegate; // B00
    CameraRequest mCameraRequest; // B10
    sead::Vector3f mCameraStart; // B18
    sead::Vector3f mCameraEnd; // B24
    sead::Vector3f mCameraTarget; // B30
    u8 mSwordStep; // B3C
    u8 unkB3D[0x3];
    s32 mSwordPlacementId; // B40
    s32 mSavedSwordLevel; // B44
    s32 mSavedShieldLevel; // B48
    s32 mSavedClothesLevel; // B4C
    Timer mCameraTimer; // B50
    Timer mSwordTimer; // B5C
    Timer mWaitTimer; // B68
    Timer unkB74; // B74
    ColorFade mFade; // B80
    bool mHasCameraStarted; // BB8
    bool mIsPlayRecordWanted; // BB9
    bool mIsWithNpcs; // BBA
    u8 unkBBB[0x1];
};

extern u8 data_007277B4[];
