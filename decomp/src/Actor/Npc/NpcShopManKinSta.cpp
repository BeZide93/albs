#include "Actor/Npc/NpcShopManKinSta.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcShopManKinStaStateBase.hpp"
#include "Actor/Npc/NpcShopManKinStaStates.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjKinSta10.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/LifeGaugeParts.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/CompareText.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MaskKinstaButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/ScreenB.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Message/KinStaShopTalker.hpp"
#include "Message/MessageWindow.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Mother Maiamai draws the player in with her breath.
void PlayerMgr::startKinStaAbsorb()
{
    mStateMgr->startKinStaAbsorb();
}

bool NpcShopManKinSta::updateTalkAction(s32 action)
{
    bool isInTutorial;
    MenuMgr* menuMgr;
    CounterDisplay* counterDisplay;
    s32 displayFlags;
    s32 itemNameIndex;
    u16* menuFlags;
    u16* otherMenuFlags;
    switch (action) {
    case 0:
        if (!mIsActionDone) {
            if ((u8)mStateMachine.mState != cState_Event) return false;
            changeState(0xB, 0);
            return false;
        }
        break;
    case 1:
        if (!mIsActionDone) {
            if ((u8)mStateMachine.mState != cState_Event) return false;
            mAbsorbsPlayer = true;
            changeState(6, 0);
            return false;
        }
        break;
    case 2:
        if (!mIsActionDone) {
            if ((u8)mStateMachine.mState == cState_PowerUpSelect) return false;
            changeState(0xA, 0);
            return false;
        }
        break;
    case 3:
        return true;
    case 4:
        if (!mIsActionDone) {
            if ((u8)mStateMachine.mState != cState_Event) return false;
            mAbsorbsPlayer = false;
            changeState(6, 0);
            return false;
        }
        break;
    case 5:
        if (!mIsActionDone) {
            if ((u8)mStateMachine.mState == cState_ChangeKinSta10) return false;
            changeState(9, 0);
            return false;
        }
        break;
    case 6:
        menuFlags = &sMenuMgr->mFlags;
        *menuFlags &= ~8;
        sMenuMgr->showKinStaButton();
        return true;
    case 7:
        sMenuMgr->endTutorialKinsta();
        return true;
    case 8:
        sMenuMgr->hideKinStaButton();
        otherMenuFlags = &sMenuMgr->mFlags;
        *otherMenuFlags |= 8;
        return true;
    case 9:
        isInTutorial = sMenuMgr->isTutorialKinsta();
        menuMgr = sMenuMgr;
        if (!isInTutorial) {
            menuMgr->startTutorialKinsta();
            return false;
        }
        if (!menuMgr->isKinStaWindowClosed()) return true;
        return false;
    case 10:
        counterDisplay = sMenuMgr->mCounterDisplay;
        displayFlags = counterDisplay->mFlags | 8;
        goto L85;
    case 11:
        counterDisplay = sMenuMgr->mCounterDisplay;
        displayFlags = counterDisplay->mFlags & ~8;
        goto L85;
    case 12:
        switch (mSelectedItem - 2) {
        case 0:
            itemNameIndex = 3;
            break;
        case 1:
            itemNameIndex = 6;
            break;
        case 2:
            itemNameIndex = 8;
            break;
        case 4:
            itemNameIndex = 7;
            break;
        case 5:
            itemNameIndex = 1;
            break;
        case 6:
            itemNameIndex = 4;
            break;
        case 7:
            itemNameIndex = 0;
            break;
        case 8:
            itemNameIndex = 2;
            break;
        case 3: default:
            itemNameIndex = 5;
            break;
        }
        mShopTalker.mItemNameIndex = itemNameIndex;
        return true;
    default:
        return false;
    }
    mIsActionDone = false;
    return true;
L85:;
    counterDisplay->mFlags = displayFlags;
    return true;
}

