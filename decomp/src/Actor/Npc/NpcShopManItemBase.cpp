#include "Actor/Npc/NpcShopManItemBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/ItemShopGoods.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcShopManItemBase.hpp"
#include "Actor/Npc/NpcShopManItemCommon.hpp"
#include "Actor/Npc/NpcShopManItemStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Message/ShopTalker.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "Types.hpp"

extern GetItem sItemShopGetItems[10];

bool NpcShopManItemCommon::updateTalkAction(s32 action)
{
    ActorMgr* sActorMgr3;
    switch (action) {
    case 0:
        openItemTutorial(mGoods);
        return true;
    case 1:
        if (mGoods != cItemShopGoods_Heart) {
            s32 isDone = updateGetDemo();
            if (isDone != 0 && mGoods == cItemShopGoods_Bottle) {
                ActorMgr* actorMgr = sActorMgr;
                if (actorMgr) {
                    ActorBase** it = actorMgr->findNextActor(cActorId_ObjGtEvBottleEmpty, actorMgr->mTable.mActors);
                    while (actorMgr->mTable.mEnd != it) {
                        ActorBase* bottle = *it;
                        if (bottle) bottle->setFlag(0, true);
                        it = actorMgr->findNextActor(cActorId_ObjGtEvBottleEmpty, &it[1]);
                    }
                }
            }
            return isDone;
        }
        if (!sPlayerMgr->addLife(4, 1)) return false;
        break;
    case 2: case 3:
        break;
    case 4:
        if (!closeItemTutorial()) return false;
        break;
    case 5:
        sActorMgr3 = sActorMgr;
        if (sActorMgr3) {
            Actor* goods = sActorMgr3->mTable.findById(mGoodsId);
            if (goods) field<u8>(goods, 0x4CD) = 3;
        }
        break;
    default:
        return false;
    }
    return true;
}

s32 NpcShopManItemCommon::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    ItemShopGoods goods = mGoods;
    switch (goods) {
    case cItemShopGoods_PotionRed: case cItemShopGoods_Bottle: case cItemShopGoods_Heart: case cItemShopGoods_StoneBeauty: case cItemShopGoods_Shield:
        if (branch == 0) {
            bool isPaid = pay(false);
            if (isPaid) return 0;
        } else if (branch == 1) {
            PlayerMgr* playerMgr = sPlayerMgr;
            if (playerMgr) {
                s32 life = playerMgr->getLife();
                s32 lifeMax = playerMgr->getLifeMax();
                if (life == lifeMax) return 0;
            }
        }
        break;
    case cItemShopGoods_EscapeFruit: case cItemShopGoods_StopFruit:
        if (branch == 0) {
            s32 itemLevel = sPlayerMgr->getItemLevel(goods != cItemShopGoods_EscapeFruit ? 0x11 : 16);
            if ((u32)itemLevel < 2) return 0;
        } else if (branch == 2 && pay(false)) {
            return 0;
        }
        break;
    case cItemShopGoods_Bee: case cItemShopGoods_GoldenBee: case cItemShopGoods_Fairy:
        if (branch == 0) {
            bool ownsBottle = NpcBase::hasBottle();
            if (ownsBottle) return 0;
        } else if (branch == 1) {
            bool ownsEmptyBottle = NpcBase::hasEmptyBottle();
            if (ownsEmptyBottle) return 0;
        } else if (branch == 2 && pay(false)) {
            return 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

// What the player gets for the goods and which text the shopkeeper says about it.
void NpcShopManItemCommon::onEventCalc(Event* event)
{
    GetItem getItem = sItemShopGetItems[mGoods];
    s32 actorId = getActorId();
    if (actorId != cActorId_NpcShopManStallkeeper) {
        s32 itemShopId = cActorId_NpcShopManItem;
        s32 labelIndex = mGoods - 4;
        if (labelIndex != 0) labelIndex = 1;
        if (actorId == itemShopId) {
            updateShopEvent(event, getItem, &sNpcShopManItemMessageLabels[labelIndex], false);
            return;
        }
        if (actorId == cActorId_NpcShopManItemLake) {
            updateShopEvent(event, getItem, &sNpcShopManItemLakeMessageLabels[labelIndex], false);
            return;
        }
        if (actorId == cActorId_NpcShopManItemUra) {
            updateShopEvent(event, getItem, &sNpcShopManItemUraMessageLabels[labelIndex], false);
            return;
        }
        if (actorId == cActorId_NpcShopManItemLakeUra) updateShopEvent(event, getItem, &sNpcShopManItemLakeUraMessageLabels[labelIndex], false);
    } else {
        updateShopEvent(event, getItem, &sNpcShopManStallkeeperMessageLabels[mGoods], false);
    }
}

void NpcShopManItemCommon::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    NpcShopManItemBase::updateNpc();
}

void NpcShopManItemBase::updateNpc()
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

void NpcShopManItemBase::onTalkEnd()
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
    NpcShopManItemStateBase::onTalkEnd();
}

