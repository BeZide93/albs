#include "Event/AreaEventTalkScripted.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/AreaEventTalk.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/LMS_FlowNode.hpp"
#include "Hud/HangonGauge.hpp"
#include "Hud/KeyIcon.hpp"
#include "Hud/MainGameScene.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_006943BC;
extern s32 data_006943C0;
extern s32 data_006943C4;
extern s32 data_006943C8;
extern s32 data_006943CC;
extern s32 data_006943D0;
extern s32 data_006943D4;
extern s32 data_006943D8;
extern s32 data_006943DC;
extern s32 data_006943E0;
extern s32 data_006943E4;
extern s32 data_006943E8;
extern u8 data_006943EC[];
extern u8 data_006943F4[];

// Removes the bird that took the Sand Rod, together with what it carries. True once that is done.
bool NpcBirdLift::removeIfFinished()
{
    ActorBase* bird;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** actors = sActorMgr2->mTable.mActors;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    if (actors != end) {
        for (;;) {
            ActorBase** found = sActorMgr2->findNextActor(cActorId_NpcBirdLift, actors);
            if (found == end) return false;
            bird = *found;
            if ((u16)bird->mArgs[0] == 2) break;
            actors = &found[1];
            if (actors == end) return false;
        }
        if (bird && field<u8>(bird, 0x883) != 0) {
            s32 itemId = field<s32>(bird, 0x7DC);
            s32 itemIdsEnd = itemId + (field<s32>(bird, 0x7D4) << 2);
            while (itemId != itemIdsEnd) {
                Actor* item = sActorMgr->mTable.findById(field<s32>(field<s32>(itemId, 0x0), 0x0));
                itemId += 4;
                if (item) item->mIsDead = true;
            }
            bird->mIsDead = true;
            return true;
        }
    }
    return false;
}

// Makes the bird that takes the Sand Rod away, above the player.
bool NpcBirdLift::spawnForSandRod()
{
    s32 param[177];
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x = playerPosition->x;
    f32 z = playerPosition->z;
    f32 x2 = playerPosition->y + 1.0f;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_NpcBirdLift);
    ((ActorParam*)param)->mScale.x = 1.0f;
    ((ActorParam*)param)->mScale.y = 1.0f;
    ((ActorParam*)param)->mScale.z = 1.0f;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = x2;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mArgs[0] = 2;
    sActorMgr->requestSpawn(((ActorParam*)param));
    return true;
}

bool AreaEventTalk_::handleTutorialEvent(s32 event)
{
    s32 step = mStep;
    MenuMgr* sMenuMgr2 = sMenuMgr;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (step == event) {
        if (sceneKind != cSceneKind_FileSelect) {
            MainGameScene* mainGameScene = sMenuMgr2->mMainGameScene;
            if (step == 0) {
                if (mainGameScene->mGaugeAnim.isPlaying()) return false;
                if (!mHasGaugeStarted) {
                    mainGameScene->fillGauge();
                    mHasGaugeStarted = true;
                    return false;
                }
                if (!mainGameScene->isGaugeFilled()) return false;
            } else {
                if (step == 1) {
                    if (mainGameScene->mMaskAnim.isPlaying()) return false;
                    mainGameScene->mArrowLoopAnim.play(1.0f);
                    return true;
                }
                if (step != 2 || mainGameScene->mMaskAnim.isPlaying()) return false;
            }
            return true;
        }
    } else {
        if (sceneKind != cSceneKind_FileSelect) {
            MainGameScene* mainGameScene2 = sMenuMgr2->mMainGameScene;
            if (event == 0) {
                mainGameScene2->showGauge();
                u16* p = &sMenuMgr->mFlags;
                *p &= ~0x103;
            } else if (event == 1) {
                mainGameScene2->startGaugeGuide();
            } else if (event == 2) {
                mainGameScene2->endGaugeGuide();
            }
        }
        mStep = event;
    }
    return false;
}

s32 AreaEventTalk_::checkTutorialBranch()
{
    return 0;
}

bool AreaEventTalk_::handleMSGetAfterEvent(s32 event)
{
    if (event == 0) {
        s32 frame = mFrame;
        if (frame == 0) {
            sPlayerMgr->endTelepathy(false);
        } else if (frame == 0x4B) {
            sEventMgr->setFlag(0x186, true);
        }
        s32 frame2 = mFrame;
        if ((u32)frame2 < (u32)mFrameNum) {
            mFrame = frame2 + 1;
            return false;
        }
    }
    return true;
}

s32 AreaEventTalk_::checkMSGetAfterBranch()
{
    return 0;
}

