#include "Actor/Npc/NpcShopManMagicBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/LiverKind.hpp"
#include "Actor/Npc/MagicShopGoods.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcShopManMagicBase.hpp"
#include "Actor/Npc/NpcShopManMagicCommon.hpp"
#include "Actor/Npc/NpcShopManMagicStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/ShopKind.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SellKimo.hpp"
#include "Message/ShopTalker.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern u8 sMagicShopItems[4];

bool ObjRentalItem::isBluePot()
{
    s32 materialFrame;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjPotShop) {
        materialFrame = (u8)mMaterialFrame;
        if (materialFrame == 1) return materialFrame;
    }
    materialFrame = 0;
    return materialFrame;
}

bool ObjRentalItem::isPurplePot()
{
    s32 actorId = getActorId();
    return actorId == cActorId_ObjPotShop && (u8)mMaterialFrame == 3 ? 1 : 0;
}

bool ObjRentalItem::isYellowPot()
{
    s32 actorId = getActorId();
    return actorId == cActorId_ObjPotShop && (u8)mMaterialFrame == 2 ? 1 : 0;
}

void PlayerMgr::useLiverBlue(s32 num)
{
    mPlayer->mItems.useLiverBlue(num);
}

void PlayerMgr::useLiverPurple(s32 num)
{
    mPlayer->mItems.useLiverPurple(num);
}

bool PlayerItems::useLiverPurple(s32 num)
{
    s32 v;
    u8 liverPurpleNum = mLiverPurpleNum;
    if (liverPurpleNum >= num) {
        mLiverPurpleNum = liverPurpleNum - num;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

void PlayerMgr::useLiverYellow(s32 num)
{
    mPlayer->mItems.useLiverYellow(num);
}

bool NpcShopManMagicCommon::updateTalkAction(s32 action)
{
    MagicShopGoods goods;
    u16 sellFrames;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (!mTalksAboutGoods) {
            switch (action) {
            case 0:
                sPlayerMgr2->addLife(32, 1);
                return true;
            case 1:
                break;
            case 2:
                sellFrames = mSellFrames;
                if (sellFrames == 0) {
                    LiverKind soldKind = mSoldKind;
                    if (soldKind == cLiverKind_Blue) {
                        sPlayerMgr2->useLiverBlue(sPlayerMgr2->getLiverBlueNum());
                    } else if (soldKind == cLiverKind_Yellow) {
                        sPlayerMgr2->useLiverYellow(sPlayerMgr2->getLiverYellowNum());
                    } else if (soldKind == cLiverKind_Purple) {
                        sPlayerMgr2->useLiverPurple(sPlayerMgr2->getLiverPurpleNum());
                    }
                } else if (sellFrames > 0x3C) {
                    break;
                }
                mSellFrames++;
                return false;
            case 3: case 9:
                sPlayerMgr2->addRupees(mRentalPrice);
                return true;
            case 4:
                mSoldKind = cLiverKind_Blue;
                makeSellOffer();
                return true;
            case 5:
                mSoldKind = cLiverKind_Yellow;
                makeSellOffer();
                return true;
            case 6:
                mSoldKind = cLiverKind_Purple;
                makeSellOffer();
                return true;
            case 7:
                if (mIsSellMenuOpen == 1) return sMenuMgr->isSellKimoClosed();
                findPrices();
                sMenuMgr->setSellKimoPrices(mPriceBlue, mPriceYellow, mPricePurple);
                sMenuMgr->openSellKimo();
                mIsSellMenuOpen = true;
                return false;
            case 8:
                mRentalPrice = (s16)(u16)mPricePurple * (s16)mSoldNumPurple + ((s16)(u16)mPriceYellow * (s16)mSoldNumYellow + (s16)(u16)mPriceBlue * (s16)mSoldNumBlue);
                return true;
            case 10:
                sPlayerMgr2->useLiverBlue(mSoldNumBlue);
                sPlayerMgr2->useLiverYellow(mSoldNumYellow);
                sPlayerMgr2->useLiverPurple(mSoldNumPurple);
                return true;
            default:
                return false;
            }
            mSellFrames = 0;
            return true;
        }
        switch (action) {
        case 0:
            openItemTutorial(mGoods);
            return true;
        case 1:
            return updateGetDemo();
        case 2: case 3: case 6:
            return true;
        case 4:
            if (closeItemTutorial()) return true;
            break;
        case 5:
            goods = mGoods;
            if (goods == cMagicShopGoods_Red) return true;
            if (goods == cMagicShopGoods_Blue) {
                sPlayerMgr2->useLiverBlue(0xA);
                return true;
            }
            if (goods == cMagicShopGoods_Yellow) {
                sPlayerMgr2->useLiverYellow(0xA);
                return true;
            }
            if (goods != cMagicShopGoods_Purple) return true;
            sPlayerMgr2->useLiverPurple(0xA);
            return true;
        default:
            break;
        }
        return false;
    }
    return true;
}

void NpcShopManMagicCommon::init()
{
    updateModel();
    NpcBase::init();
}

s32 NpcShopManMagicCommon::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    MagicShopGoods goods;
    MagicShopGoods goods2;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (!mTalksAboutGoods) {
            if (branch == 1) {
                s32 blueNum = sPlayerMgr2->getLiverBlueNum();
                s32 blueAndYellowNum = blueNum + sPlayerMgr2->getLiverYellowNum();
                if (sPlayerMgr2->getLiverPurpleNum() + blueAndYellowNum > 0) goto L54;
            } else if (branch == 2) {
                goods = (MagicShopGoods)sMenuMgr->getSellKimoNums(&mSoldNumBlue, &mSoldNumYellow, &mSoldNumPurple);
                if (goods == cMagicShopGoods_Red) return goods;
            }
        } else {
            switch (branch) {
            case 0:
                if (NpcBase::hasBottle()) goto L54;
                break;
            case 1:
                if (NpcBase::hasEmptyBottle()) goto L54;
                break;
            case 2:
                if (pay(false)) goto L54;
                break;
            case 3:
                goods = mGoods;
                if (goods == cMagicShopGoods_Red || goods == cMagicShopGoods_Blue || goods == cMagicShopGoods_Yellow || goods == cMagicShopGoods_Purple) return goods;
                break;
            case 4:
                goods2 = mGoods;
                if (goods2 == cMagicShopGoods_Blue) {
                    if (sPlayerMgr2->getLiverBlueNum() >= 0xA) goto L54;
                } else if (goods2 == cMagicShopGoods_Yellow) {
                    if (sPlayerMgr2->getLiverYellowNum() >= 0xA) goto L54;
                } else if (goods2 == cMagicShopGoods_Purple && sPlayerMgr2->getLiverPurpleNum() >= 0xA) {
                    goto L54;
                }
                break;
            default:
                break;
            }
        }
        return 1;
    }
