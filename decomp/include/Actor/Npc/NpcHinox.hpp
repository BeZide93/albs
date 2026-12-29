#pragma once

#include "Actor/Npc/NpcHinoxStateBase.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/EventArgELink.hpp"
#include "Library/ParticleEmission.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class NpcHinox;
struct S_NpcHinox_990;
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class System; } }
namespace xlink { class ActionSlotELink; }
namespace xlink { class EventELink; }
namespace xlink { class LocatorELink; }
namespace xlink { class ResAssetELink; }
namespace xlink { class ResAssetSetELink; }
namespace xlink { class ResTriggerELink; }
namespace xlink { class SystemELink; }
namespace xlink { class UserInstanceELink; }

// One effect: up to 16 emitters that move together.
// 0x288 bytes, as far as is known
class nw::eft::EmitterSet
{
public:
    EmitterSet(); // 003E7050
    void setMatrix(sead::Matrix34f* matrix); // 003E6DD4
    nw::eft::EmitterInstance* getAliveEmitter(s32 index); // 003E6D64
    void kill(); // 003F7FA0

    nw::eft::System* mSystem; // 0
    s32 mEmitterNum; // 4
    s32 mCreatedEmitterNum; // 8
    s32 mCreateId; // C
    nw::eft::EmitterInstance* mEmitters[16]; // 10
    nw::eft::EmitterController mControllers[16]; // 50
    s32 mResourceId; // 190
    s32 mEmitterSetId; // 194
    s32 mGroupId; // 198
    sead::Matrix34f mMatrixSRT; // 19C
    sead::Matrix34f mMatrixRT; // 1CC
    sead::Vector3f mMatrixScale; // 1FC
    sead::Vector2f mOwnParticleScale; // 208
    sead::Vector2f mEmissionScale; // 210
    sead::Vector2f mParticleScale; // 218
    sead::Vector3f mVolumeScale; // 220
    sead::Vector3f mColor; // 22C
    f32 mAlpha; // 238
    f32 mOutwardSpeedRatio; // 23C
    f32 mDirectionSpeedRatio; // 240
    f32 mRandomSpeedRatio; // 244
    sead::Vector3f mAddedVelocity; // 248
    sead::Vector3f mDirection; // 254
    s32 mStartFrame; // 260
    sead::Vector3f mParticleRotation; // 264
    s32 mEmissionPointNum; // 270
    sead::Vector3f* mEmissionPoints; // 274
    nw::eft::EmitterSet* mNext; // 278
    nw::eft::EmitterSet* mPrev; // 27C
    u8 mIsFading; // 280
    bool mHasDirection; // 281
    bool mIsCalcStopped; // 282
    bool mIsHidden; // 283
    bool mHasEndlessParticles; // 284
    u8 unk285; // 285
    u8 unk286[0x2];
};

// 0x4 bytes, as far as is known
struct S_NpcHinox_990
{
    u8 unk0[0x4];
};

// One effect that is being played.
// 0x40 bytes, as far as is known
class xlink::EventELink
{
public:
    EventELink(); // 004A3734
    void fade(); // 00110848
    void init(xlink::UserInstanceELink* user, xlink::LocatorELink* locator, xlink::SystemELink* system, s32 id); // 00111188
    void createEmitterSet(xlink::ResAssetELink* asset); // 00111AA0
    void setPositionAndScale(sead::Vector3f* position, f32 scale); // 004A3138
    void setMatrix(sead::Matrix34f* matrix); // 004A2D1C
    void setPosition(sead::Vector3f* position); // 004A2F38
    void setMatrix(sead::Matrix34f* matrix, f32 scale); // 004A2E80
    void killEmitterSet(); // 004A3700
    void setPositionAndScale(sead::Vector3f* position, sead::Vector3f* scale); // 004A3018
    void setMatrix(sead::Matrix34f* matrix, sead::Vector3f* scale); // 004A2DAC

    s32 unk0; // 0
    f32 unk4; // 4
    xlink::ResAssetSetELink* mSet; // 8
    xlink::ResAssetELink* mAsset; // C
    xlink::ResTriggerELink* mTrigger; // 10
    xlink::ActionSlotELink* mActionSlot; // 14
    xlink::UserInstanceELink* mUser; // 18
    s32 mId; // 1C
    nw::eft::Handle mEffect; // 20
    f32 mColor[4]; // 28
    u8 unk38[0x4];
    s32 mFlags; // 3C
};

// The Hinox in the cave who pays to be left alone. When he has enough of it he jumps to the EnemyHinoxCharge's place, which then takes over for the fight.
// 0x9c8 bytes
class NpcHinox : public NpcHinoxStateBase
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

    SEAD_RTTI_OVERRIDE(NpcHinox, NpcHinoxStateBase);
    NpcHinox(ActorParam* param); // 004DAC4C
    ~NpcHinox(); // 004DB194
    virtual bool updateTalkAction(s32 action); // 004DA300 v54
    virtual void onTalkEnd(); // 00633958 v74
    virtual void updateNpc(); // 004DA39C v90
    virtual void initJoints(); // 004DA680 v94
    virtual void playAnim(u8 anim, s32 blendFrames); // 004DA5AC vAC
    bool updateBattleStart(); // 004DA6E8
    bool updateJump(); // 004DA834
    bool updateWait(bool looksAtPlayer); // 00633B60
    void enterWait(); // 00633EB4
    void executeWait(); // 0063445C
    void enterWalk(); // 00633F54
    void executeWalk(); // 0063446C
    void enterEvent(); // 006340DC
    void executeEvent(); // 00633798
    void enterEventEnd(); // 006342F0
    void executeEventEnd(); // 00633DFC
    void exitEventEnd(s32 next); // 006342EC
    void enterHide(); // 00633E68
    void executeHide(); // 00634458
    void exitHide(s32 next); // 00633E40
    void enterMain(); // 004DA5A0
    void executeMain(); // 004DABAC

    s32 mTalkAction; // 98C
    s32 mTalkActionFrame; // 990
    sead::Vector3f mJumpStart; // 994
    s32 mJumpStartAngle; // 9A0
    sead::Vector3f mJumpEnd; // 9A4
    s32 mJumpEndAngle; // 9B0
    bool mStartsBattle; // 9B4
    bool mIsScared; // 9B5
    bool mIsAngry; // 9B6
    bool mShowsAnger; // 9B7
    u16 mAngerFrame; // 9B8
    u8 unk9BA[0x2];
    Animator* mColorAnimator; // 9BC
    xlink::HandleELink mAngryEffect; // 9C0
};

extern s32 sEnemyHinoxChargeActorId;
