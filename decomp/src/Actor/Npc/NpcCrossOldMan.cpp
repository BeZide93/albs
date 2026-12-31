#include "Actor/Npc/NpcCrossOldMan.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcCrossOldManStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ShadowLinkRoom.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/SRCSetting.hpp"
#include "Menu/SRCSettingBottom.hpp"
#include "Menu/SRCSettingTop.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Message/MessageWriterInsert.hpp"
#include "Minigame/ShadowLinkBattle.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/CrossThread.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkListSaveData.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Net/ShadowLinkMgrOpponent.hpp"
#include "Net/ShadowLinkPacket.hpp"
#include "Net/ShadowLinkPractice.hpp"
#include "Net/ShadowLinkRegisterState.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStaffrollParts.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays18.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ShadowLinkMenu::openSettingBottom()
{
    SRCSettingBottom* settingBottom = mSettingBottom;
    if (settingBottom && (u8)settingBottom->mState == 0 && (u8)settingBottom->mNextState == 0 && !sFaderMgr->isFading()) mSettingBottom->mNextState = 1;
}

void ShadowLinkMenu::openSetting(SRCSetting* setting)
{
    SRCSettingTop* settingTop = mSettingTop;
    if (!settingTop) return;
    settingTop->open(setting);
}

void ShadowLinkMenu::closeSettingBottom()
{
    SRCSettingBottom* settingBottom = mSettingBottom;
    if (settingBottom && (u8)settingBottom->mState == 3) {
        settingBottom = (SRCSettingBottom*)(u8)settingBottom->mNextState;
        if ((u32)(s32)settingBottom == (u32)3) {
            settingBottom = (SRCSettingBottom*)sFaderMgr->isFading();
            if (!settingBottom) mSettingBottom->requestOut();
        }
    }
}

// The packet has to stay where it is until the thread is done.
void CrossMgr::requestRegister(ShadowLinkPacket* packet)
{
    CrossThread* thread = mThread;
    if (thread) {
        s32 state = thread->mState;
        if (state != 3 && state != 4 && state != 0) return;
    }
    mRegisterResult = 1;
    mPacketToSend = packet;
    if (thread) {
        sead::Heap* heap = mHeap;
        heap->freeAll();
    }
    CrossThread* p = new (mHeap, 4) CrossThread(mHeap, this);
    mThread = p;
    field<u8>(p, 0x90) = 2;
    CrossThread* thread2 = mThread;
    thread2->start();
}

bool NpcCrossOldMan::updateTalkAction(s32 action)
{
    ShadowLinkMenu* shadowLinkMenu;
    ShadowLinkMgr* sShadowLinkMgr2;
    u8 registerStep;
    MenuMgr* menuMgr = sMenuMgr;
    switch (action) {
    case 0:
        mSetting.mResult = 0;
        mSetting.mPacket.setFromPlayer();
        sMenuMgr->mShadowLinkMenu->openSetting(&mSetting);
        return true;
    case 1:
        shadowLinkMenu = menuMgr->mShadowLinkMenu;
        if (!mIsRecordListOpen) {
            shadowLinkMenu->openRecordList();
            mIsRecordListOpen = true;
        } else if (shadowLinkMenu->isRecordListDone()) {
            mIsRecordListOpen = false;
            return true;
        }
        break;
    case 2:
        if ((u8)mStateMachine.mState != cState_WaitFight) changeState(5, 0);
        break;
    case 3:
        sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) sShadowLinkMgr2->mNewNum = 0;
        unk994 = 0;
        return true;
    case 4:
        menuMgr->mShadowLinkMenu->openSettingBottom();
        return true;
    case 5:
        menuMgr->mShadowLinkMenu->closeSettingBottom();
        return true;
    case 6:
        registerStep = mRegisterStep;
        if (registerStep == 0) {
            menuMgr->startSaveIcon(data_006A69B8);
            mRegisterStep = 1;
        } else {
            if (registerStep == 1) {
                if (sEventMgr->isFlagOn(0x386)) {
                    mIsFirstRegistration = false;
                } else {
                    mIsFirstRegistration = true;
                    sEventMgr->setFlag(0x386, true);
                }
                ShadowLinkMgr* sShadowLinkMgr3 = sShadowLinkMgr;
                if (sShadowLinkMgr3 && sShadowLinkMgr3->registerOwn(&mSetting.mPacket, mArgs[3])) {
                    mNeedsRegistration = false;
                } else {
                    mNeedsRegistration = true;
                }
                mRegisterStep = 2;
                return false;
            }
            if (registerStep != 2 || !mNeedsRegistration) return true;
        }
        break;
    case 7:
        if (mRegisterStep == 2) {
            menuMgr->endSaveIcon();
            mRegisterStep = 3;
        } else if (!menuMgr->isSaveIconShown()) {
            mRegisterStep = 0;
            return true;
        }
        break;
    default:
        return true;
    }
    return false;
}

