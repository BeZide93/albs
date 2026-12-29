#pragma once

#include "Actor/Npc/ItemShopGoods.hpp"
#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/ShopKind.hpp"
#include "Math/Vector.hpp"
#include "Message/ShopTalker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// The template that the keepers of the shops share, made for the item shops and the stall: which goods the player looks at, what they cost, and the talk about them.
// 0x9d8 bytes
class NpcShopManItemBase : public NpcShopManItemStateBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManItemBase, NpcShopManItemStateBase);
    NpcShopManItemBase(ActorParam* param, ShopKind shopKind); // 006540C8
    ~NpcShopManItemBase(); // 002858B4
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0068EFEC v60
    virtual void onSpeakStart(); // 00654088 v64
    virtual void onTalkEnd(); // 00653AE4 v74
    virtual void updateNpc(); // 00653A54 v90
    virtual bool isRentalHalfPrice(); // 00653CC0 vB0
    bool pay(bool isSale); // 00653B60
    void updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental); // 00653BB0
    void openItemTutorial(s32 item); // 00653CC8
    bool updateGetDemo(); // 00653D2C
    bool closeItemTutorial(); // 00653D5C
    void setGoods(s32* actorId, sead::Vector3f* position, s32 item, s32 rentalPrice, u16 price); // 00653DA4
    bool updateWait(bool looksAtPlayer); // 0062DFB8
    void executeEvent(); // 0062DC38
    void executeEventEnd(); // 0062E254
    void exitHide(s32 next); // 0062E298
    void enterHide(); // 0062E2C0
    void enterWait(); // 0062E30C
    void enterWalk(); // 0062E3AC
    void enterEvent(); // 0062E534
    void exitEventEnd(s32 next); // 0062E744
    void enterEventEnd(); // 0062E748
    void executeHide(); // 0062E8B0
    void executeWait(); // 0062E8B4
    void executeWalk(); // 0062E8C4
    void enterShopBaseWait(); // 00653E38
    void executeShopBaseWait(); // 00653D58

    ShopTalker mGoodsTalker; // 98C
    s32 mGoodsId; // 9BC
    sead::Vector3f mGoodsPosition; // 9C0
    u16 mRentalPrice; // 9CC
    u16 mPrice; // 9CE
    ItemShopGoods mGoods; // 9D0
    bool mTalksAboutGoods; // 9D1
    ShopKind mShopKind; // 9D2
    ShopEventState mShopEventState; // 9D3
    bool mIsTutorialClosed; // 9D4
    u8 unk9D5[0x3];
};

inline NpcShopManItemBase::~NpcShopManItemBase()
{

}
