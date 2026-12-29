#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Player/PlayerKandelaarJointCallback.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Animator;
class PlayerItems;
class PlayerObject;

// 0x60 bytes, as far as is known
class PlayerKandelaar : public PlayerPart
{
public:
    PlayerKandelaar(PlayerItems* items) : PlayerPart(items), mIsSwinging(false), mJoint(-1) {}
    SEAD_RTTI_OVERRIDE(PlayerKandelaar, PlayerPart);
    virtual void loadModel(); // 003B5840 v08
    virtual void calc(PlayerObject* player); // 003B5A18 v10
    void startSwing(); // 003B5D38
    void endSwing(); // 003B59C8

    PlayerKandelaarJointCallback mJointCallback; // 1C
    Animator* mAnimator; // 28
    bool mIsSwinging; // 2C
    u8 unk2D[0x3];
    s32 mJoint; // 30
    SpringAngle mSwing; // 34
    sead::Vector3f mJointPosition; // 3C
    sead::Vector3f mPrevJointPosition; // 48
    sead::Vector3f mPrevVelocity; // 54
};