// Answers the questions of the conversation; -1 waits for the answer.
s32 NpcCrossOldMan::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    ShadowLinkMgr* sShadowLinkMgr8;
    ShadowLinkMgr* sShadowLinkMgr9;
    ShadowLinkMgr* sShadowLinkMgr10;
    ShadowLinkPractice practice;
    s32 answer;
    ShadowLinkMgr* sShadowLinkMgr11;
    ShadowLinkMgr* sShadowLinkMgr2;
    ShadowLinkMgr* sShadowLinkMgr3;
    SceneMgr* sSceneMgr2;
    ShadowLinkMgr* sShadowLinkMgr4;
    u8 result;
    ShadowLinkMgr* sShadowLinkMgr5;
    bool isRegistered;
    ShadowLinkMgr* sShadowLinkMgr7;
    ShadowLinkRegisterState registerState;
    switch (branch) {
    case 0:
        sShadowLinkMgr2 = sShadowLinkMgr;
        if (!sShadowLinkMgr2 || sShadowLinkMgr2->getMedalNum() < 0x32) return 0;
        return 1;
    case 1:
        sShadowLinkMgr3 = sShadowLinkMgr;
        if (!sShadowLinkMgr3 || sShadowLinkMgr3->mNewNum <= 0) return 0;
        return 1;
    case 2:
        sSceneMgr2 = sSceneMgr;
        if (sSceneMgr2->mSettings.mUserName.mIsNgUserName) return 1;
        if (sSceneMgr2->mSettings.mIsStreetPassRestricted) goto L56;
        if (sSceneMgr2->mSettings.mIsEulaAgreed) return 0;
        break;
    case 3:
        sShadowLinkMgr4 = sShadowLinkMgr;
        if (!sShadowLinkMgr4 || !sShadowLinkMgr4->isRegistered()) return 0;
        return 1;
    case 4:
        result = mSetting.mResult;
        if (result == 1) return 0;
        if (result != 2) return -1;
        sShadowLinkMgr5 = sShadowLinkMgr;
        if (sShadowLinkMgr5) {
            isRegistered = sShadowLinkMgr5->isRegistered();
            ShadowLinkMgr* sShadowLinkMgr6 = sShadowLinkMgr;
            if (isRegistered) {
                if (memcmp(&mSetting.mPacket, sShadowLinkMgr6->getOwnPacket(), 0x3C) != 0) goto L56;
                return 1;
            }
            if (sShadowLinkMgr6 && sShadowLinkMgr6->func_005844C4()) goto L56;
        }
        break;
    case 5:
        if (!mIsFirstRegistration) return 1;
        return 0;
    case 6:
        sShadowLinkMgr7 = sShadowLinkMgr;
        if (!sShadowLinkMgr7) return 0;
        registerState = sShadowLinkMgr7->mRegisterState;
        if (registerState == cShadowLinkRegisterState_Done) {
            sShadowLinkMgr7->mRegisterState = cShadowLinkRegisterState_Ready;
            return 0;
        }
        if (registerState != cShadowLinkRegisterState_Failed) return -1;
        sShadowLinkMgr7->mRegisterState = cShadowLinkRegisterState_Ready;
        return 1;
    case 7:
        if (unk994 == 0) return 1;
        unk994 = 0;
        return 0;
    case 8:
        sShadowLinkMgr8 = sShadowLinkMgr;
        if (!sShadowLinkMgr8 || !sShadowLinkMgr8->hasNewEntries()) return 0;
        return 1;
    case 9:
        sShadowLinkMgr9 = sShadowLinkMgr;
        if (!sShadowLinkMgr9 || !sShadowLinkMgr9->hasEntries()) return 0;
        return 1;
    case 10:
        sShadowLinkMgr10 = sShadowLinkMgr;
        if (!sShadowLinkMgr10) return 0;
        practice = sShadowLinkMgr10->mPractice;
        if (practice == cShadowLinkPractice_Draw) {
            sShadowLinkMgr10->mPractice = cShadowLinkPractice_None;
            return 1;
        }
        sShadowLinkMgr10->mPractice = cShadowLinkPractice_None;
        if (practice != cShadowLinkPractice_Won) return 0;
        answer = 2;
        return answer;
    case 11:
        sShadowLinkMgr11 = sShadowLinkMgr;
        if (sShadowLinkMgr11 && sShadowLinkMgr11->isRegistered()) return 1;
        return 0;
    default:
        return 0;
    }
    return 3;
