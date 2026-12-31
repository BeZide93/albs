#include "Actor/Npc/NpcShadowLink.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShadowLinkStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ShadowLinkRoom.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/Course.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCShadowLinkInfo.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkPractice.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern u8 sPracticeStages[8];
extern u8 sPracticeItems[12];
extern u8 data_00709FD4[];

void ShadowLinkMenu::openShadowLinkInfo()
{
    SRCShadowLinkInfo* shadowLinkInfo = mShadowLinkInfo;
    if (shadowLinkInfo && (u8)shadowLinkInfo->mState == 0 && (u8)shadowLinkInfo->mNextState == 0) shadowLinkInfo->mNextState = 1;
}

void ShadowLinkMenu::closeShadowLinkInfo()
{
    SRCShadowLinkInfo* shadowLinkInfo = mShadowLinkInfo;
    if (!shadowLinkInfo) return;
    shadowLinkInfo->requestOut();
}

bool NpcShadowLink::updateTalkAction(s32 action)
{
    s32 isDone;
    MenuMgr* menuMgr = sMenuMgr;
    if (action == 0) {
        ShadowLinkMenu* shadowLinkMenu = menuMgr->mShadowLinkMenu;
        if (!mIsRecordListOpen) {
            shadowLinkMenu->openRecordList();
            mIsRecordListOpen = true;
        } else if (shadowLinkMenu->isRecordListDone()) {
            isDone = 1;
            mIsRecordListOpen = false;
            return isDone;
        }
    } else {
        if (action != 1) {
            if (action == 2) {
                ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
                if (sShadowLinkMgr2) sShadowLinkMgr2->mOpponent = NULL;
                menuMgr->mShadowLinkMenu->closeShadowLinkInfo();
            }
            return true;
        }
        if ((u8)mStateMachine.mState != cState_SceneChange) changeState(5, 0);
    }
    isDone = 0;
    return isDone;
}

void NpcShadowLink::init()
{
    if (mIsDead) return;
    NpcBase::init();
}

void NpcShadowLink::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcShadowLink::onEnterWait()
{
    if ((u8)mStateMachine.mState != cState_Event) return;
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) sShadowLinkMgr2->setOpponent(mArgs[3]);
    sMenuMgr->mShadowLinkMenu->openShadowLinkInfo();
}

void NpcShadowLink::executeSceneChange()
{
    AnimRequest request;
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mAnim == 1 && !tracks->mIsLoop) {
        f32 frame = tracks->mFrame;
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L3C;
        } else if (frame != tracks->mEndFrame) {
            goto L3C;
        }
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 2;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mAnimator->mTracks->mIsLoop = true;
        mAnimator->mTracks->mSpeed = 1.0f;
    }
L3C:;
    if ((s32)mStateMachine.mTimer == 0x3C) mIsBattleRequested = true;
}

void NpcShadowLink::onEventCalc(Event* event)
{
    TalkActor::onEventCalc(event);
    if (mIsBattleRequested) {
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2 && sShadowLinkMgr2->startBattle(&mPosition, 0)) mIsBattleRequested = false;
    }
}

void NpcShadowLink::enterSceneChange()
{
    AnimRequest request;
    mFlags |= 8;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->mTracks->mIsLoop = false;
    mAnimator->mTracks->mSpeed = 1.0f;
    sPlayerMgr->setFightStance(true);
    sMenuMgr->closeMessage();
    onEnterWait();
}

void NpcShadowLink::initJoints()
{
    mHeadJoint = mModel->findJoint(sNpcShadowLinkHeadJointName);
    mSpineJoint = mModel->findJoint(sNpcShadowLinkSpineJointName);
}