s32 NpcShopManKinSta::checkTalkBranch(s32 a1, s32 a2, s32 branch)
{
    s32 weakerItem;
    s32 ownedItem;
    s32 upgradedNum;
    s32 checkedItem;
    s32 product;
    s32 itemLevel;
    PlayerMgr* playerMgr = sPlayerMgr;
    switch (branch) {
    case 0:
        if (playerMgr->getKinStaNum() == 0) return 1;
        break;
    case 1:
        if (mKinStaNum != 0xA) return 1;
        break;
    case 2:
        ownedItem = 2;
        while (sPlayerMgr->getItemLevel(ownedItem) != 2) {
            ownedItem++;
            if ((u32)ownedItem > 0xB) return 1;
            while (ownedItem == 5) {
                ownedItem = 6;
            }
        }
        break;
    case 3:
        if (getDeliveredKinStaNum() != 0x64) return 1;
        break;
    case 4:
        if ((u32)playerMgr->getItemLevel(0x2C) > 2) return 1;
        upgradedNum = 0;
        checkedItem = 2;
        product = (s32)(((s64)0x66666667 * getDeliveredKinStaNum()) >> 32);
        for (;;) {
            if ((u32)sPlayerMgr->getItemLevel(checkedItem) > 2) upgradedNum++;
            checkedItem++;
            if ((u32)checkedItem > 0xB) break;
            while (checkedItem == 5) {
                checkedItem = 6;
            }
        }
        if ((product >> 2) - (product >> 0x1F) - upgradedNum < 1) return 1;
        break;
    case 5:
        if (mIsSelectCanceled != 1) {
            if (playerMgr->getItemLevel(mSelectedItem) == 2) break;
            itemLevel = sPlayerMgr->getItemLevel(mSelectedItem);
            if (itemLevel == 1) return itemLevel;
            if (sPlayerMgr->getItemLevel(mSelectedItem) == 3) {
                itemLevel = 2;
                return itemLevel;
            }
        }
        itemLevel = 3;
        return itemLevel;
    case 6:
        weakerItem = 2;
        while (sPlayerMgr->getItemLevel(weakerItem) == 3) {
            weakerItem++;
            if ((u32)weakerItem > 0xB) return 1;
            while (weakerItem == 5) {
                weakerItem = 6;
            }
        }
        break;
    default:
        return 1;
    }
    return 0;
}

void NpcShopManKinSta::executeAbsorb()
{
    s32 itemIndex;
    s32 modelIndex;
    s32 getItem;
    bool absorbsPlayer = mAbsorbsPlayer;
    u32 timer = mStateMachine.mTimer;
    u32 v = absorbsPlayer;
    s32 v2 = 0;
    if ((s32)v == v2) {
        v = timer;
        v2 = 1;
    }
    ActorModel** itemModel = &mItemModels[0];
    if ((s32)v == v2) {
        switch (mSelectedItem - 2) {
        case 1:
            modelIndex = 1;
            break;
        case 2:
            modelIndex = 2;
            break;
        case 4:
            modelIndex = 3;
            break;
        case 5:
            modelIndex = 4;
            break;
        case 6:
            modelIndex = 5;
            break;
        case 7:
            modelIndex = 6;
            break;
        case 8:
            modelIndex = 7;
            break;
        case 9:
            modelIndex = 8;
            break;
        case 0: case 3: default:
            modelIndex = 0;
            break;
        }
        if ((u32)modelIndex >= 0x12) goto L31;
    } else {
        if ((s32)timer != 0xD7 || absorbsPlayer) goto L33;
        switch (mSelectedItem - 2) {
        case 1:
            itemIndex = 1;
            break;
        case 2:
            itemIndex = 2;
            break;
        case 4:
            itemIndex = 3;
            break;
        case 5:
            itemIndex = 4;
            break;
        case 6:
            itemIndex = 5;
            break;
        case 7:
            itemIndex = 6;
            break;
        case 8:
            itemIndex = 7;
            break;
        case 9:
            itemIndex = 8;
            break;
        case 0: case 3: default:
            itemIndex = 0;
            break;
        }
        modelIndex = itemIndex + 9;
        if ((u32)modelIndex >= 0x12) goto L31;
    }
    itemModel = &itemModel[modelIndex];
L31:;
    mShownItemModel = *itemModel;
L33:;
    if (!isAnimEnd()) return;
    mShownItemModel = NULL;
    if (mAbsorbsPlayer == 1) {
        mGetItem = 0x56;
        changeState(8, 0);
        return;
    }
    switch (mSelectedItem - 2) {
    case 1:
        getItem = 0x53;
        break;
    case 2:
        getItem = 0x55;
        break;
    case 4:
        getItem = 0x54;
        break;
    case 5:
        getItem = 0x4E;
        break;
    case 6:
        getItem = 0x51;
        break;
    case 7:
        getItem = 0x4D;
        break;
    case 8:
        getItem = 0x4F;
        break;
    case 9:
        getItem = 0x52;
        break;
    case 0: case 3: default:
        getItem = 0x50;
        break;
    }
    mGetItem = getItem;
    changeState(0xD, 0);
}