L56:;
    answer = 2;
    return answer;
}

void NpcCrossOldMan::updateNpc()
{
    if (mNeedsRegistration) {
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2 && sShadowLinkMgr2->registerOwn(&mSetting.mPacket, mArgs[3])) mNeedsRegistration = false;
    }
    mStateMachine.execute();
    updateModel();
    updateSubModel(0);
}

void NpcCrossOldMan::executeWaitFight()
{
    AnimRequest request;
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mAnim == 3 && !tracks->mIsLoop) {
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
        request.mTrackBuffer[0].mAnim = 4;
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

void NpcCrossOldMan::onEventCalc(Event* event)
{
    s32 returnPosition[4];
    f32 x;
    TalkActor::onEventCalc(event);
    if (mIsBattleRequested) {
        s32 y = bits(mPosition.y);
        s32 z = bits(mPosition.z);
        field<s32>(returnPosition, 0x0) = bits(mPosition.x);
        field<s32>(returnPosition, 0x4) = y;
        field<s32>(returnPosition, 0x8) = z;
        field<f32>(returnPosition, 0x8) = flt(z) + 1.5f;
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2 && sShadowLinkMgr2->startPractice((sead::Vector3f*)returnPosition, (s32)(s32)0x80000000)) mIsBattleRequested = false;
    }
    if (mIsForceTalkRequested && startTalk(&sNpcCrossOldManForceTalkLabel)) mIsForceTalkRequested = false;
}

void NpcCrossOldMan::enterWaitFight()
{
    AnimRequest request;
    mFlags |= 8;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = 3;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->mTracks->mIsLoop = false;
    mAnimator->mTracks->mSpeed = 1.0f;
    mIsSubModelHidden = true;
    ActorModel* subModel = mSubModel;
    if (subModel) subModel->setVisible(false);
    sPlayerMgr->setFightStance(true);
    sMenuMgr->closeMessage();
}

void NpcCrossOldMan::initJoints()
{
    mHeadJoint = mModel->findJoint(sNpcCrossOldManHeadJointName);
    mSpineJoint = mModel->findJoint(sNpcCrossOldManSpineJointName);
}

void NpcCrossOldMan::initModelMaterial()
{
    NpcBase::initModelMaterial();
    s32 groundMaterial = mModel->getGroundMaterial();
    mSubModel->setGroundMaterial(groundMaterial);
    s32 groundKind = mModel->getGroundKind();
    mSubModel->setGroundKind(groundKind);
}