L54:;
    goods = cMagicShopGoods_Red;
    return goods;
}

// The prices are arguments of the shelves with the potions, which are linked to her.
void NpcShopManMagicCommon::findPrices()
{
    if (mPriceBlue <= 0 || mPriceYellow <= 0 || mPricePurple <= 0) {
        for (s32 i = 0; mLinkCount > i; i++) {
            s16 links = mLinks[i * 3];
            if (links > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
                if (actorBase) {
                    s32 actorId = ((Actor*)actorBase)->getActorId();
                    if (actorId == cActorId_ObjPotShop) {
                        if (((ObjRentalItem*)actorBase)->isBluePot()) mPriceBlue = (u16)actorBase->mArgs[3];
                        if (((ObjRentalItem*)actorBase)->isYellowPot()) mPriceYellow = (u16)actorBase->mArgs[3];
                        if (((ObjRentalItem*)actorBase)->isPurplePot()) mPricePurple = (u16)actorBase->mArgs[3];
                    }
                }
            }
        }
    }
}

void NpcShopManMagicCommon::makeSellOffer()
{
    findPrices();
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        LiverKind soldKind = mSoldKind;
        if (soldKind == cLiverKind_Blue) {
            s32 liverBlueNum = sPlayerMgr2->getLiverBlueNum();
            mRentalPrice = liverBlueNum * (u16)mPriceBlue;
        } else if (soldKind == cLiverKind_Yellow) {
            s32 liverYellowNum = sPlayerMgr2->getLiverYellowNum();
            mRentalPrice = liverYellowNum * (u16)mPriceYellow;
        } else if (soldKind == cLiverKind_Purple) {
            s32 liverPurpleNum = sPlayerMgr2->getLiverPurpleNum();
            mRentalPrice = liverPurpleNum * (u16)mPricePurple;
        }
    }
    u16 rentalPrice = mRentalPrice;
    ShopKind shopKind = mShopKind;
    mGoodsTalker.mItem = mSoldKind;
    mGoodsTalker.mRentalPrice = rentalPrice;
    mGoodsTalker.mPrice = 0;
    mGoodsTalker.mShopKind = shopKind;
    mGoodsTalker.mIsBuying = true;
}