void NpcShopManKinSta::executeSample()
{

}

void NpcShopManKinSta::updateNpc()
{
    mEventPlayer.mModel = mModel;
    mEventPlayer.unk3D = 1;
    mStateMachine.execute();
    applyVelocity();
    updateItemModel();
    updateModel();
}

void NpcShopManKinSta::onTalkEnd()
{
    NpcShopManKinStaStateBase::onTalkEnd();
    mHasRequestedTalk = 0;
    mIsTalkRequested = false;
}

void NpcShopManKinSta::executeGetDemo()
{

}

void NpcShopManKinSta::loadPositions(ActorParam* param)
{
    if (param->mRails[0] >= 0 && param->mRails[1] >= 0 && param->mRails[2] >= 0 && param->mRails[3] >= 0) {
        sead::PtrArrayImpl* mapRails = sMapMgr->getRails();
        s32 railIndex = param->mRails[0];
        s32 i = 0;
        void* rail = (u32)mapRails->mPtrNum > (u32)railIndex ? mapRails->mPtrs[railIndex] : NULL;
        s32 point = field<s32>(rail, 0x28);
        s32 pointEnd = point + (field<s32>(rail, 0x20) << 2);
        while (point != pointEnd) {
            s32 pointData = field<s32>(point, 0x0);
            s32 index = i;
            sead::Vector3f* kinStaPosition = &mKinStaPositions[0];
            point += 4;
            f32 pointX = field<f32>(pointData, 0x18);
            f32 pointY = field<f32>(pointData, 0x1C);
            f32 pointZ = field<f32>(pointData, 0x20);
            if ((u32)index < 0xA) pointData = i * 3;
            i++;
            if ((u32)index < 0xA) kinStaPosition = (sead::Vector3f*)((u8*)this + pointData * 4 + 0x98C);
            kinStaPosition->x = pointX;
            kinStaPosition->y = pointY;
            kinStaPosition->z = pointZ;
        }
        sead::PtrArrayImpl* otherMapRails = sMapMgr->getRails();
        s32 otherRailIndex = param->mRails[2];
        s32 j = 0;
        void* otherRail = (u32)otherMapRails->mPtrNum > (u32)otherRailIndex ? otherMapRails->mPtrs[otherRailIndex] : NULL;
        s32 otherPoint = field<s32>(otherRail, 0x28);
        s32 otherPointEnd = otherPoint + (field<s32>(otherRail, 0x20) << 2);
        while (otherPoint != otherPointEnd) {
            s32 otherPointData = field<s32>(otherPoint, 0x0);
            s32 otherIndex = j;
            sead::Vector3f* kinSta10Position = &mKinSta10Positions[0];
            otherPoint += 4;
            f32 otherPointX = field<f32>(otherPointData, 0x18);
            s32 v9 = otherPointData + 0x1C;
            f32 otherPointY = field<f32>(v9, 0x0);
            f32 otherPointZ = field<f32>(v9, 0x4);
            if ((u32)otherIndex < 0xA) v9 = j * 3;
            j++;
            if ((u32)otherIndex < 0xA) kinSta10Position = (sead::Vector3f*)((u8*)this + v9 * 4 + 0xA04);
            kinSta10Position->x = otherPointX;
            kinSta10Position->y = otherPointY;
            kinSta10Position->z = otherPointZ;
        }
    }
}

