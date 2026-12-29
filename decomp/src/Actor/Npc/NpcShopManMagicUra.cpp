#include "Actor/Npc/NpcShopManMagicUra.hpp"

#include "Actor/Npc/LiverKind.hpp"
#include "Actor/Npc/NpcShopManMagicCommon.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/ShopKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

NpcShopManMagicUra::NpcShopManMagicUra(ActorParam* param)
    : NpcShopManMagicCommon(param, cShopKind_Magic)
{
    field<s32>(this, 0x9D8) = 0;
    mSellFrames = 0;
    field<u16>(this, 0x9DE) = -1;
    mPriceBlue = -1;
    mPriceYellow = -1;
    mPricePurple = -1;
    mSoldKind = cLiverKind_Blue;
    mSoldNumBlue = 0;
    mSoldNumYellow = 0;
    mSoldNumPurple = 0;
    mIsSellMenuOpen = false;
    initAnim(3, 0, "\226\202\226\100\202\250\202\316\202\316" /* 魔法おばば */, &sNpcShopManMagicAnimTable[0]);
    initStates();
    mNpcFlags &= ~32;
    setParam(&sNpcShopManMagicUraParam);
}

NpcShopManMagicUra::~NpcShopManMagicUra()
{

}
