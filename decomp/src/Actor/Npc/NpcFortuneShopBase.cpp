#include "Actor/Npc/NpcFortuneShopBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFortuneShopBase.hpp"
#include "Actor/Npc/NpcFortuneStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/ShopKind.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

s32 NpcFortuneShopBase::getTalkPosition(sead::Vector3f* out)
{
    return NpcBase::getTalkPosition(out);
}

void NpcFortuneShopBase::updateNpc()
{
    if (mShopEventState == cShopEventState_Start) {
        mShopEventState = cShopEventState_Talk;
        s16 attentionId = mLinks[0];
        if (attentionId > 0) {
            ActorBase* attention = sActorMgr->mTable.findByPlacementId(attentionId, 0);
            if (attention) {
                s32 actorId = ((Actor*)attention)->getActorId();
                if (actorId == cActorId_NpcAttention1) {
                    copy<3>((u8*)attention + 0x368, &mGoodsPosition);
                    copy<3>((u8*)attention + 0x3D0, &mGoodsPosition);
                }
            }
        }
        mIsTalkRequested = true;
    }
}

void NpcFortuneShopBase::onTalkEnd()
{
    if (!sMenuMgr->isItemTutorialClosed()) sMenuMgr->closeItemTutorial();
    if (mTalksAboutGoods) {
        ActorMgr* actorMgr = sActorMgr;
        if (actorMgr) {
            Actor* goods = actorMgr->mTable.findById(mGoodsId);
            if (goods) field<u16>(goods, 0x4C8) = 0x1E;
        }
    }
    mShopEventState = cShopEventState_None;
    NpcFortuneStateBase::onTalkEnd();
}

bool NpcFortuneShopBase::isRentalHalfPrice()
{
    return false;
}

void NpcFortuneShopBase::setGoods(s32* actorId, sead::Vector3f* position, u8 item, s32 rentalPrice, u16 price)
{
    f32 x;
    s32 rentalCost = rentalPrice;
    bool isHalfPrice = isRentalHalfPrice();
    s32 goodsId = *actorId;
    if (isHalfPrice) rentalCost = (u32)rentalCost >> 1;
    mGoodsId = goodsId;
    mGoodsPosition.x = position->x;
    mGoodsPosition.y = position->y;
    mGoodsPosition.z = position->z;
    mGoods = item;
    mRentalPrice = rentalCost;
    mPrice = price;
    ShopKind shopKind = mShopKind;
    mGoodsTalker.mItem = item;
    mGoodsTalker.mRentalPrice = rentalCost;
    mGoodsTalker.mPrice = price;
    mGoodsTalker.mShopKind = shopKind;
    mGoodsTalker.mIsBuying = false;
    mShopEventState = cShopEventState_Start;
}

void NpcFortuneShopBase::enterShopBaseWait()
{
    NpcBase::playAnim(mWaitAnim, -1);
}

void NpcFortuneShopBase::onSpeakStart()
{
    NpcFortuneStateBase::onSpeakStart();
    if (mShopEventState != cShopEventState_Talk) {
        mTalksAboutGoods = false;
    } else {
        mTalkEvent.addActiveActor(mGoodsId);
        mIsTutorialClosed = false;
        mTalksAboutGoods = true;
    }
}

NpcFortuneShopBase::NpcFortuneShopBase(ActorParam* param, ShopKind shopKind)
    : NpcFortuneStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})),
      mGoodsTalker(this),
      mGoodsId(0),
      mRentalPrice(0),
      mPrice(0),
      mGoods(0xFF),
      mTalksAboutGoods(false),
      mShopKind(shopKind),
      mShopEventState(cShopEventState_None),
      mIsTutorialClosed(false)
{
    mGoodsTalker.mRentalPrice = 0;
    mGoodsTalker.mPrice = 0;
    mGoodsTalker.mItem = 0;
    mGoodsTalker.mShopKind = cShopKind_Rental;
    mGoodsTalker.mIsSale = false;
    mGoodsTalker.mIsBuying = false;
    mGoodsPosition.x = 0.0f;
    mGoodsPosition.y = 0.0f;
    mGoodsPosition.z = 0.0f;
    mNpcFlags |= 0x20;
}