void NpcShopManKinSta::executeAbsorbPre()
{
    EaseOutAngle* easeOut = mEaseOut;
    easeOut->mValue = stepEaseOut(&easeOut->mProgress, easeOut->mFrom, easeOut->mTo, easeOut->mStep);
    EaseOutAngle* easeOut2 = mEaseOut;
    mPosition.z = mStartPosition.z + easeOut2->mValue;
    if (bits(easeOut2->mProgress) != 0x3F800000) return;
    changeState(7, 0);
}

void NpcShopManKinSta::enterAbsorb()
{
    if (!mAbsorbsPlayer) {
        if (mSelectedItem == cItem_Bomb) {
            playAnim(6, 0);
        } else {
            playAnim(4, 0);
        }
        ActorMgr* actorMgr = sActorMgr;
        ActorBase** actors = actorMgr->mTable.mActors;
        ActorBase** end = actorMgr->mTable.mEnd;
        while (actors != end) {
            ActorBase* actors2 = *actors;
            ActorBase* actorBase = actors2;
            actors2 = sead::DynamicCast<ObjKinSta>(actors2);
            ActorBase* kinSta = actors2;
            if (kinSta) ((ObjKinSta*)kinSta)->startAbsorb();
            actors = &actors[1];
        }
        playSE(sead::SafeString("SE_ShopManKinSta_VACUUM"), NULL);
        return;
    }
    playAnim(5, 0);
    mShownItemModel = NULL;
    sPlayerMgr->startKinStaAbsorb();
    ActorMgr* otherActorMgr = sActorMgr;
    ActorBase** actors3 = otherActorMgr->mTable.mActors;
    ActorBase** end2 = otherActorMgr->mTable.mEnd;
    while (actors3 != end2) {
        ActorBase* actors32 = *actors3;
        ActorBase* actorBase3 = actors32;
        actors32 = sead::DynamicCast<ObjKinSta>(actors32);
        ActorBase* otherKinSta = actors32;
        if (otherKinSta) {
            if (1 == 0) {
                ((ObjKinSta*)otherKinSta)->startAbsorb();
            } else {
                ((ObjKinSta*)otherKinSta)->startAbsorbWithPlayer();
            }
        }
        actors3 = &actors3[1];
    }
    playSE(sead::SafeString("SE_ShopManKinSta_VACUUM_PLAYER"), NULL);
}

void NpcShopManKinSta::enterSample()
{

}

void NpcShopManKinSta::executeWalkKinSta()
{
    u32 timer = mStateMachine.mTimer;
    s32 v = (s32)(((s64)0x66666667 * (s32)timer) >> 32);
    s32 v2 = -((v >> 4) - (v >> 0x1F));
    if ((s32)(timer + v2 * 0x28) == 0 && mWalkingKinStaNum >= 1) {
        s32 kinStaNum = mKinStaNum;
        if (kinStaNum < 0xA) {
            spawnWalkingKinSta(sPlayerMgr->mPlayerPosition, &mKinStaPositions[safeIndex(kinStaNum, 0xA)], mId);
            mKinStaNum++;
            mWalkingKinStaNum--;
        }
    }
    if (mWalkingKinStaNum <= 0 || mKinStaNum >= 0xA) {
        s8 oldState = mStateMachine.mState;
        if (oldState != -1) {
            StateMachine<NpcShopManKinSta>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, oldState * 8) == 0) {
                s32 v5 = field<s32>(exit, oldState * 8 + 0x4);
                if ((v5 & 1) == 0 || v5 == 0) goto L44;
            }
            (mStateMachine.mOwner->*exit[oldState])(0xC);
        }
    L44:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 prevState = (u8)mStateMachine.mState;
        mStateMachine.mState = 0xC;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = prevState;
        if (events) {
            const char* stateName = ((u32)field<s32>(this, 0x968) > 0xC ? (sead::SafeString*)(field<s32>(this, 0x96C) + 0x1B0) : (sead::SafeString*)field<s32>(this, 0x96C))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 newState = mStateMachine.mState;
        StateMachine<NpcShopManKinSta>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, newState * 8) == 0) {
            s32 v10 = field<s32>(enter, newState * 8 + 0x4);
            if ((v10 & 1) == 0 || v10 == 0) return;
        }
        (mStateMachine.mOwner->*enter[newState])();
    }
}

