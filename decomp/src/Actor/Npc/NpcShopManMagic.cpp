#include "Actor/Npc/NpcShopManMagic.hpp"

#include "Actor/Npc/LiverKind.hpp"
#include "Actor/Npc/NpcShopManMagicCommon.hpp"
#include "Actor/Npc/NpcShopManMagicUra.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/ShopKind.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

NpcShopManMagic::NpcShopManMagic(ActorParam* param)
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
    s16 args = mArgs[3];
    if (args >= 2 || args == 0) {
        createSubModel(2, &sNpcShopManMagicSubModelAnimTable[0], NULL, 1, 0);
        initAnim(2, 0, "\226\202\226\100\202\250\202\316\202\316" /* 魔法おばば */, NULL);
    } else if (args == 1) {
        initAnim(2, 0, "\226\202\226\100\202\250\202\316\202\316" /* 魔法おばば */, &sNpcShopManMagicAnimTable[0]);
        followRootJoint();
    }
    initStates();
    mNpcFlags |= 0x410;
    setParam(&sNpcShopManMagicParam);
}

NpcShopManMagic::~NpcShopManMagic()
{

}