bool NpcShopManItemBase::pay(bool isSale)
{
    s32 isPaid;
    s32 cost = isSale ? mPrice : mRentalPrice;
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    if (rupeeNum < cost) {
        isPaid = 0;
    } else {
        sPlayerMgr->addRupees(-(isSale ? mPrice : mRentalPrice));
        isPaid = 1;
    }
    return isPaid;
}

void NpcShopManItemBase::updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental)
{
    s32 option[1];
    bool isStarted;
    field<s32>(option, 0x0) = (s32)label;
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState == cShopEventState_GetDemo) {
        PlayerMgr* playerMgr = sPlayerMgr;
        if (!isRental) {
            isStarted = playerMgr->startGetDemo((GetItem)getItem, NULL);
        } else {
            isStarted = playerMgr->startRentalGetDemo((GetItem)getItem, NULL);
        }
        if (isStarted) mShopEventState = cShopEventState_None;
    } else if (shopEventState == cShopEventState_Talk) {
        if (mIsTalkRequested) {
            initTalkOption((u8*)option);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)option, label);
            mIsTalkRequested = false;
        }
    } else {
        if (mShopKind != cShopKind_Magic) {
            TalkActor::onEventCalc(event);
            return;
        }
        if (mIsTalkRequested) {
            initTalkOption((u8*)option);
            mTalkEvent.requestTalk(&mGoodsTalker, (u8*)option, NULL);
            mIsTalkRequested = false;
        }
    }
}

bool NpcShopManItemBase::isRentalHalfPrice()
{
    return false;
}

void NpcShopManItemBase::openItemTutorial(s32 item)
{
    u8* tutorials;
    if (mShopEventState != cShopEventState_Talk) return;
    ShopKind shopKind = mShopKind;
    s32 tutorial = 0;
    if (shopKind == cShopKind_Rental) {
        tutorials = &sRentalShopTutorials[0];
    } else {
        if (shopKind != cShopKind_Magic) {
            if (shopKind != cShopKind_Item) goto L11;
            tutorial = sItemShopTutorials[item];
            goto L11;
        }
        tutorials = &sMagicShopTutorials[0];
    }
    tutorial = tutorials[item];
L11:;
    sMenuMgr->openItemTutorial(tutorial);
}

bool NpcShopManItemBase::updateGetDemo()
{
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState != cShopEventState_Talk) return shopEventState == cShopEventState_GetDemo ? 0 : 1;
    mShopEventState = cShopEventState_GetDemo;
    return false;
}

void NpcShopManItemBase::executeShopBaseWait()
{
    makePlayerLook();
}

bool NpcShopManItemBase::closeItemTutorial()
{
    s32 isClosed;
    if (sMenuMgr->isItemTutorialClosed()) {
        isClosed = 1;
    } else {
        if (!mIsTutorialClosed) {
            mIsTutorialClosed = true;
            sMenuMgr->closeItemTutorial();
        }
        isClosed = 0;
    }
    return isClosed;
}

void NpcShopManItemBase::setGoods(s32* actorId, sead::Vector3f* position, s32 item, s32 rentalPrice, u16 price)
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
    mGoods = (ItemShopGoods)item;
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

void NpcShopManItemBase::enterShopBaseWait()
{
    NpcBase::playAnim(mWaitAnim, -1);
}

void NpcShopManItemBase::onSpeakStart()
{
    NpcShopManItemStateBase::onSpeakStart();
    if (mShopEventState != cShopEventState_Talk) {
        mTalksAboutGoods = false;
    } else {
        mTalkEvent.addActiveActor(mGoodsId);
        mIsTutorialClosed = false;
        mTalksAboutGoods = true;
    }
}

NpcShopManItemBase::NpcShopManItemBase(ActorParam* param, ShopKind shopKind)
    : NpcShopManItemStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})),
      mGoodsTalker(this),
      mGoodsId(0),
      mRentalPrice(0),
      mPrice(0),
      mGoods((ItemShopGoods)0xFF),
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

s32 NpcShopManItemBase::getTalkPosition(sead::Vector3f* out)
{
    return NpcBase::getTalkPosition(out);
}