void NpcShopManKinSta::updateItemModel()
{
    sead::Matrix34f jointMatrix;
    ActorModel* itemModel;
    s32 isShown;
    for (s32 i = 0; i < 0x12; i++) {
        ActorModel** itemModelPtr = &mItemModels[safeIndex(i, 0x12)];
        if (mShownItemModel != *itemModelPtr) {
            itemModel = mItemModels[safeIndex(i, 0x12)];
            isShown = 0;
        } else {
            itemModel = mItemModels[safeIndex(i, 0x12)];
            isShown = 1;
        }
        itemModel->setVisible(isShown);
    }
    if (mShownItemModel) {
        s32 itemJoint = mItemJoint;
        nn::math::MTX34Copy(&jointMatrix, &mModel->mSkeletonState->mMatrices[itemJoint]);
        ActorModel* shownItemModel = mShownItemModel;
        shownItemModel->mFlags |= 0x40000000;
        copyMatrix(&shownItemModel->mMatrix, &jointMatrix);
        mShownItemModel->updateMatrix();
    }
}

void NpcShopManKinSta::executeAbsorbAfter()
{
    f32 x;
    EaseOutAngle* easeOut = mEaseOut;
    easeOut->mValue = stepEaseOut(&easeOut->mProgress, easeOut->mFrom, easeOut->mTo, easeOut->mStep);
    EaseOutAngle* easeOut2 = mEaseOut;
    f32 startZ = mStartPosition.z;
    f32 startX = mStartPosition.x;
    f32 startY = mStartPosition.y;
    mPosition.z = startZ + easeOut2->mValue;
    if (bits(easeOut2->mProgress) == 0x3F800000) {
        mPosition.x = startX;
        mPosition.y = startY;
        mPosition.z = startZ;
        playAnim(0, -1);
    }
    if ((s32)mStateMachine.mTimer != 0x8C) return;
    if (!mAbsorbsPlayer) {
        u16* menuFlags = &sMenuMgr->mFlags;
        *menuFlags |= 8;
    }
    mIsActionDone = true;
    startSpeaking();
}

void NpcShopManKinSta::enterGetDemo()
{

}

void NpcShopManKinSta::onEventCalc(Event* event)
{
    u8 option;
    if (!mIsActionDone && (u8)mStateMachine.mState == cState_GetDemo) {
        if (sPlayerMgr->startGetDemo((GetItem)mGetItem, NULL)) changeState(8, 0);
    } else if (mIsTalkRequested && mHasRequestedTalk == 0) {
        mHasRequestedTalk = 1;
        initTalkOption(&option);
        mTalkEvent.requestTalk(&mShopTalker, &option, NULL);
    }
}