NpcShadowLink::NpcShadowLink(ActorParam* param)
    : NpcShadowLinkStateBase(param, 0, -1, &sNpcShadowLinkModelInfo)
{
    s32 createArg[15];
    sead::Vector3f bodyOffset;
    s32 bd0[1];
    AnimRequest request;
    sead::Heap* oldHeap;
    mAnimatorHeap.mHeap = NULL;
    mIsBattleRequested = false;
    mIsRecordListOpen = false;
    CollisionShape* bodyShape = mBodyShape;
    f32 x = bodyShape->mPosition.x;
    f32 y = bodyShape->mPosition.y;
    mBodyBasePosition.z = bodyShape->mPosition.z;
    mBodyBasePosition.x = x;
    mBodyBasePosition.y = y;
    ShadowLinkList* shadowLinkList = getShadowLinkList();
    if (!shadowLinkList || sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
        mIsDead = true;
        return;
    }
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) {
        s16 args = mArgs[3];
        if ((u32)args < 128) sShadowLinkMgr2->mVisitedRooms[(args >> 5)] = sShadowLinkMgr2->mVisitedRooms[(args >> 5)] | lsl(1, args & 0x1F);
    }
    if (!shadowLinkList->hasEntry(mArgs[3])) {
        mIsDead = true;
    } else {
        mNpcFlags |= 0xC1;
        mShadow = ActorProfile::get(cActorId_PlayerObject)->mShapeTable.createShadow(this, 0);
        field<u16>(bd0, 0x0) = 4;
        mBodyShape->mAttribute = 4;
        bodyOffset.x = 0.0f;
        bodyOffset.y = 0.0f;
        bodyOffset.z = -0.2f;
        rotateY(&bodyOffset, mAngle);
        bodyOffset.setAdd(bodyOffset, mBodyBasePosition);
        CollisionShape* bodyShape2 = mBodyShape;
        bodyShape2->mPosition = bodyOffset;
        mBodyShape->update();
        ModelResource* modelResources = mProfile->mModelResources[0];
        s32 v7 = modelResources->mModels.mPtrNum;
        if (v7 != 0) modelResources = *modelResources->mModels.ptrs();
        new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
        field<s32>(((ModelCreateArg*)createArg), 0x8) = (s32)data_006F5988;
        if (v7 == 0) modelResources = NULL;
        ((ModelCreateArg*)createArg)->mName.mStringTop = (const char*)data_006C57E0;
        ((ModelCreateArg*)createArg)->mModelData = (ModelData*)modelResources;
        ((ModelCreateArg*)createArg)->mSource = NULL;
        ((ModelCreateArg*)createArg)->mSharesMaterials = true;
        ((ModelCreateArg*)createArg)->unk1D = 0;
        ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)createArg)->mFlags = 0;
        ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)createArg)->unk39 = 0xC4;
        ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)createArg)->unk2C = 0;
        ((ModelCreateArg*)createArg)->unk28 = 0;
        ((ModelCreateArg*)createArg)->mModelKind = 1;
        ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
        mModel = actorModel;
        mEventPlayer.mModel = actorModel;
        mAnimatorHeap.create(false);
        sead::Heap* heap = mAnimatorHeap.mHeap;
        if (!heap) {
            oldHeap = (sead::Heap*)1;
        } else {
            oldHeap = sHeapMgr->setCurrentHeap(heap);
        }
        Animator* p = new Animator(3, sEmptyString, 1);
        mAnimator = p;
        PlayerModelResources* modelResources2 = sPlayerObjectMgr->mModelResources;
        (p)->setResource(0, modelResources2->mAnims[0]);
        mAnimator->setResource(1, modelResources2->mAnims[3]);
        mAnimator->setResource(2, modelResources2->mAnims[4]);
        mAnimator->createBuffers(-1, -1, NULL);
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0xA;
        request.mKeepsPrevMoving = false;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        field<s32>(&request, 0x20) = (s32)modelResources2 | 0xFF;
        mAnimator->play(&request);
        mAnimator->mTracks->mIsLoop = true;
        sead::Heap* heap3 = oldHeap;
        mAnimator->mTracks->mSpeed = 1.0f;
        if ((u32)(s32)oldHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
        updateModel();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcShadowLink::enterWait, &NpcShadowLink::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcShadowLink::enterWalk, &NpcShadowLink::executeWalk, NULL);
        mStateMachine.registerState(cState_Event, "cState_Event", &NpcShadowLink::enterEvent, &NpcShadowLink::executeEvent, NULL);
        mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcShadowLink::enterEventEnd, &NpcShadowLink::executeEventEnd, &NpcShadowLink::exitEventEnd);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcShadowLink::enterHide, &NpcShadowLink::executeHide, &NpcShadowLink::exitHide);
        mStateMachine.registerState(cState_SceneChange, "cState_SceneChange", &NpcShadowLink::enterSceneChange, &NpcShadowLink::executeSceneChange, NULL);
        changeState(mFirstState, 0);
        setParam(&sNpcShadowLinkParam);
        mTalkEvent.mBlocksMenu = false;
    }
}

