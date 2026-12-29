#pragma once

#include "Event/MessageEvent.hpp"
#include "Minigame/ShadowLinkResultActionDelegate.hpp"
#include "Minigame/ShadowLinkResultBranchDelegate.hpp"
#include "Minigame/ShadowLinkResultStep.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorBase;
class ShadowLinkBattle;
class ShadowLinkResultCamera;

// What follows the battle: the camera on the loser, the result, the rupees and the new medals.
// 0x308 bytes
class ShadowLinkResultEvent : public MessageEvent
{
public:
    SEAD_RTTI_OVERRIDE(ShadowLinkResultEvent, MessageEvent);
    ShadowLinkResultEvent(ShadowLinkBattle* battle, s32 reward); // 0032FEE4
    ~ShadowLinkResultEvent(); // 00330014
    virtual void start(); // 0032FE04 v10
    virtual bool calc(); // 0032FE78 v1C
    virtual bool isActorActive(ActorBase* actor); // 00550630 v2C
    bool updateAction(s32 action); // 0032FAFC
    void changeStep(ShadowLinkResultStep step); // 0032FC14
    s32 evaluateBranch(s32 kind, s32 index); // 0032FCC0
    void startCameraReturn(); // 0032871C
    void updateCamera(); // 00328730
    void startCamera(); // 0032FDA0
    bool requestResult(u32* newMedals, bool isTimeUp); // 0032FDA8
    bool isFinished(); // 00550428

    ShadowLinkResultActionDelegate mActionDelegate; // 2CC
    ShadowLinkResultBranchDelegate mBranchDelegate; // 2DC
    ShadowLinkBattle* mBattle; // 2EC
    ShadowLinkResultCamera* mCamera; // 2F0
    ShadowLinkResultStep mStep; // 2F4
    u8 unk2F5[0x3];
    s32 mStepFrame; // 2F8
    s32 mReward; // 2FC
    bool mIsRewardGiven; // 300
    bool mIsTimeUp; // 301
    u8 unk302[0x2];
    u32* mNewMedals; // 304
};
