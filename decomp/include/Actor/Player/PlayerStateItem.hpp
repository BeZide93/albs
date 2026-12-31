#pragma once

#include "Actor/Item/BottleContent.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateItemDelegate.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ContactInfo;
class Event;
class PlayerPart;
class PlayerStateArg;
class PlayerStateChange;

// The player uses an item that takes only a moment: lantern, net, bottle, bell, bomb, fruit, hint glasses, an apple, and the bow of light in the wall (states 0x9C to 0xAC).
// 0x18c bytes, as far as is known
class PlayerStateItem : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateItem, PlayerState);
    PlayerStateItem(PlayerStateArg* arg); // 0038DF24
    ~PlayerStateItem(); // 0038E0EC
    virtual void enter(PlayerStateChange* change); // 0038B670 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0038C3F8 v14
    virtual void onEventCalc(Event* event); // 0038C150 v18
    virtual void onDamage(); // 0038DE90 v20
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0055B848 v24
    bool onContact(ContactInfo* contact); // 0038C0F4
    void setColliderActive(bool isActive); // 0038C284
    void placeBomb(s32 angle); // 0038BF34
    bool startNetRecoil(sead::Vector3f* position, f32 power); // 0038C2E8

    u8 unk64[0xc];
    CollisionShapeSphere mShape; // 70
    Collider mCollider; // CC
    PlayerStateItemDelegate mContactDelegate; // 130
    bool mIsColliderActive; // 140
    bool mHasCaught; // 141
    bool mIsEscapeWanted; // 142
    bool mIsFirstContact; // 143
    bool mIsMessageEventWanted; // 144
    bool mIsWaitEventWanted; // 145
    bool mIsBellEventWanted; // 146
    bool mHasRequestedEvent; // 147
    bool mIsEventStarted; // 148
    bool mIsEscapeEventWanted; // 149
    u8 unk14A[0x2];
    PlayerPart* mKandelaar; // 14C
    PlayerPart* mNet; // 150
    PlayerPart* mBottle; // 154
    PlayerPart* mFruitEscape; // 158
    PlayerPart* mFruitStop; // 15C
    s32 mNetHitJoint; // 160
    s32 mBottleIndex; // 164
    BottleContent mBottleContent; // 168
    s32 mKinStaId; // 16C
    s32 mNetRecoilFrames; // 170
    bool mHasNetRecoiled; // 174
    u8 unk175[0x3];
    f32 mNetRecoilY; // 178
    f32 mStartY; // 17C
    sead::Vector3f mEscapePosition; // 180
};