NpcShadowLink::~NpcShadowLink()
{

}

s32 getRandomPracticeStage()
{
    u32 index = sPadMgr->mRandom.getU32(8);
    return sPracticeStages[index];
}

// Full equipment with two random items; only the sand rod is of use in stage 2.
void ShadowLinkEntry::initPractice(s32 stage)
{
    s32 items[7];
    s32 picked;
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    field<s32>(this, 0x10) = 0;
    field<s32>(this, 0x14) = 0;
    field<s32>(this, 0x18) = 0;
    field<s32>(this, 0x1C) = 0;
    field<s32>(this, 0x20) = 0;
    field<s32>(this, 0x24) = 0;
    field<s32>(this, 0x28) = 0;
    field<s32>(this, 0x2C) = 0;
    field<s32>(this, 0x30) = 0;
    field<s32>(this, 0x34) = 0;
    field<s32>(this, 0x38) = 0;
    field<s32>(this, 0x3C) = 0;
    mItemLevelX = 1;
    mItemLevelY = 1;
    mItemX = cShadowLinkItem_None;
    mItemY = cShadowLinkItem_None;
    mIsPractice = true;
    mHasBadgeBee = true;
    mHasBoots = true;
    mHasGanbariPowerUp = true;
    mHasPowerUpSword = true;
    mIsNew = false;
    mRoom = 0x19;
    mMedalNum = 0x32;
    mLife = 0x50;
    mSwordLevel = 3;
    mShieldLevel = 2;
    mClothesLevel = 2;
    if (stage == 2) {
        mItemX = cShadowLinkItem_SandRod;
        mItemLevelX = 2;
    } else {
        u32 index = sPadMgr->mRandom.getU32(0xC);
        u8 itemX = sPracticeItems[index];
        mItemX = (ShadowLinkItem)itemX;
        if (!isShadowLinkItemLevelless((ShadowLinkItem)itemX)) {
            mItemLevelX = 2;
        } else {
            mItemLevelX = 1;
        }
    }
    field<s32>(items, 0x0) = (s32)items + 16;
    field<s32>(items, 0x4) = 0xC;
    field<s32>(items, 0x8) = 0;
    field<s32>(items, 0xC) = 0;
    for (s32 i = 0; i < 0xC; i++) {
        u8 item = sPracticeItems[i];
        if (item != mItemX) {
            s32 num = field<s32>(items, 0xC);
            if (field<s32>(items, 0x4) > num) {
                field<s32>(items, 0xC) = num + 1;
                s32 capacity = field<s32>(items, 0x4);
                s32 position = num + field<s32>(items, 0x8);
                if (capacity <= position) position -= capacity;
                field<u8>(field<s32>(items, 0x0), position) = item;
            }
        }
    }
    u32 pick = sPadMgr->mRandom.getU32(field<s32>(items, 0xC));
    if ((u32)field<s32>(items, 0xC) <= pick) {
        picked = field<s32>(items, 0x0);
    } else {
        s32 capacity2 = field<s32>(items, 0x4);
        s32 position2 = pick + field<s32>(items, 0x8);
        if (capacity2 <= position2) position2 -= capacity2;
        picked = position2 + field<s32>(items, 0x0);
    }
    u8 itemY = field<u8>(picked, 0x0);
    mItemY = (ShadowLinkItem)itemY;
    if (isShadowLinkItemLevelless((ShadowLinkItem)itemY)) {
        mItemLevelY = 1;
    } else {
        mItemLevelY = 2;
    }
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (sMessageMgr2) {
        field<s32>(items, 0x0) = 0;
        field<s32>(items, 0x4) = 0;
        field<s32>(items, 0x8) = 0;
        field<s32>(items, 0xC) = -1;
        if (sMessageMgr2->getMessage((MessageInfo*)items, sPracticeMessageFile, sPracticePlayerNameLabel)) setPlayerName((const char16*)field<s32>(items, 0x0));
        if (sMessageMgr->getMessage((MessageInfo*)items, sPracticeMessageFile, sPracticeUserNameLabel)) setUserName((const char16*)field<s32>(items, 0x0));
    }
}

s32 getShadowLinkBattleStage(s32 room)
{
    s32 stage = 0;
    if ((u32)room < 128) {
        s32 i = 0;
        while (sShadowLinkRooms[i].mRoom != room) {
            i++;
            if (0x1D <= i) return stage;
        }
        stage = data_00709FD4[i * 16];
    }
    return stage;
}

