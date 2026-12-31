#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcShopManRentalBase.hpp"
#include "Actor/Npc/NpcShopManRentalStateBase.hpp"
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

void NpcShopManRentalBase::updateNpc()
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

void NpcShopManRentalBase::onTalkEnd()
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
    NpcShopManRentalStateBase::onTalkEnd();
}

bool NpcShopManRentalBase::isRentalHalfPrice()
{
    return false;
}

void NpcShopManRentalBase::onSpeakStart()
{
    NpcShopManRentalStateBase::onSpeakStart();
    if (mShopEventState != cShopEventState_Talk) {
        mTalksAboutGoods = false;
    } else {
        mTalkEvent.addActiveActor(mGoodsId);
        mIsTutorialClosed = false;
        mTalksAboutGoods = true;
    }
}

NpcShopManRentalBase::NpcShopManRentalBase(ActorParam* param, ShopKind shopKind)
    : NpcShopManRentalStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})),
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

s32 NpcShopManRentalBase::getTalkPosition(sead::Vector3f* out)
{
    return NpcBase::getTalkPosition(out);
}