bool AreaEventTalk_::handleCollectSandRodEvent(s32 event)
{
    if (event == 0) {
        s32 step = mStep;
        if (step == 0) {
            mStep = 1;
            NpcBirdLift::spawnForSandRod();
            return false;
        }
        if (step == 1) {
            if (NpcBirdLift::removeIfFinished()) mStep++;
            return false;
        }
    }
    return true;
}

s32 AreaEventTalk_::checkCollectSandRodBranch()
{
    return 0;
}

AreaEventTalk_::AreaEventTalk_(ActorParam* param)
    : AreaEventTalk(param)
{
    mBranchDelegate.mOwner = NULL;
    copy<2>((void*)mBranchDelegate.mFunction, (void*)data_006943EC);
    mEventDelegate.mOwner = NULL;
    copy<2>((void*)mEventDelegate.mFunction, (void*)data_006943F4);
    mStep = -1;
    mHasGaugeStarted = false;
    mFrameNum = 0xC8;
    mFrame = 0;
    unkB20 = 1.0f;
    s32 actorId = getActorId();
    if (actorId != cActorId_AreaEventTalkTutorial) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_AreaEventTalkMSGetAfter) {
            s32 actorId3 = getActorId();
            if (actorId3 == cActorId_AreaEventTalkCollectSandRod) {
                mStep = 0;
                s32 v = data_006943DC;
                s32 v2 = data_006943E0;
                mBranchDelegate.mOwner = this;
                mBranchDelegate.mFunction[0] = v;
                mBranchDelegate.mFunction[1] = v2;
                s32 v3 = data_006943E4;
                s32 v4 = data_006943E8;
                mEventDelegate.mOwner = this;
                mEventDelegate.mFunction[0] = v3;
                mEventDelegate.mFunction[1] = v4;
                mAreaTalkEvent.mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
                mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
                sPlayerMgr->setHeldItemRaised(false);
            }
        } else {
            s32 v7 = data_006943CC;
            s32 v8 = data_006943D0;
            mBranchDelegate.mOwner = this;
            mBranchDelegate.mFunction[0] = v7;
            mBranchDelegate.mFunction[1] = v8;
            s32 v9 = data_006943D4;
            s32 v10 = data_006943D8;
            mEventDelegate.mOwner = this;
            mEventDelegate.mFunction[0] = v9;
            mEventDelegate.mFunction[1] = v10;
            mAreaTalkEvent.mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
            mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
        }
    } else {
        s32 v11 = data_006943BC;
        s32 v12 = data_006943C0;
        mBranchDelegate.mOwner = this;
        mBranchDelegate.mFunction[0] = v11;
        mBranchDelegate.mFunction[1] = v12;
        s32 v13 = data_006943C4;
        s32 v14 = data_006943C8;
        mEventDelegate.mOwner = this;
        mEventDelegate.mFunction[0] = v13;
        mEventDelegate.mFunction[1] = v14;
        mAreaTalkEvent.mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
        mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
    }
}

AreaEventTalk_::~AreaEventTalk_()
{

}

// Darkens everything but the gauge and lets an arrow point at it.
void MainGameScene::startGaugeGuide()
{
    KeyIcon* keys = mKeys[0];
    keys->mParentPane->removeChild(keys->mPane);
    keys->mParentPane->prependChild(keys->mPane);
    mMaskAnim.mLayout = mLayout;
    mMaskAnim.mIndex = 5;
    mMaskAnim.mMode = 0;
    mMaskAnim.play(1.0f);
    mArrowAnim.mLayout = mLayout;
    mArrowAnim.mIndex = 6;
    mArrowAnim.mMode = 0;
    mArrowAnim.play(1.0f);
}

void MainGameScene::fillGauge()
{
    HangonGauge* gauge = mGauge;
    if (!gauge->mIsActive) {
        gauge->reset();
        gauge->mAppearAnim.play(1.0f);
        gauge->mIsActive = true;
    }
}

void MainGameScene::endGaugeGuide()
{
    mMaskAnim.mLayout = mLayout;
    mMaskAnim.mIndex = 5;
    mMaskAnim.mMode = 2;
    mMaskAnim.play(1.0f);
    mArrowAnim.mLayout = mLayout;
    mArrowAnim.mIndex = 6;
    mArrowAnim.mMode = 2;
    mArrowAnim.play(1.0f);
    mArrowLoopAnim.stop();
}

void MainGameScene::showGauge()
{
    mGaugeFlags |= 4;
    mGaugeAnim.play(1.0f);
}

sead::SafeString* AreaEventTalk_::getEventPlayerName()
{
    return &sEmptyString;
}

bool MainGameScene::isGaugeFilled()
{
    return mGauge->mAppearAnim.isPlaying() ^ 1;
}