NpcCrossOldMan::NpcCrossOldMan(ActorParam* param)
    : NpcCrossOldManStateBase(param, 0, -1, &sNpcCrossOldManModelInfo)
{
    sead::Vector3f bodyOffset;
    s32 createArg[15];
    f32 x;
    s32 v = 1;
    mRegisterStep = 0;
    mAnimatorHeap.mHeap = NULL;
    mIsBattleRequested = false;
    mIsForceTalkRequested = false;
    mIsFirstRegistration = false;
    mNeedsRegistration = false;
    unk994 = v;
    mIsRecordListOpen = false;
    mSetting.mResult = 0;
    mSetting.mPacket.mBits = 0;
    field<s32>(this, 0x9A0) = 0;
    field<s32>(this, 0x9A4) = 0;
    field<s32>(this, 0x9A8) = 0;
    field<s32>(this, 0x9AC) = 0;
    field<s32>(this, 0x9B0) = 0;
    field<s32>(this, 0x9B4) = 0;
    field<s32>(this, 0x9B8) = 0;
    field<s32>(this, 0x9BC) = 0;
    field<s32>(this, 0x9C0) = 0;
    field<s32>(this, 0x9C4) = 0;
    field<s32>(this, 0x9C8) = 0;
    field<s32>(this, 0x9CC) = 0;
    mSetting.mPacket.mVersionFlags = 0;
    mSetting.mPacket.mCrc = 0;
    mBodyBasePosition = mBodyShape->mPosition;
    if (!getShadowLinkList()) {
        mIsDead = v;
    } else {
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            sShadowLinkMgr2->requestReceive();
            if (sShadowLinkMgr->mPractice != cShadowLinkPractice_None) mIsForceTalkRequested = v;
        }
        if (sEventMgr->isFlagOn(0x389) || !sEventMgr->isFlagOn(0x386)) unk994 = 0;
        mNpcFlags |= 0x81;
        bodyOffset.x = 0.0f;
        bodyOffset.y = 0.0f;
        bodyOffset.z = -0.1f;
        rotateY(&bodyOffset, mAngle);
        bodyOffset.setAdd(bodyOffset, mBodyBasePosition);
        CollisionShape* bodyShape = mBodyShape;
        bodyShape->mPosition = bodyOffset;
        mBodyShape->update();
        ModelResource* modelResources = mProfile->mModelResources[0];
        s32 v10 = modelResources->mModels.mPtrNum;
        if (v10 != 0) modelResources = *modelResources->mModels.ptrs();
        new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
        field<s32>(((ModelCreateArg*)createArg), 0x8) = (s32)data_006F5988;
        if (v10 == 0) modelResources = NULL;
        ((ModelCreateArg*)createArg)->mName.mStringTop = (const char*)data_006C57E0;
        ((ModelCreateArg*)createArg)->mModelData = (ModelData*)modelResources;
        ((ModelCreateArg*)createArg)->mSource = NULL;
        ((ModelCreateArg*)createArg)->mSharesMaterials = v;
        ((ModelCreateArg*)createArg)->unk1D = 0;
        ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)createArg)->mFlags = 0;
        ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)createArg)->unk39 = 0xC4;
        ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)createArg)->unk2C = 0;
        ((ModelCreateArg*)createArg)->unk28 = 0;
        ((ModelCreateArg*)createArg)->mModelKind = v;
        ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
        mModel = actorModel;
        mEventPlayer.mModel = actorModel;
        createSubModel(3, &sNpcCrossOldManSubModelAnimTable[0], &sNpcCrossOldManSubModelJointName, v, 0);
        mAnimatorHeap.create(false);
        sead::Heap* heap = mAnimatorHeap.mHeap;
        if (heap) v = (s32)sHeapMgr->setCurrentHeap(heap);
        createAnimatorsThunk(3, 2, NULL);
        PlayerModelResources* modelResources2 = sPlayerObjectMgr->mModelResources;
        mAnimator->setResource(3, modelResources2->mAnims[3]);
        mAnimator->setResource(4, modelResources2->mAnims[4]);
        startAnim();
        sead::Heap* oldHeap = (sead::Heap*)v;
        if (v != 1) sHeapMgr->setCurrentHeap(oldHeap);
        updateModel();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 6;
        mStateMachine.initialize(this, 6);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcCrossOldMan::enterWait, &NpcCrossOldMan::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcCrossOldMan::enterWalk, &NpcCrossOldMan::executeWalk, NULL);
        mStateMachine.registerState(cState_Event, "cState_Event", &NpcCrossOldMan::enterEvent, &NpcCrossOldMan::executeEvent, NULL);
        mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcCrossOldMan::enterEventEnd, &NpcCrossOldMan::executeEventEnd, &NpcCrossOldMan::exitEventEnd);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcCrossOldMan::enterHide, &NpcCrossOldMan::executeHide, &NpcCrossOldMan::exitHide);
        mStateMachine.registerState(cState_WaitFight, "cState_WaitFight", &NpcCrossOldMan::enterWaitFight, &NpcCrossOldMan::executeWaitFight, NULL);
        changeState(mFirstState, 0);
        setParam(&sNpcCrossOldManParam);
    }
}

NpcCrossOldMan::~NpcCrossOldMan()
{

}

void ShadowLinkSaveData::set(ShadowLinkEntry* entry)
{
    setProfile(entry);
    mRoom = (u8)entry->mRoom;
    s32 flags = 0x1000 & entry->mHasPowerUpSword << 0xC | mFlags & ~0x1000;
    mFlags = flags;
    s32 flags2 = flags & ~0x2000 | 0x2000 & entry->mHasGanbariPowerUp << 0xD;
    mFlags = flags2;
    s32 flags3 = flags2 & ~0x4000 | 0x4000 & entry->mIsNew << 0xE;
    mFlags = flags3;
    mFlags = flags3 & ~0x8000 | 0x8000 & entry->mHasBadgeBee << 0xF;
}

void ShadowLinkPacket::setFromPlayer()
{
    ShadowLinkItem itemX = cShadowLinkItem_None;
    ShadowLinkItem itemY = itemX;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        itemX = getShadowLinkItem(sPlayerMgr2->getButtonItem(2));
        itemY = getShadowLinkItem(sPlayerMgr2->getButtonItem(1));
    }
    setFromPlayerWithItems(itemX, itemY);
}