// Where the player appears when the stage is loaded again, if the position is in the current room.
void MapMgr::setReturnPosition(s32 angle, sead::Vector3f* position)
{
    MapRooms* room = mRooms;
    if (room) {
        s16 currentRoom = room->mCurrentRoom;
        room = currentRoom < 0 ? NULL : (MapRooms*)&room->mRooms[currentRoom];
    }
    StageLocation* stageLocation = &sStageMgr->mLocation;
    if (room) {
        f32 x = position->x;
        if (flt((s32)room->mDisposerHeap) <= x && x <= flt(room->mActorParams.mPtrNum)) {
            f32 y = position->y;
            if (flt((s32)room->mPrev) <= y && y <= flt(room->mActorParams.mPtrNumMax)) {
                f32 z = position->z;
                if (flt((s32)room->mNext) <= z && z <= flt((s32)room->mActorParams.mPtrs)) {
                    mHasReturnPosition = true;
                    mReturnPosition.x = position->x;
                    mReturnPosition.y = position->y;
                    mReturnPosition.z = position->z;
                    mReturnAngle = angle;
                    mReturnRoom = (s32)room->mActorParamBuffer[233];
                    mReturnCourse = stageLocation->mCourse;
                    mReturnStage = stageLocation->mStage;
                }
            }
        }
    }
}

// The battle's stage depends on the room; for practice, it is a random one.
bool ShadowLinkMgr::changeToBattle(bool isPractice, s32 room, sead::Vector3f* returnPosition, s32 returnAngle)
{
    s32 location[3];
    sead::Vector3f position;
    s32 randomPracticeStage;
    if (!isPractice) {
        randomPracticeStage = getShadowLinkBattleStage(room);
    } else {
        randomPracticeStage = getRandomPracticeStage();
    }
    s32 stage = randomPracticeStage;
    ((StageLocation*)location)->mEntrance = 0;
    ((StageLocation*)location)->mCourse = cCourse_CrossBattle;
    ((StageLocation*)location)->mStage = stage;
    ((StageLocation*)location)->mHasEntrance = true;
    bool isRequested = sStageMgr->requestChange(((StageLocation*)location), cFaderKind_BattleStart, false);
    if (isRequested) {
        position = *returnPosition;
        if (isPractice) {
            mPracticeEntry.initPractice((u8)stage);
            mOpponent = &mPracticeEntry;
            mPractice = cShadowLinkPractice_Running;
        }
        StageMgr* sStageMgr2 = sStageMgr;
        s32 returnStage = sStageMgr2->mLocation.mStage;
        mReturnLocation.mCourse = sStageMgr2->mLocation.mCourse;
        mReturnLocation.mStage = returnStage;
        mReturnLocation.mEntrance = -1;
        mReturnLocation.mHasEntrance = false;
        sMapMgr->setReturnPosition(returnAngle, &position);
        isRequested = true;
    }
    return isRequested;
}

void ShadowLinkMgr::setOpponent(s32 room)
{
    mOpponent = findEntry(room);
}

bool ShadowLinkMgr::startBattle(sead::Vector3f* returnPosition, s32 returnAngle)
{
    ShadowLinkEntry* opponent = mOpponent;
    s32 room = 0;
    if (opponent) {
        room = opponent->mRoom;
        if (room < 0) room = 0;
    }
    return changeToBattle(false, room, returnPosition, returnAngle);
}

ShadowLinkEntry* ShadowLinkList::findEntry(s32 room)
{
    for (s32 i = 0; i != 0x14; i++) {
        if (mEntries[i].mRoom == room) return &mEntries[i];
    }
    return NULL;
}

bool ShadowLinkList::hasEntry(s32 room)
{
    s32 isFound;
    s32 i = 0;
    while (mEntries[i].mRoom != room) {
        i++;
        if (i != 0x14) continue;
    LE:;
        isFound = 0;
        return isFound;
    }
    if (!&mEntries[i]) goto LE;
    isFound = 1;
    return isFound;
}

bool NpcShadowLink::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 waitTime = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)waitTime >> 16;
                    if ((s32)((u32)waitTime >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcShadowLink::enterWait()
{
    s32 waitTime;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitTime = 0;
    } else {
        waitTime = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitTime;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcShadowLink::executeWait()
{
    updateWait(true);
}
