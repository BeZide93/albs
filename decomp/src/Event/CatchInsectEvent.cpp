#include "Event/CatchInsectEvent.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/ObjFairyKind.hpp"
#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Event/FlowEvent.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Event/MessageEvent.hpp"
#include "Gfx/Shadow.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern s32 data_0069B418;
extern s32 data_0069B41C;
extern s32 data_0069B420;
extern s32 data_0069B424;
extern u8 data_0069B428[];

void CatchInsectEvent::start()
{
    unk2D4 = 0;
    unk2D5 = 0;
    FlowEvent::start();
}

void PlayerMgr::addFairy()
{
    mPlayer->mItems.addFairy();
}

void PlayerMgr::addHeart()
{
    mPlayer->mItems.addHeart();
}

void PlayerMgr::addAppleRed()
{
    mPlayer->mItems.addAppleRed();
}

void PlayerMgr::addAppleGreen()
{
    mPlayer->mItems.addAppleGreen();
}

CatchInsectEvent::~CatchInsectEvent()
{

}

// 1 puts it into a bottle, 2 lets it go.
bool CatchInsectEvent::onFlowEvent(s32 kind)
{
    s32 angle;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (kind == 1) {
        if (mContent == cBottleContent_Bee) sPlayerMgr2->addBee();
        if (mContent == cBottleContent_GoldenBee) sPlayerMgr->setWaitingItem(0x34);
        if (mContent == cBottleContent_Fairy) sPlayerMgr->addFairy();
        if (mContent == cBottleContent_Heart) sPlayerMgr->addHeart();
        if (mContent == cBottleContent_AppleRed) sPlayerMgr->addAppleRed();
        if (mContent == cBottleContent_AppleGreen) sPlayerMgr->addAppleGreen();
    } else if (kind == 2) {
        if (mContent == cBottleContent_Bee) EnemyBee::spawn(sPlayerMgr2->mPlayerPosition, 3, 0, 0);
        if (mContent == cBottleContent_GoldenBee) EnemyBee::spawn(sPlayerMgr->mPlayerPosition, 3, 1, 0);
        if (mContent == cBottleContent_Fairy) {
            PlayerMgr* sPlayerMgr3 = sPlayerMgr;
            angle = *sPlayerMgr3->mPlayerAngle;
            ObjFairy::spawn(sPlayerMgr3->mPlayerPosition, &angle, cObjFairyKind_Release, -1);
        }
        BottleContent content = mContent;
        if (content == cBottleContent_Heart || content == cBottleContent_AppleRed || content == cBottleContent_AppleGreen) PickupItem::letGo(&mItemId);
    }
    return true;
}

s32 CatchInsectEvent::evaluateBranch(s32 branchNum, s32 branch)
{
    if (branch == 0) {
        BottleContent content = mContent;
        if (content == cBottleContent_Bee) return 0;
        if (content != cBottleContent_Fairy) {
            if (content == cBottleContent_GoldenBee) return 2;
            return 3;
        }
    } else {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (branch == 1) {
            if (sPlayerMgr2->hasBottle()) return 0;
        } else if (branch == 2) {
            if (sPlayerMgr2->hasEmptyBottle()) return 0;
        } else {
            if (branch != 3) return 0;
            BottleContent content2 = mContent;
            if (content2 == cBottleContent_Heart) return 0;
            if (content2 != cBottleContent_AppleRed) {
                if (content2 == cBottleContent_AppleGreen) return 2;
                return 0;
            }
        }
    }
    return 1;
}

CatchInsectEvent::CatchInsectEvent()
    : MessageEvent(sEmptyString, 0, 0xB, true)
{
    mContent = cBottleContent_Empty;
    mItemId = 0;
    unk2D4 = 0;
    unk2D5 = 0;
    mBranchDelegate.mOwner = NULL;
    copy<2>((void*)mBranchDelegate.mFunction, (void*)data_0069B428);
    s32 v2 = data_0069B418;
    s32 v = data_0069B41C;
    mActionDelegate.mOwner = this;
    mActionDelegate.mFunction[0] = v2;
    mActionDelegate.mFunction[1] = v;
    s32 v3 = data_0069B420;
    mBranchDelegate.mFunction[1] = data_0069B424;
    mBranchDelegate.mOwner = this;
    mBranchDelegate.mFunction[0] = v3;
    mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    mFlowPlayer.mEventHandler = &mActionDelegate;
}

void PlayerMgr::addBee()
{
    mPlayer->mItems.addBee();
}

void PlayerMgr::setWaitingItem(u8 item)
{
    mStateMgr->mWaitingItem = item;
}

void PickupItem::letGo(s32* id)
{
    s32 id2 = *id;
    if (id2 == 0) return;
    Actor* actor = sActorMgr->mTable.findById(id2);
    PickupItem* pickupItem = sead::DynamicCast<PickupItem>(actor);
    if (pickupItem) {
        ActorModel* model = pickupItem->mModel;
        pickupItem->mNetState = 0;
        Shadow* shadow = pickupItem->mShadow;
        if (model && shadow) {
            model->setVisible(true);
            shadow->setVisible(true);
        }
    }
}

bool PlayerMgr::hasEmptyBottle()
{
    return mPlayer->mItems.hasEmptyBottle();
}

bool PlayerMgr::hasBottle()
{
    return mPlayer->mItems.hasBottle();
}
