#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerModelJointCallback.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class EventPlayerArg;
class ModelTexture;
class PlayerWallInfo;
namespace sead { class Color4u8; }

// 0x144 bytes
class PlayerModel : public sead::IDisposer
{
public:
    PlayerModel(); // 0028C954
    ~PlayerModel(); // 0028D570
    void setBoots(s32 level); // 00169A40
    void setFace(s32 face); // 0028C8EC
    void createEventPlayers(EventPlayer* upperEventPlayer, EventPlayerArg* a2); // 0028BF6C
    void updateMatrix(); // 0028C010
    void setVisible(bool isVisible); // 0028C02C
    void update(sead::Vector3f* scale, s32 angle, sead::Vector3f* position, PlayerWallInfo* wallInfo); // 0028C068
    void updateGlow(); // 0028C1B0
    void setSilhouetteEnabled(bool isEnabled); // 0028C318
    void stopGlow(); // 0028C328
    void startGlow(); // 0028C388
    void setGroundMaterial(s32 material, s32 kind); // 0028C3E8
    void setGloves(s32 level); // 0028C40C
    void setSheath(s32 swordLevel, bool isVisible); // 0028C45C
    void setClothes(f32 frame); // 0028C4CC
    void setInvincible(bool isInvincible); // 0028C4F8
    void updateInvincibleGlow(); // 0028C5D0
    void setBracelet(bool isVisible, s32 level); // 004CE9C4
    sead::Matrix34f* getMatrix(); // 0053ECEC
    sead::Matrix34f* getCenterMatrix(); // 0053ECF8
    void setLightSet(s32 lightSet); // 004CE7F4
    void setLookAt(bool isOn, sead::Vector3f* position, f32 rate, f32 a4); // 0028C920
    sead::Matrix34f* getRightHandMatrix(); // 0053ED74
    void setGlowEnabled(bool isEnabled); // 0028C788
    sead::Matrix34f* getLeftHandMatrix(); // 0053ED3C
    sead::Matrix34f* getHeadMatrix(); // 0053ECB4
    sead::Matrix34f* getRootMatrix(); // 0053ECD0
    sead::Matrix34f* getLeftShoulderMatrix(); // 0053ED90
    void setTransform(sead::Matrix34f* matrix, sead::Vector3f* scale); // 0028BFC0
    void resetTilt(); // 0028C76C
    void setDrawnOverDarkness(bool isOn); // 004CF828
    f32 getTiltBackRate(); // 00584D0C
    void setColor(s32 index, sead::Color4u8* color); // 0028C854
    void restoreColor(s32 index); // 0028C8A0
    void setChestFlag10(bool isOn); // 0028C740
    void copyGroundTo(ActorModel* model); // 0028C81C
    f32 getTiltFrontRate(); // 00584DF8
    sead::Matrix34f* getLeftLegMatrix(); // 0053ED14
    sead::Matrix34f* getRightLegMatrix(); // 0053ED58

    ActorModel* mModel; // 10
    ActorModel* mSilhouetteModel; // 14
    Animator* mClothesAnimator; // 18
    Animator* mSheathAnimator; // 1C
    Animator* mBraceletAnimator; // 20
    Animator* mGloveAnimator; // 24
    Animator* mBootsAnimator; // 28
    Animator* mFaceAnimator; // 2C
    ModelTexture* mTexture; // 30
    PlayerModelJointCallback mJointCallback; // 34
    PlayerAnim mUpperAnim; // 3C
    PlayerAnim mLowerAnim; // 5C
    s32 mRootJoint; // 7C
    s32 mCenterJoint; // 80
    s32 mChestJoint; // 84
    s32 mHeadJoint; // 88
    s32 mNeckJoint; // 8C
    s32 mLeftHandJoint; // 90
    s32 mRightHandJoint; // 94
    s32 mLeftShoulderJoint; // 98
    s32 mLeftLegJoint; // 9C
    s32 mRightLegJoint; // A0
    s32 mSheathMesh; // A4
    s32 mBraceletMesh; // A8
    s32 mAngleX; // AC
    sead::Vector3f mOffset; // B0
    sead::Vector3f mGroundNormal; // BC
    s8 mAreAnimsPaused; // C8
    bool mIsSilhouetteEnabled; // C9
    bool mIsLookingAt; // CA
    bool mIsHeadTurned; // CB
    bool mIsInvincible; // CC
    bool mIsTurning; // CD
    u8 unkCE[0x2];
    sead::Vector3f mLookAtPosition; // D0
    SpringVector3f mHeadDirection; // DC
    s32 mInvincibleGlowPhase; // F4
    s32 mGlowFrames; // F8
    f32 mScaleRate; // FC
    f32 mTiltRate; // 100
    f32 unk104; // 104
    u8 unk108[0x8];
    u32 mConstantColor; // 110
    s32 mChestAngleY; // 114
    s32 mChestAngleX; // 118
    f32 mLookAtRate; // 11C
    f32 mLookAtDamping; // 120
    s32 mAngle; // 124
    s32 mSlopeAngle; // 128
    sead::Vector3f mLeftShoulderUp; // 12C
    sead::Vector3f mLeftHandForward; // 138
};
