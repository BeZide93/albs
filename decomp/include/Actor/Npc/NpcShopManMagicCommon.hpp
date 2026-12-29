#pragma once

#include "Actor/Npc/LiverKind.hpp"
#include "Actor/Npc/NpcShopManMagicBase.hpp"
#include "Actor/ShopKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// What the witch's shop does in both worlds: she sells potions and buys monster parts.
// 0x9ec bytes, as far as is known
class NpcShopManMagicCommon : public NpcShopManMagicBase
{
public:
    NpcShopManMagicCommon(ActorParam* param, ShopKind shopKind) : NpcShopManMagicBase(param, shopKind) {}
    SEAD_RTTI_OVERRIDE(NpcShopManMagicCommon, NpcShopManMagicBase);
    virtual void init(); // 00373ED4 v14
    virtual void onEventCalc(Event* event); // 00374230 v28
    virtual bool updateTalkAction(s32 action); // 00373BB0 v54
    virtual s32 checkTalkBranch(s32 a1, s32 a2, s32 branch); // 00373EEC v58
    virtual void onSpeakStart(); // 003745E4 v64
    virtual void updateNpc(); // 006531E8 v90
    void findPrices(); // 00374084
    void makeSellOffer(); // 00374174
    void initStates(); // 0037425C

    u8 unk9D8[0x4];
    u16 mSellFrames; // 9DC
    u8 unk9DE[0x2];
    s16 mPriceBlue; // 9E0
    s16 mPriceYellow; // 9E2
    s16 mPricePurple; // 9E4
    LiverKind mSoldKind; // 9E6
    u8 mSoldNumBlue; // 9E7
    u8 mSoldNumYellow; // 9E8
    u8 mSoldNumPurple; // 9E9
    bool mIsSellMenuOpen; // 9EA
    u8 unk9EB[0x1];
};
