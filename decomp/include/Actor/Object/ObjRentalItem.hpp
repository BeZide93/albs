#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/ShopItemRequest.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ModelResource;
class ObjRentalItem;
struct S_00653004_;
struct S_00653004_0;
struct S_ObjRentalItem_490;

// 0x4 bytes, as far as is known
struct S_ObjRentalItem_490
{
    u8 unk0[0x4];
};

// 0xb4 bytes, as far as is known
struct S_00653004_0
{
    u8 unk0[0xb0];
    s32 unkB0; // B0
};

// 0x4 bytes, as far as is known
struct S_00653004_
{
    s32 unk0; // 0
};

// Goods on a shop's shelf: they tell the shopkeeper what the player looks at.
// 0x4d0 bytes
class ObjRentalItem : public InteractActor
{
public:
    enum State {
        cState_Sale = 0,
        cState_None = 1,
        cState_SoldOut = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjRentalItem, InteractActor);
    ObjRentalItem(ActorParam* param); // 00194EF8
    ~ObjRentalItem(); // 001956C0
    virtual bool preCalc(); // 0014DDD4 v18
    virtual void calc(); // 00194D78 v1C
    virtual s32 getAction(ActionInfo* info); // 00526498 v4C
    virtual s32 startAction(ActionInfo* info); // 00194634 v50
    void initKind(s32* state, s32* model, s32* soldOutModel, s32* rentedOutModel); // 00194684
    void enterSale(); // 00194A10
    void updateModels(); // 00194C14
    void executeSale(); // 00194EF4
    bool notifyShopkeeper(bool startsTalk); // 005264C0
    bool notifyShopManMagic(bool startsTalk); // 00526854
    bool notifyStallkeeper(bool startsTalk); // 00526964
    void enterNone(); // 001949A8
    void executeNone(); // 00194EF0
    void enterSoldOut(); // 00194ACC
    void executeSoldOut(); // 0019464C
    bool notifyShopManItem(bool startsTalk); // 00526744
    bool notifyFortuneGirl(bool startsTalk); // 00526A74
    bool notifyShopManItemUra(bool startsTalk); // 00526B84
    bool notifyShopManItemLake(bool startsTalk); // 00526C94
    bool notifyShopManMagicUra(bool startsTalk); // 00526DA4
    bool notifyFortuneUra(bool startsTalk); // 00526EB4
    bool notifyShopManItemLakeUra(bool startsTalk); // 00526FC4
    static ItemId getRentalItem(s32 index); // 00194BFC
    bool isBluePot(); // 00194650
    bool isPurplePot(); // 00194A5C
    bool isYellowPot(); // 00194A94

    ModelResource* mModelResource; // 478
    ModelResource* mSoldOutModelResource; // 47C
    ActorModel* mModel; // 480
    ActorModel* mSoldOutModel; // 484
    ModelResource* mRentedOutModelResource; // 488
    ActorModel* mRentedOutModel; // 48C
    StateMachine<ObjRentalItem> mStateMachine; // 490
    Animator* mMaterialAnimator; // 4B4
    Animator* mRentedOutAnimator; // 4B8
    CollisionShape* mShape; // 4BC
    CollisionBody* mBody; // 4C0
    f32 mPlayerY; // 4C4
    u16 mActionWait; // 4C8
    u8 mItem; // 4CA
    ShopKind mShopKind; // 4CB
    u8 mMaterialAnim; // 4CC
    ShopItemRequest mRequest; // 4CD
    s8 mMaterialFrame; // 4CE
    u8 unk4CF[0x1];
};

inline ObjRentalItem::~ObjRentalItem()
{

}

extern s32 cActorId_ObjRentalItem;
extern s32 cActorId_ObjGtEvBottleEmpty;
extern s32 cActorId_ObjHeartShop;
extern s32 cActorId_ObjStoneBeauty;
extern s32 cActorId_ObjGtEvShield;
extern s32 cActorId_ObjFruitEscape;
extern s32 cActorId_ObjFruitStop;
extern s32 cActorId_ObjGtEvHintGlasses;
extern s32 cActorId_ObjDisplayBee;
extern s32 cActorId_ObjDisplayFairy;
extern s32 cActorId_NpcShopManItem;
extern s32 cActorId_NpcShopManItemUra;
extern s32 cActorId_NpcShopManItemLake;
extern s32 cActorId_NpcShopManItemLakeUra;
extern s32 cActorId_NpcFortuneGirl;
extern s32 cActorId_NpcShopManFortuneUra;
extern s32 cActorId_NpcShopManStallkeeper;
extern ItemId sRentalItems[10];
extern sead::SafeString sObjRentalItemMaterialAnimNames[3];