void ShadowLinkPacket::setFromPlayerWithItems(ShadowLinkItem itemX, ShadowLinkItem itemY)
{
    s32 playerName[11];
    s32 wSafeString[2];
    s32 playerNameString[2];
    s32 clothesBits;
    s32 swordBits;
    s32 shieldBits;
    mBits = 0;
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
    mVersionFlags = 0;
    mCrc = 0;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        field<u16>(this, 0x34) = 3;
        s32 specialMoveLevel = sPlayerMgr2->getItemLevel(0x2C);
        s32 versionFlags = mVersionFlags;
        mVersionFlags = specialMoveLevel == 3 ? versionFlags | 0x20000000 : versionFlags & ~0x20000000;
        s32 ganbariLevel = sPlayerMgr2->getItemLevel(0x26);
        s32 versionFlags2 = mVersionFlags;
        mVersionFlags = ganbariLevel != 0 ? versionFlags2 | 0x40000000 : versionFlags2 & ~0x40000000;
        s32 badgeLevel = sPlayerMgr2->getItemLevel(0x21);
        s32 versionFlags3 = mVersionFlags;
        mVersionFlags = badgeLevel != 0 ? versionFlags3 | (s32)0x80000000 : versionFlags3 & 0x7FFFFFFF;
        s32 lifeMax = sPlayerMgr2->getLifeMax();
        mBits = mBits & ~0x1F | (u32)(lifeMax << 0x19) >> 0x1B;
        s32 swordLevel = sPlayerMgr2->getSwordLevel();
        if (swordLevel == 1) {
            swordBits = mBits & ~0x60 | 32;
        } else if (swordLevel == 2) {
            swordBits = mBits & ~0x60 | 64;
        } else {
            u32 bits = mBits;
            swordBits = swordLevel != 3 ? (s32)(bits & ~0x60) : (s32)(bits | 0x60);
        }
        mBits = swordBits;
        s32 shieldLevel = sPlayerMgr2->getItemLevel(1);
        if (shieldLevel == 0) {
            shieldBits = mBits & ~0x180;
        } else {
            s32 oldBits = mBits & ~0x180;
            if (shieldLevel != 3) {
                mBits = oldBits | 128;
                goto L5B;
            }
            shieldBits = oldBits | 0x100;
        }
        mBits = shieldBits;
    L5B:;
        s32 clothesLevel = sPlayerMgr2->getItemLevel(0x1F);
        if (clothesLevel == 3) {
            clothesBits = mBits & ~0x600 | 0x200;
        } else {
            s32 oldBits2 = mBits & ~0x600;
            if (clothesLevel != 4) {
                mBits = oldBits2;
                goto L67;
            }
            clothesBits = oldBits2 | 0x400;
        }
        mBits = clothesBits;
    L67:;
        s32 itemLevelX = getShadowLinkItemLevel(itemX);
        mBits = 0x1800 & itemLevelX << 0xB | mBits & ~0x1800;
        s32 itemLevelY = getShadowLinkItemLevel(itemY);
        mBits = ((0x6000 & itemLevelY << 0xD | mBits & ~0x6000) & ~0xF8000 | 0xF8000 & itemX << 0xF) & ~0x1F00000 | 0x1F00000 & itemY << 0x14;
        s32 bootsLevel = sPlayerMgr2->getItemLevel(32);
        u32 bits2 = mBits;
        mBits = bootsLevel != 0 ? (s32)(bits2 | 0x2000000) : (s32)(bits2 & ~0x2000000);
        ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
        if (sShadowLinkMgr2) {
            s32 medalNum = sShadowLinkMgr2->getMedalNum();
            mBits = mBits & 0x3FFFFFF | medalNum << 0x1A;
        }
        field<s32>(playerName, 0x4) = (s32)playerName + 0xC;
        field<s32>(playerName, 0x8) = 0xB;
        field<u16>(playerName, 0x20) = 0;
        field<u16>(playerName, 0xC) = 0;
        field<s32>(playerName, 0x0) = (s32)data_006F6C58;
        void* p = (void*)field<s32>(playerName, 0x4);
        s32 emptyString = data_00712510;
        field<s32>(((sead::WSafeString*)wSafeString), 0x0) = (s32)data_006F599C;
        ((sead::WSafeString*)wSafeString)->mStringTop = (const char16*)emptyString;
        s32 emptyLength = ((sead::WSafeString*)wSafeString)->calcLength();
        s32 v8 = field<s32>(playerName, 0x8);
        if (v8 <= emptyLength) emptyLength = v8 - 1;
        memcpy(p, (void*)((sead::WSafeString*)wSafeString)->cstr(), emptyLength << 1);
        field<u16>(p, emptyLength * 2) = 0;
        sSaveMgr->getPlayerName((sead::WBufferedSafeString*)playerName);
        mPlayerName[10] = 0;
        const char* p2 = ((sead::SafeString*)playerName)->cstr();
        field<s32>(((sead::WSafeString*)playerNameString), 0x0) = (s32)data_006F599C;
        ((sead::WSafeString*)playerNameString)->mStringTop = (const char16*)p2;
        s32 playerNameLength = ((sead::WSafeString*)playerNameString)->calcLength();
        if (0xB <= playerNameLength) playerNameLength = 0xA;
        memcpy((void*)mPlayerName, (void*)((sead::WSafeString*)playerNameString)->cstr(), playerNameLength << 1);
        mPlayerName[playerNameLength] = 0;
        SceneMgr* sSceneMgr2 = sSceneMgr;
        mUserName[10] = 0;
        field<s32>(playerName, 0x10) = (s32)data_006F599C;
        field<s32>(playerName, 0x14) = (s32)&sSceneMgr2->mSettings.mUserName;
        s32 userNameLength = ((sead::WSafeString*)((s32)playerName + 16))->calcLength();
        if (0xB <= userNameLength) userNameLength = 0xA;
        memcpy((void*)mUserName, (void*)((sead::SafeString*)((s32)playerName + 16))->cstr(), userNameLength << 1);
        mUserName[userNameLength] = 0;
        mIsUserNameBad = sSceneMgr2->mSettings.mUserName.mIsNgUserName;
        mCrc = calcCrc32(this, 0x38, -1);
    }
}