void NpcShopManMagicCommon::onEventCalc(Event* event)
{
    updateShopEvent(event, sMagicShopItems[mGoods], &sPotShopLabel, false);
}

void NpcShopManMagicCommon::initStates()
{
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcShopManMagicBase::enterWait, &NpcShopManMagicBase::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcShopManMagicBase::enterWalk, &NpcShopManMagicBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcShopManMagicBase::enterEvent, &NpcShopManMagicBase::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcShopManMagicBase::enterEventEnd, &NpcShopManMagicBase::executeEventEnd, &NpcShopManMagicBase::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcShopManMagicBase::enterHide, &NpcShopManMagicBase::executeHide, &NpcShopManMagicBase::exitHide);
    mStateMachine.registerState(cState_ShopBaseWait, "cState_ShopBaseWait", &NpcShopManMagicBase::enterShopBaseWait, &NpcShopManMagicBase::executeShopBaseWait, NULL);
    changeState(mFirstState, 0);
}

void NpcShopManMagicCommon::onSpeakStart()
{
    NpcShopManMagicBase::onSpeakStart();
    mSellFrames = 0;
    mIsSellMenuOpen = false;
}

void SellKimo::setPrices(s16 blue, s16 yellow, s16 purple)
{
    mPriceBlue = blue;
    mPriceYellow = yellow;
    mPricePurple = purple;
}

void MenuMgr::setSellKimoPrices(s16 blue, s16 yellow, s16 purple)
{
    SellKimo* sellKimo = mSellKimo;
    if (!sellKimo) return;
    sellKimo->setPrices(blue, yellow, purple);
}

void MenuMgr::openSellKimo()
{
    SellKimo* sellKimo = mSellKimo;
    if (sellKimo && (u8)sellKimo->mState == 0 && (u8)sellKimo->mNextState == 0) sellKimo->mNextState = 1;
}

bool SellKimo::getSoldNums(u8* outBlue, u8* outYellow, u8* outPurple)
{
    void** ptrs = mKimoButtons.mPtrs;
    *outBlue = field<u8>(*ptrs, 0x84);
    *outYellow = field<u8>(ptrs[1], 0x84);
    u8 v = field<u8>(ptrs[2], 0x84);
    *outPurple = v;
    s32 v2 = *outBlue + *outYellow;
    return v + v2 == 0 ? v + v2 : 1;
}

bool MenuMgr::getSellKimoNums(u8* outBlue, u8* outYellow, u8* outPurple)
{
    SellKimo* sellKimo = mSellKimo;
    if (sellKimo) return sellKimo->getSoldNums(outBlue, outYellow, outPurple);
    *outPurple = 0;
    *outYellow = 0;
    *outBlue = 0;
    return false;
}

bool MenuMgr::isSellKimoClosed()
{
    SellKimo* sellKimo = mSellKimo;
    return sellKimo && ((u8)sellKimo->mState != 0 || (u8)sellKimo->mNextState != 0) ? 0 : 1;
}

void NpcShopManMagicCommon::updateNpc()
{
    mStateMachine.execute();
    updateModel();
    updateSubModel(0);
    NpcShopManMagicBase::updateNpc();
}

void NpcShopManMagicBase::updateNpc()
{
    if (mShopEventState == cShopEventState_Start) {
        mShopEventState = cShopEventState_Talk;
        s16 links = mLinks[0];
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) {
                s32 actorId = ((Actor*)actorBase)->getActorId();
                if (actorId == cActorId_NpcAttention1) {
                    copy<3>((u8*)actorBase + 0x368, &mGoodsPosition);
                    copy<3>((u8*)actorBase + 0x3D0, &mGoodsPosition);
                }
            }
        }
        mIsTalkRequested = true;
    }
}