NpcShopManKinSta::NpcShopManKinSta(ActorParam* param)
    : NpcShopManKinStaStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mShopTalker(this)
{
    s32 b50[9];
    sead::Heap* heap2;
    ActorBase* p22;
    mShownItemModel = NULL;
    mItemJoint = 0;
    mKinStaNum = 0;
    mWalkingKinStaNum = 0;
    mIsActionDone = false;
    mSelectedItem = cItem_Bomb;
    mItemModelHeap.mHeap = NULL;
    mGetItem = 0x50;
    mIsSelectCanceled = false;
    mEaseOut = NULL;
    mAbsorbsPlayer = false;
    mMapField = NULL;
    mShopTalker.mItemNameIndex = 0;
    mHasRequestedTalk = 0;
    initAnim(7, 0, "NPC\203\114\203\223\203\130\203\136\203\175\203\125\201\133" /* NPCキンスタマザー */, &sNpcShopManKinStaAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xE;
    mStateMachine.initialize(this, 14);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcShopManKinSta::enterWait, &NpcShopManKinSta::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcShopManKinSta::enterWalk, &NpcShopManKinSta::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcShopManKinSta::enterEvent, &NpcShopManKinSta::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcShopManKinSta::enterEventEnd, &NpcShopManKinSta::executeEventEnd, &NpcShopManKinSta::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcShopManKinSta::enterHide, &NpcShopManKinSta::executeHide, &NpcShopManKinSta::exitHide);
    mStateMachine.registerState(cState_Sample, "cState_Sample", &NpcShopManKinSta::enterSample, &NpcShopManKinSta::executeSample, NULL);
    mStateMachine.registerState(cState_AbsorbPre, "cState_AbsorbPre", &NpcShopManKinSta::enterAbsorbPre, &NpcShopManKinSta::executeAbsorbPre, NULL);
    mStateMachine.registerState(cState_Absorb, "cState_Absorb", &NpcShopManKinSta::enterAbsorb, &NpcShopManKinSta::executeAbsorb, NULL);
    mStateMachine.registerState(cState_AbsorbAfter, "cState_AbsorbAfter", &NpcShopManKinSta::enterAbsorbAfter, &NpcShopManKinSta::executeAbsorbAfter, NULL);
    mStateMachine.registerState(cState_ChangeKinSta10, "cState_ChangeKinSta10", &NpcShopManKinSta::enterChangeKinSta10, &NpcShopManKinSta::executeChangeKinSta10, NULL);
    mStateMachine.registerState(cState_PowerUpSelect, "cState_PowerUpSelect", &NpcShopManKinSta::enterPowerUpSelect, &NpcShopManKinSta::executePowerUpSelect, NULL);
    mStateMachine.registerState(cState_WalkKinSta, "cState_WalkKinSta", &NpcShopManKinSta::enterWalkKinSta, &NpcShopManKinSta::executeWalkKinSta, NULL);
    mStateMachine.registerState(cState_WalkKinStaAfter, "cState_WalkKinStaAfter", &NpcShopManKinSta::enterWalkKinStaAfter, &NpcShopManKinSta::executeWalkKinStaAfter, NULL);
    mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", &NpcShopManKinSta::enterGetDemo, &NpcShopManKinSta::executeGetDemo, NULL);
    mFirstState = 0;
    changeState(0, 0);
    setParam(&sNpcShopManKinStaParam);
    loadPositions(param);
    mPosition = param->mPosition;
    mMoveKind = cNpcMoveKind_Stand;
    updateModel();
    new (b50) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(b50, 0x18) = 0;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b50, this);
    bool v12 = ((ActorParam*)&mParamProfile)->isEraseFlagOn();
    if (!v12) {
        s32 deliveredKinStaNum = getDeliveredKinStaNum();
        s32 v14 = (s32)(((s64)0x66666667 * deliveredKinStaNum) >> 32);
        s32 v15 = -((v14 >> 2) - (v14 >> 0x1F));
        s32 v16 = deliveredKinStaNum + v15 * 0xA;
        if (v16 < 0) {
            v16 = 0;
        } else if (v16 > 0xA) {
            v16 = 0xA;
        }
        for (s32 i = 0; i < v16; i++) {
            spawnKinSta(&mKinStaPositions[safeIndex(i, 0xA)], mId);
        }
        s32 v19 = (s32)(((s64)0x66666667 * getDeliveredKinStaNum()) >> 32);
        s32 v20 = (v19 >> 2) - (v19 >> 0x1F);
        if (v20 < 0) {
            v20 = 0;
        } else if (v20 > 0xA) {
            v20 = 0xA;
        }
        for (s32 j = 0; j < v20; j++) {
            ObjKinSta10::create(&mKinSta10Positions[safeIndex(j, 0xA)], mId);
        }
    }
    s32 deliveredKinStaNum4 = getDeliveredKinStaNum();
    s32 v23 = (s32)(((s64)0x66666667 * deliveredKinStaNum4) >> 32);
    s32 v24 = -((v23 >> 2) - (v23 >> 0x1F));
    s32 v25 = deliveredKinStaNum4 + v24 * 0xA;
    if (v25 < 0) {
        v25 = 0;
    } else if (v25 > 0xA) {
        v25 = 0xA;
    }
    mKinStaNum = v25;
    mItemJoint = mModel->findJoint(sNpcShopManKinStaItemJointName);
    mItemModelHeap.create(false);
    sead::Heap* heap = mItemModelHeap.mHeap;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    for (s32 k = 0; k < 0x12; k++) {
        mItemModels[safeIndex(k, 0x12)] = createModel(0, k + 2, 0, true, 0, 0);
        mItemModels[safeIndex(k, 0x12)]->setVisible(false);
    }
    mNpcFlags |= 16;
    void* p = operator new(0x1C);
    if (p) {
        field<f32>(p, 0x0) = -1.0f;
        field<f32>(p, 0x4) = 0.0f;
        field<f32>(p, 0x8) = 0.05f;
        field<f32>(p, 0xC) = 0.0f;
        field<f32>(p, 0x10) = -1.0f;
        field<s32>(p, 0x14) = 0;
        field<s32>(p, 0x18) = 0;
    }
    mEaseOut = (EaseOutAngle*)p;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p2 = sActorMgr2->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
    ActorBase** end = sActorMgr2->mTable.mEnd;
    if (p2 != end) {
        for (;;) {
            p22 = *p2;
            if (p22) break;
            p2 = sActorMgr2->findNextActor(cActorId_MapField, &p2[1]);
            if (p2 == end) goto L2C8;
        }
        MapField* mapField = sead::DynamicCast<MapField>(p22);
        mMapField = mapField;
        mapField->stopMapAnim(sNpcShopManKinStaAbsorbMapAnimName);
        mMapField->stopMapAnim(sNpcShopManKinStaAbsorbPlayerMapAnimName);
    }