void NpcBase::startAnim()
{
    startAnim(1);
}

// Only a second entry of createAnimators.
void NpcBase::createAnimatorsThunk(u8 tableSize, s32 extraNum, NpcAnimEntry* table)
{
    createAnimators(tableSize, extraNum, table);
}

void ShadowLinkMgr::requestReceive()
{
    if (!mNeedsSave) {
        SaveMgr* sSaveMgr2 = sSaveMgr;
        if ((!sSaveMgr2 || (u32)sSaveMgr2->mState <= 1) && !mIsReceiving) {
            if (mIsLoading) {
                if (!mCrossMgr->isIdle()) goto L2A;
                mIsLoading = false;
            }
            if (!mNeedsLoad) {
                if (mNeedsReceive) return;
                if (mCrossMgr->isIdle() && sSleepMgr->mState == cSleepState_None) {
                    s32 receivableNum = getReceivableNum();
                    mCrossMgr->requestReceive(receivableNum);
                    mIsReceiving = true;
                    return;
                }
            }
        L2A:;
            mNeedsReceive = true;
        }
    }
}

bool ShadowLinkMgr::registerOwn(ShadowLinkPacket* packet, s32 saveEntrance)
{
    bool isStarted;
    if (mRegisterState == cShadowLinkRegisterState_Ready) {
        if (mIsLoading) {
            isStarted = mCrossMgr->isIdle();
            if (!isStarted) return isStarted;
            mIsLoading = false;
        }
        if (!mNeedsLoad && mCrossMgr->isIdle() && sSleepMgr->mState == cSleepState_None) {
            mCrossMgr->requestRegister(packet);
            mSaveEntrance = saveEntrance;
            mRegisterState = cShadowLinkRegisterState_Sending;
            return true;
        }
    }
    isStarted = false;
    return isStarted;
}

bool ShadowLinkMgr::startPractice(sead::Vector3f* returnPosition, s32 returnAngle)
{
    return changeToBattle(true, 0x19, returnPosition, returnAngle);
}

