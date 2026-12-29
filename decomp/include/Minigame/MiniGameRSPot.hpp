#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "Minigame/MiniGameRSPotDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;

// A pot of the baseball minigame (RS): the ball breaks it for rupees, and one of them twinkles and is worth more.
// 0x54c bytes
class MiniGameRSPot : public CarryObject
{
public:
    SEAD_RTTI_OVERRIDE(MiniGameRSPot, CarryObject);
    MiniGameRSPot(ActorParam* param); // 0023CF98
    ~MiniGameRSPot(); // 0023D294
    virtual void calc(); // 0023CD54 v1C
    void setTwinkling(bool isTwinkling); // 0023C4E8
    void changeState(u8 state); // 0023C710
    bool onHit(ContactInfo* contact); // 0023C8F4
    void updateModel(); // 0023CB94
    static void resetAll(); // 0023CC54
    static void chooseTwinkling(); // 0023C994

    ActorModel* mPotModel; // 4F4
    Animator* mMaterialAnimator; // 4F8
    u8 mState; // 4FC
    u8 unk4FD[0x3];
    CollisionShape* mShape; // 500
    f32 mShapeOffsetY; // 504
    s32 unk508; // 508
    s32 unk50C; // 50C
    f32 unk510; // 510
    sead::Vector3f mBaseScale; // 514
    MiniGameRSPotDelegate mHitDelegate; // 520
    Spring mScaleSpring; // 530
    bool mWasBroken; // 538
    bool mIsTwinkling; // 539
    bool mIsBroken; // 53A
    u8 unk53B[0x1];
    xlink::HandleELink mTwinkleEffect; // 53C
    xlink::HandleELink mPointsEffect; // 544
};

extern s32 cActorId_MiniGameRSPot;
