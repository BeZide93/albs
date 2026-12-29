#pragma once

#include "Actor/Npc/MagicShopGoods.hpp"
#include "Actor/Npc/NpcShopManMagicStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/ShopKind.hpp"
#include "Math/Vector.hpp"
#include "Message/ShopTalker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// The template that the keepers of the shops share, made for the witch's shop: which goods the player looks at, what they cost, and the talk about them.
// 0x9d8 bytes, as far as is known
class NpcShopManMagicBase : public NpcShopManMagicStateBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_Event = 2,
        cState_EventEnd = 3,
        cState_Hide = 4,
        cState_ShopBaseWait = 5,
    };

    SEAD_RTTI_OVERRIDE(NpcShopManMagicBase, NpcShopManMagicStateBase);
    NpcShopManMagicBase(ActorParam* param, ShopKind shopKind); // 006538F0
    ~NpcShopManMagicBase(); // 00285818
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0068EEE0 v60
    virtual void onSpeakStart(); // 006538B0 v64
    virtual void onTalkEnd(); // 0065330C v74
    virtual void updateNpc(); // 0065327C v90
    virtual bool isRentalHalfPrice(); // 006534E8 vB0
    bool pay(bool isSale); // 00653388
    void updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental); // 006533D8
    void openItemTutorial(s32 item); // 006534F0
    bool updateGetDemo(); // 00653554
    bool closeItemTutorial(); // 00653584
    void enterWait(); // 0062D478
    void executeWait(); // 0062DA20
    void enterWalk(); // 0062D518
    void executeWalk(); // 0062DA30
    void enterEvent(); // 0062D6A0
    void executeEvent(); // 0062CDA4
    void enterEventEnd(); // 0062D8B4
    void executeEventEnd(); // 0062D3C0
    void exitEventEnd(s32 next); // 0062D8B0
    void enterHide(); // 0062D42C
    void executeHide(); // 0062DA1C
    void exitHide(s32 next); // 0062D404
    void enterShopBaseWait(); // 00653660
    void executeShopBaseWait(); // 00653580
    void setGoods(s32* actorId, sead::Vector3f* position, s32 item, s32 rentalPrice, u16 price); // 006535CC
    bool updateWait(bool looksAtPlayer); // 0062D124

    ShopTalker mGoodsTalker; // 98C
    s32 mGoodsId; // 9BC
    sead::Vector3f mGoodsPosition; // 9C0
    u16 mRentalPrice; // 9CC
    u16 mPrice; // 9CE
    MagicShopGoods mGoods; // 9D0
    bool mTalksAboutGoods; // 9D1
    ShopKind mShopKind; // 9D2
    ShopEventState mShopEventState; // 9D3
    bool mIsTutorialClosed; // 9D4
    u8 unk9D5[0x3];
};

inline NpcShopManMagicBase::~NpcShopManMagicBase()
{

}
