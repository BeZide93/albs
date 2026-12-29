#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Item/PickupItemDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactDelegate;
class ContactInfo;
class EnemyShadowLink;
class Event;
class PickupItem;
struct S_C_006E5CDC_430;
struct S_C_006E5CDC_4A8;
class Shadow;

// 0x4 bytes, as far as is known
struct S_C_006E5CDC_4A8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006E5CDC_430
{
    u8 unk0[0x4];
};

// Base of what the player picks up by touching it: rupees, hearts, apples, fairies, monster guts.
// 0x4d4 bytes, as far as is known
class PickupItem : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(PickupItem, Actor);
    PickupItem(ActorParam* param); // 0037D86C
    ~PickupItem(); // 0037DB80
    virtual void init(); // 0037C610 v14
    virtual bool preCalc(); // 0037C668 v18
    virtual void postCalc(s32 result); // 0037C6F0 v20
    virtual void onEventCalc(Event* event); // 0037CD38 v28
    virtual bool onPlayerTouch(s32 hitKind) = 0; // v4C
    virtual bool onShadowLinkTouch(EnemyShadowLink* shadowLink); // 0037CC0C v50
    virtual void onPullStart() = 0; // v54
    virtual void onPullEnd() = 0; // v58
    void startVanish(s32 frames); // 0037C574
    bool onTouch(ContactInfo* info); // 0037C82C
    void setItemNum(s32 itemNum); // 0037CC14
    void updateItem(); // 0037CDA8
    void func_0037D2B4(); // 0037D2B4
    void updateModel(s32 angle, sead::Vector3f* position); // 0037D530
    bool onGroundContact(ContactInfo* info); // 0037D720
    void cancelVanish(); // 0037C5CC
    void startWaterFloat(); // 0037CBE0
    void updateRise(); // 0037CC2C
    void startRise(); // 0037D414
    static void letGo(s32* id); // 0037D1DC

    ActorModel* mModel; // 40C
    Shadow* mShadow; // 410
    s32 mPullerId; // 414
    CollisionShape* mTouchShape; // 418
    CollisionShape* mOtherTouchShape; // 41C
    s32 mTouchMask; // 420
    bool mTouchesGround; // 424
    bool mIsTakeBlocked; // 425
    bool mCanTake; // 426
    u8 unk427; // 427
    u8 unk428; // 428
    bool mIsGroundInWater; // 429
    u8 unk42A; // 42A
    u8 mNetState; // 42B
    s16 mCollisionKind; // 42C
    u8 unk42E[0x2];
    Timer mTakeTimer; // 430
    f32 mRadius; // 43C
    f32 mTouchHeight; // 440
    f32 mTouchHeightMax; // 444
    f32 mModelOffsetY; // 448
    s32 unk44C; // 44C
    s32 mVanishState; // 450
    Timer mVanishTimer; // 454
    sead::Vector3f mScale; // 460
    FallMotion mFallMotion; // 46C
    s32 mItemNum; // 480
    ContactDelegate* mTouchDelegate; // 484
    PickupItemDelegate mDefaultTouchDelegate; // 488
    PickupItemDelegate mGroundDelegate; // 498
    Timer mRiseTimer; // 4A8
    f32 mRiseTargetY; // 4B4
    u8 mRiseState; // 4B8
    u8 unk4B9[0x3];
    sead::Vector3f mNormalSum; // 4BC
    sead::Vector3f mGroundVelocity; // 4C8
};

inline PickupItem::~PickupItem()
{

}