void NpcShopManMagicBase::onTalkEnd()
{
    if (!sMenuMgr->isItemTutorialClosed()) sMenuMgr->closeItemTutorial();
    if (mTalksAboutGoods) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            Actor* actor = sActorMgr2->mTable.findById(mGoodsId);
            if (actor) field<u16>(actor, 0x4C8) = 0x1E;
        }
    }
    mShopEventState = cShopEventState_None;
    NpcShopManMagicStateBase::onTalkEnd();
}

bool NpcShopManMagicBase::pay(bool isSale)
{
    s32 hasPaid;
    s32 cost = isSale ? mPrice : mRentalPrice;
    s32 rupeeNum = sPlayerMgr->getRupeeNum();
    if (rupeeNum < cost) {
        hasPaid = 0;
    } else {
        sPlayerMgr->addRupees(-(isSale ? mPrice : mRentalPrice));
        hasPaid = 1;
    }
    return hasPaid;
}

void NpcShopManMagicBase::updateShopEvent(Event* event, s32 getItem, sead::SafeString* label, bool isRental)
{
    s32 option[1];
    bool hasStarted;
    field<s32>(option, 0x0) = (s32)label;
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState == cShopEventState_GetDemo) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!isRental) {
            hasStarted = sPlayerMgr2->startGetDemo((GetItem)getItem, NULL);
        } else {
            hasStarted = sPlayerMgr2->startRentalGetDemo((GetItem)getItem, NULL);
        }
        if (hasStarted) mShopEventState = cShopEventState_None;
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

bool NpcShopManMagicBase::isRentalHalfPrice()
{
    return false;
}

void NpcShopManMagicBase::openItemTutorial(s32 item)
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

bool NpcShopManMagicBase::updateGetDemo()
{
    ShopEventState shopEventState = mShopEventState;
    if (shopEventState != cShopEventState_Talk) return shopEventState == cShopEventState_GetDemo ? 0 : 1;
    mShopEventState = cShopEventState_GetDemo;
    return false;
}

void NpcShopManMagicBase::executeShopBaseWait()
{
    makePlayerLook();
}

bool NpcShopManMagicBase::closeItemTutorial()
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

void NpcShopManMagicBase::setGoods(s32* actorId, sead::Vector3f* position, s32 item, s32 rentalPrice, u16 price)
{
    f32 x;
    s32 rent = rentalPrice;
    bool isHalfPrice = isRentalHalfPrice();
    s32 actorId2 = *actorId;
    if (isHalfPrice) rent = (u32)rent >> 1;
    mGoodsId = actorId2;
    mGoodsPosition.x = position->x;
    mGoodsPosition.y = position->y;
    mGoodsPosition.z = position->z;
    mGoods = (MagicShopGoods)item;
    mRentalPrice = rent;
    mPrice = price;
    ShopKind shopKind = mShopKind;
    mGoodsTalker.mItem = item;
    mGoodsTalker.mRentalPrice = rent;
    mGoodsTalker.mPrice = price;
    mGoodsTalker.mShopKind = shopKind;
    mGoodsTalker.mIsBuying = false;
    mShopEventState = cShopEventState_Start;
}

void NpcShopManMagicBase::enterShopBaseWait()
{
    NpcBase::playAnim(mWaitAnim, -1);
}

void NpcShopManMagicBase::onSpeakStart()
{
    NpcShopManMagicStateBase::onSpeakStart();
    if (mShopEventState != cShopEventState_Talk) {
        mTalksAboutGoods = false;
    } else {
        mTalkEvent.addActiveActor(mGoodsId);
        mIsTutorialClosed = false;
        mTalksAboutGoods = true;
    }
}

NpcShopManMagicBase::NpcShopManMagicBase(ActorParam* param, ShopKind shopKind)
    : NpcShopManMagicStateBase(param, 5, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})),
      mGoodsTalker(this),
      mGoodsId(0),
      mRentalPrice(0),
      mPrice(0),
      mGoods((MagicShopGoods)0xFF),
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

s32 NpcShopManMagicBase::getTalkPosition(sead::Vector3f* out)
{
    return NpcBase::getTalkPosition(out);
}
