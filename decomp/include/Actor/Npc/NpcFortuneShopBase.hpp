#pragma once

#include "Actor/Npc/NpcFortuneStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/ShopKind.hpp"
#include "Math/Vector.hpp"
#include "Message/ShopTalker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// The template that the keepers of the shops share, made for the fortune-tellers: which goods the player looks at, what they cost, and the talk about them.
// 0x9d8 bytes, as far as is known
class NpcFortuneShopBase : public NpcFortuneStateBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcFortuneShopBase, NpcFortuneStateBase);
    NpcFortuneShopBase(ActorParam* param, ShopKind shopKind); // 00652BF4
    ~NpcFortuneShopBase(); // 002856E0
    virtual s32 getTalkPosition(sead::Vector3f* out); // 00583B8C v60
    virtual void onSpeakStart(); // 00652BB4 v64
    virtual void onTalkEnd(); // 0065273C v74
    virtual void updateNpc(); // 006526AC v90
    virtual bool isRentalHalfPrice(); // 006528C8 vB0
    void setGoods(s32* actorId, sead::Vector3f* position, u8 item, s32 rentalPrice, u16 price); // 006528D0
    void updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental); // 006527B8
    void enterShopBaseWait(); // 00652964

    ShopTalker mGoodsTalker; // 98C
    s32 mGoodsId; // 9BC
    sead::Vector3f mGoodsPosition; // 9C0
    u16 mRentalPrice; // 9CC
    u16 mPrice; // 9CE
    u8 mGoods; // 9D0
    bool mTalksAboutGoods; // 9D1
    ShopKind mShopKind; // 9D2
    ShopEventState mShopEventState; // 9D3
    bool mIsTutorialClosed; // 9D4
    u8 unk9D5[0x3];
};

inline NpcFortuneShopBase::~NpcFortuneShopBase()
{

}