s32 getShadowLinkItemLevel(ShadowLinkItem item)
{
    s32 itemLevel11;
    s32 itemLevel;
    s32 itemLevel2;
    s32 itemLevel3;
    s32 itemLevel4;
    s32 itemLevel5;
    s32 itemLevel6;
    s32 itemLevel7;
    s32 itemLevel8;
    s32 itemLevel9;
    s32 itemLevel10;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        switch (item) {
        case cShadowLinkItem_Bomb:
            itemLevel = sPlayerMgr2->getItemLevel(2);
            if (itemLevel != 1) {
                if (itemLevel != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_Boomerang:
            itemLevel2 = sPlayerMgr2->getItemLevel(3);
            if (itemLevel2 != 1) {
                if (itemLevel2 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_Bow:
            itemLevel3 = sPlayerMgr2->getItemLevel(4);
            if (itemLevel3 != 1) {
                if (itemLevel3 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_Hammer:
            itemLevel4 = sPlayerMgr2->getItemLevel(6);
            if (itemLevel4 != 1) {
                if (itemLevel4 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_SandRod:
            itemLevel5 = sPlayerMgr2->getItemLevel(7);
            if (itemLevel5 != 1) {
                if (itemLevel5 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_FireRod:
            itemLevel6 = sPlayerMgr2->getItemLevel(8);
            if (itemLevel6 != 1) {
                if (itemLevel6 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_IceRod:
            itemLevel7 = sPlayerMgr2->getItemLevel(9);
            if (itemLevel7 != 1) {
                if (itemLevel7 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_TornadeRod:
            itemLevel8 = sPlayerMgr2->getItemLevel(0xA);
            if (itemLevel8 != 1) {
                if (itemLevel8 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_HookShot:
            itemLevel9 = sPlayerMgr2->getItemLevel(0xB);
            if (itemLevel9 != 1) {
                if (itemLevel9 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_Kandelaar:
            itemLevel10 = sPlayerMgr2->getItemLevel(0xC);
            if (itemLevel10 != 1) {
                if (itemLevel10 != 3) return 1;
                return 2;
            }
            break;
        case cShadowLinkItem_InsectNet:
            itemLevel11 = sPlayerMgr2->getItemLevel(0xD);
            if (itemLevel11 != 1) {
                if (itemLevel11 == 3) return 2;
                return 1;
            }
            break;
        case cShadowLinkItem_None: default:
            return 1;
        }
        return 0;
    }
    return 1;
}

bool isShadowLinkItemLevelless(ShadowLinkItem item)
{
    switch (item) {
    case cShadowLinkItem_Bomb: case cShadowLinkItem_Boomerang: case cShadowLinkItem_Bow: case cShadowLinkItem_Hammer: case cShadowLinkItem_SandRod: case cShadowLinkItem_FireRod: case cShadowLinkItem_IceRod: case cShadowLinkItem_TornadeRod: case cShadowLinkItem_HookShot: case cShadowLinkItem_Kandelaar: case cShadowLinkItem_InsectNet:
        return false;
    case cShadowLinkItem_None: default:
        return true;
    }
}

ShadowLinkItem getShadowLinkBottleItem(s32 bottle)
{
    s32 result = (s32)sPlayerMgr;
    if (result != 0) {
        switch (((PlayerMgr*)result)->getBottleContent(bottle)) {
        case 0:
            result = 0xD;
            break;
        case 1:
            return cShadowLinkItem_PotionRed;
        case 2:
            return cShadowLinkItem_PotionBlue;
        case 3:
            return cShadowLinkItem_PotionPurple;
        case 4:
            return cShadowLinkItem_PotionYellow;
        case 5:
            return cShadowLinkItem_Fairy;
        case 6:
            return cShadowLinkItem_Bee;
        case 7:
            return cShadowLinkItem_GoldenBee;
        case 8:
            return cShadowLinkItem_Heart;
        case 9:
            return cShadowLinkItem_AppleRed;
        case 10:
            return cShadowLinkItem_AppleGreen;
        case 11:
            return cShadowLinkItem_Message;
        case 12:
            return cShadowLinkItem_Milk;
        case 13:
            return cShadowLinkItem_MilkMatured;
        default:
            return cShadowLinkItem_None;
        }
    }
    return (ShadowLinkItem)result;
}

ShadowLinkItem getShadowLinkItem(s32 item)
{
    switch (item + 1) {
    case 3:
        return cShadowLinkItem_Bomb;
    case 4:
        return cShadowLinkItem_Boomerang;
    case 5:
        return cShadowLinkItem_Bow;
    case 7:
        return cShadowLinkItem_Hammer;
    case 8:
        return cShadowLinkItem_SandRod;
    case 9:
        return cShadowLinkItem_FireRod;
    case 10:
        return cShadowLinkItem_IceRod;
    case 11:
        return cShadowLinkItem_TornadeRod;
    case 12:
        return cShadowLinkItem_HookShot;
    case 13:
        return cShadowLinkItem_Kandelaar;
    case 14:
        return cShadowLinkItem_InsectNet;
    case 15:
        return cShadowLinkItem_HintGlasses;
    case 17:
        return cShadowLinkItem_EscapeFruit;
    case 18:
        return cShadowLinkItem_StopFruit;
    case 19:
        return getShadowLinkBottleItem(0);
    case 20:
        return getShadowLinkBottleItem(1);
    case 21:
        return getShadowLinkBottleItem(2);
    case 22:
        return getShadowLinkBottleItem(3);
    case 23:
        return getShadowLinkBottleItem(4);
    case 0: case 1: case 2: case 6: case 16: default:
        return cShadowLinkItem_None;
    }
}

ShadowLinkList* getShadowLinkList()
{
    ShadowLinkList* sShadowLinkMgr2 = sShadowLinkMgr;
    if (!sShadowLinkMgr2) {
        sShadowLinkMgr2 = sFileSelectShadowLinks;
        if (!sShadowLinkMgr2) sShadowLinkMgr2 = sStaffrollShadowLinks;
    }
    return sShadowLinkMgr2;
}

bool ShadowLinkList::hasEntries()
{
    for (s32 i = 0; i != 0x14; i++) {
        if (mEntries[i].mRoom >= 0) return true;
    }
    return false;
}

ShadowLinkPacket* ShadowLinkMgr::getOwnPacket()
{
    return &mCrossMgr->mOwnPacket.mPacket;
}

s32 ShadowLinkMgr::getMedalNum()
{
    s32 num = 0;
    s32 i = 0;
    do {
        s32 bitNum = sead::BitFlagUtil::countOnBit(mMedals[i]);
        i++;
        num += bitNum;
    } while ((u32)i < 2);
    s32 medalNum = num;
    if (num < 0) {
        medalNum = 0;
    } else if (medalNum > 0x32) {
        medalNum = 0x32;
    }
    return medalNum;
}

bool ShadowLinkMgr::func_005844C4()
{
    CrossOwnState state = mCrossMgr->mOwnPacket.mState;
    return state != cCrossOwnState_Registered && state != cCrossOwnState_Error && state != (CrossOwnState)4 ? 0 : 1;
}

void ShadowLinkMgr::save(ShadowLinkListSaveData* out)
{
    s32 i = 0;
    s32 index = i;
    do {
        out->mEntries[i].set(&mEntries[index]);
        index++;
        i++;
    } while (index != 0x14);
    out->mReceivedNum = mReceivedNum;
    out->mMadeUpNum = mMadeUpNum;
    out->mNewNum = mNewNum;
}

s32 ShadowLinkMgr::getReceivableNum()
{
    RoomRingBuffer rooms;
    s32 roomBuffer[128];
    rooms.mFirst = 0;
    rooms.mNum = 0;
    rooms.mCapacity = 128;
    rooms.mRooms = (s32*)roomBuffer;
    getFreeRooms(&rooms);
    s32 receivableNum = 0;
    s32 index = receivableNum;
    do {
        ShadowLinkEntry* entry = &mEntries[index];
        index++;
        if (entry->mRoom < 0) receivableNum++;
    } while (index != 0x14);
    s32 roomNum = rooms.mNum;
    if (receivableNum >= roomNum) receivableNum = roomNum;
    return receivableNum;
}

EnemyShadowLink* ShadowLinkMgr::getShadowLink()
{
    ShadowLinkBattle* battle = mBattle;
    if (!battle) return (EnemyShadowLink*)battle;
    return battle->getShadowLink();
}

// Rooms that were visited, plus the first five as the number of shadow Links grows.
void ShadowLinkMgr::getFreeRooms(RoomRingBuffer* out)
{
    s32 capacity;
    s32 position;
    s32 linkNum = mReceivedNum + mMadeUpNum;
    for (s32 i = 0; i < 0x1D; i++) {
        s32 room = sShadowLinkRooms[i].mRoom;
        if (!hasEntry(room)) {
            if ((s32)(mVisitedRooms[(room >> 5)] & lsl(1, room & 0x1F)) == 0) {
                if (i >= 5 || i < linkNum) goto L39;
                s32 num = out->mNum;
                capacity = out->mCapacity;
                if (capacity <= num) goto L39;
                out->mNum = num + 1;
                position = out->mFirst + num;
                if (capacity > position) goto L37;
            } else {
                s32 num2 = out->mNum;
                capacity = out->mCapacity;
                if (num2 >= capacity) goto L39;
                out->mNum = num2 + 1;
                position = num2 + out->mFirst;
                if (position < capacity) goto L37;
            }
            position -= capacity;
        L37:;
            out->mRooms[position] = room;
        }
    L39:;
    }
}

bool ShadowLinkList::hasNewEntries()
{
    for (s32 i = 0; i != 0x14; i++) {
        if (mEntries[i].mRoom >= 0 && mEntries[i].mIsNew) return true;
    }
    return false;
}

bool NpcCrossOldMan::updateWait(bool looksAtPlayer)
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

void NpcCrossOldMan::enterWait()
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

void NpcCrossOldMan::executeWait()
{
    updateWait(true);
}