L2C8:;
    followRootJoint();
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
}

NpcShopManKinSta::~NpcShopManKinSta()
{

}

void MainSystemBase::showKinStaButton()
{
    FieldMap* fieldMap = mFieldMap;
    if (!fieldMap || (u8)fieldMap->mState != 3 || (u8)fieldMap->mNextState != 3) return;
    fieldMap->showKinStaButton();
}

void MainSystemBase::endTutorialKinsta()
{
    mStepMachine.change(0);
}

void MainSystemBase::hideKinStaButton()
{
    FieldMap* fieldMap = mFieldMap;
    if (!fieldMap || (u8)fieldMap->mState != 3 || (u8)fieldMap->mNextState != 3) return;
    fieldMap->turnOffKinStaButton();
}

void MainSystemBase::startTutorialKinsta()
{
    mStepMachine.change(4);
}

void FieldMap::showKinStaButton()
{
    nw::lyt::Pane* pane = mLayout->findPane("N_BtnKinsta_00");
    if ((pane->mFlags & 1) == 0) {
        mLayout->setPaneVisible(pane, 1);
        MapKinStaButton* kinStaButton = mKinStaButton;
        if ((u8)kinStaButton->mState == 0 && (u8)kinStaButton->mNextState == 0) kinStaButton->mNextState = 1;
        mKinStaInAnim.play(1.0f);
        mKinStaButton->playSE(sead::SafeString("SE_S_MAP_KINSTA_APPEAR"), NULL);
    }
}

void MapField::stopMapAnim(const sead::SafeString& name)
{
    s32 isMatch;
    for (s32 i = 0; mAnimators.mPtrNum > i; i++) {
        if ((u32)mAnimators.mPtrNum > (u32)i) {
            void* animator = mAnimators.mPtrs[i];
            if (animator) {
                if (name.isEqual(((Animator*)animator)->getAnimName(0))) {
                    isMatch = 1;
                } else {
                    isMatch = 0;
                }
                if (isMatch != 0) {
                    field<f32>(field<s32>(animator, 0x14), 0x10) = 0.0f;
                    break;
                }
            }
        }
    }
}

void spawnKinSta(sead::Vector3f* position, s32 parentId)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKinSta);
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition = *position;
    ((ActorParam*)param)->mArgs[1] = 9;
    ((ActorParam*)param)->mArgs[3] = 2;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void spawnWalkingKinSta(sead::Vector3f* from, sead::Vector3f* to, s32 parentId)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjKinSta);
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition = *from;
    ((ActorParam*)param)->mScale = *to;
    ((ActorParam*)param)->mPosition.y = from->y;
    ((ActorParam*)param)->mArgs[1] = 9;
    ((ActorParam*)param)->mArgs[3] = 1;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void MenuMgr::showKinStaButton()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->showKinStaButton();
    MaskKinstaButton* maskKinstaButton = mMaskKinstaButton;
    if (maskKinstaButton) {
        maskKinstaButton->mFlags &= ~4;
        mMaskKinstaButton->requestIn();
        ScreenB* screenB = mScreenB;
        screenB->mFlags |= 4;
        mFlags &= ~8;
    }
}

void MenuMgr::hideKinStaButton()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->hideKinStaButton();
    if (mMaskKinstaButton) {
        ScreenB* screenB = mScreenB;
        screenB->mFlags &= ~4;
        mFlags |= 8;
    }
}

void MenuMgr::endTutorialKinsta()
{
    if (mHasMessageLostFocus) addFocusWindow(sWindowFocusMgr, mMessageSlot.mWindow);
    MainSystemBase* mainSystemBase = mMainSystemBase;
    mHasMessageLostFocus = false;
    if (mainSystemBase) mainSystemBase->endTutorialKinsta();
    MaskKinstaButton* maskKinstaButton = mMaskKinstaButton;
    if (!maskKinstaButton) return;
    maskKinstaButton->requestClose();
}

// Mother Maiamai's explanation: the message gives the touch screen to the map until the player has pressed its Maiamai button.
void MenuMgr::startTutorialKinsta()
{
    if (hasWindowFocus(sWindowFocusMgr, mMessageSlot.mWindow)) {
        removeFocusWindow(sWindowFocusMgr, mMessageSlot.mWindow);
        mHasMessageLostFocus = true;
    }
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->startTutorialKinsta();
}

// Found ones that aren't with the player any more; for the credits as they were when the file was loaded.
s32 getDeliveredKinStaNum()
{
    s32 total = sPlayerMgr->getKinStaTotal();
    s32 kinStaNum = sPlayerMgr->getKinStaNum();
    if (sSceneMgr->mSceneKind == cSceneKind_Staffroll) {
        SaveMgr* saveMgr = sSaveMgr;
        total = saveMgr->mEndingPlayer.mKinStaTotal;
        kinStaNum = saveMgr->mEndingPlayer.mKinStaNum;
    }
    s32 delivered = total - kinStaNum;
    if (delivered < 0) {
        delivered = 0;
    } else if (delivered > 0x64) {
        delivered = 0x64;
    }
    return delivered;
}

bool MenuMgr::isTutorialKinsta()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return (s32)mainSystemBase;
    return mainSystemBase->isTutorialKinsta();
}

bool NpcShopManKinSta::updateWait(bool looksAtPlayer)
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
                    s32 shiftedTimer = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)shiftedTimer >> 16;
                    if ((s32)((u32)shiftedTimer >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcShopManKinSta::enterWait()
{
    s32 waitFrames;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        waitFrames = 0;
    } else {
        waitFrames = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = waitFrames;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcShopManKinSta::onSpeakStart()
{
    NpcShopManKinStaStateBase::onSpeakStart();
}

void NpcShopManKinSta::executeWait()
{
    updateWait(true);
}
