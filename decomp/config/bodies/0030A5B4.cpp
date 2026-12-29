static bool isDarkCourse(Course course)
{
    switch (course) {
    case cCourse_FieldDark:
    case cCourse_IndoorDark:
    case cCourse_CaveDark:
    case cCourse_DungeonDark:
    case cCourse_DungeonWater:
    case cCourse_DungeonDokuro:
    case cCourse_DungeonHagure:
    case cCourse_DungeonIce:
    case cCourse_DungeonKame:
    case cCourse_DungeonGanon:
    case cCourse_DungeonBoss:
    case cCourse_AttractionDark:
    case cCourse_EnemyAttackS:
    case cCourse_EnemyAttackM:
    case cCourse_EnemyAttackL:
        return true;
    default:
        return false;
    }
}

// Flags of the other kinds may be written as 1000, 2000 and 3000 plus the number.
static void setMapFlag(s32 number, s32 kind, bool isOn)
{
    s32 first = kind * 1000;
    if (kind != 0 && number > first && number < first + 1000) number -= first;
    sMapMgr->setFlag(number, kind, isOn);
}

static bool isCameraBlending()
{
    return sCameraMgr == NULL || sCameraMgr->mCamera == NULL || sCameraMgr->mCamera->mBlendFrames >= 0;
}

s32 FlowPlayer::executeEvent()
{
    u32 param = mNode->mParam;
    switch (mNode->mKind) {
    case cFlowEventKind_SetEventFlag:
    case cFlowEventKind_SetEventFlag2:
        sEventMgr->setFlagByIndex((u16)param, true);
        break;
    case cFlowEventKind_ClearEventFlag:
        sEventMgr->setFlagByIndex((u16)param, false);
        break;
    case cFlowEventKind_TalkerString:
        if (mSpeaker != NULL && !mEventTalker->playAnimByName(LMS_GetFlowString(mFlowchart, param))) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_TalkerNumber:
        if (mEventHandler != NULL && vcall<s32>(mEventHandler, 0, param) == 0) return cFlowEventResult_Wait;
        if (mSpeaker != NULL && !mEventTalker->updateAction(mNode->mParam)) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_WalkOnRail:
        mWalkParam = param;
        if (!walkOnRail(param & 0xFF, param >> 8 & 0xFF, param >> 16 & 0xFF, param >> 24)) return cFlowEventResult_Wait;
        if (!mIsTrailWaitSkipped) mCameraFollowsWalk = false;
        mWalkSpeed = -1.0f;
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_WaitForWalk:
        param = mWalkParam;
        if (!walkOnRail(param & 0xFF, param >> 8 & 0xFF, param >> 16 & 0xFF, false)) return cFlowEventResult_Wait;
        if (!mIsTrailWaitSkipped) mCameraFollowsWalk = false;
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_WarpToRail:
        warpToRail((u16)param, param >> 16 & 0xFF, param >> 24);
        return cFlowEventResult_DoneThisFrame;
    case cFlowEventKind_GiveItem:
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        if (mIsItemGiven) {
            mIsItemRequested = false;
            mIsItemGiven = false;
            return cFlowEventResult_DoneThisFrame;
        }
        if (!mIsItemRequested) mIsItemRequested = true;
        return cFlowEventResult_Wait;
    case cFlowEventKind_TakeItem:
        if (param == 0) {
            sPlayerMgr->setItemLevel(cItem_PackageSword, 0);
        } else if (param == 1) {
            for (s32 i = 0; i < 5; i++) {
                if (sPlayerMgr->getBottleContent(i) == cBottleContent_MilkMatured) sPlayerMgr->setItemLevel(cItem_Bottle0 + i, 0);
            }
        } else if (param == 2) {
            sPlayerMgr->setItemLevel(cItem_SandRod, 0);
        }
        break;
    case cFlowEventKind_SetMapDestination:
        sEventMgr->setFlagByIndex((u16)param, true);
        if (sMenuMgr != NULL) sMenuMgr->onMapDestinationSet();
        switch (mNode->mParam) {
        case 0x41:
        case 0x59:
        case 0x91:
        case 0x129:
        case 0x169:
            break;
        default:
            sSoundMgr->playSE("SE_S_MAP_DEST_ICON_SET", NULL);
            break;
        }
        break;
    case cFlowEventKind_Wait:
        if (mNodeFrames < param) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_CloseMessage:
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        break;
    case cFlowEventKind_CameraToActor:
        if (!mIsCameraWaitSkipped && !mIsTrailWaitSkipped && isCameraBlending()) return cFlowEventResult_Wait;
        mIsCameraWaitSkipped = false;
        break;
    case cFlowEventKind_CameraFollowsWalk:
        mCameraFollowsWalk = (param & 0xFF) != 0;
        break;
    case cFlowEventKind_CameraTrail:
        if (!mIsTrailWaitSkipped && sActorMgr->mTable.findById(mCameraTrailId) != NULL) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_DontWaitForTrail:
        mIsTrailWaitSkipped = true;
        break;
    case cFlowEventKind_WaitForTrail:
        mIsTrailWaitSkipped = false;
        break;
    case cFlowEventKind_ReleaseCamera:
        if (isCameraBlending()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_ShakeCamera:
        if (sCameraMgr->mCamera->isShaking()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_SetMapFlag0:
        setMapFlag(param, 0, true);
        break;
    case cFlowEventKind_ClearMapFlag0:
        setMapFlag(param, 0, false);
        break;
    case cFlowEventKind_SetMapFlag1:
        setMapFlag(param, 1, true);
        break;
    case cFlowEventKind_ClearMapFlag1:
        setMapFlag(param, 1, false);
        break;
    case cFlowEventKind_SetMapFlag2:
        setMapFlag(param, 2, true);
        break;
    case cFlowEventKind_ClearMapFlag2:
        setMapFlag(param, 2, false);
        break;
    case cFlowEventKind_SetMapFlag3:
        setMapFlag(param, 3, true);
        break;
    case cFlowEventKind_ClearMapFlag3:
        setMapFlag(param, 3, false);
        break;
    case cFlowEventKind_SceneChange:
        if (!mIsSceneChangeStarted) mIsSceneChangeRequested = true;
        return cFlowEventResult_Wait;
    case cFlowEventKind_SceneChangeTo:
        requestSceneChange((s8)param, (s8)(param >> 8), (s8)(param >> 16), param >> 24);
        return cFlowEventResult_Wait;
    case cFlowEventKind_DontWaitForCamera:
        mIsCameraWaitSkipped = param != 0;
        break;
    case cFlowEventKind_AddRupees:
        sPlayerMgr->addRupees(param);
        break;
    case cFlowEventKind_OpenItemTutorial:
        if (sMenuMgr != NULL) sMenuMgr->openItemTutorial(param & 0xFF);
        break;
    case cFlowEventKind_CloseItemTutorial:
        if (sMenuMgr != NULL) sMenuMgr->closeItemTutorial();
        break;
    case cFlowEventKind_TelepathyStart:
        if (mNodeFrames < 180) {
            sSoundMgr->holdSE("SE_S_TELEPATHY_CALL", NULL);
            return cFlowEventResult_Wait;
        }
        sPlayerMgr->startTelepathy(false);
        if (sCameraMgr->mCamera != NULL) startCamera(&sCameraMgr->mCamera->mAt, 39, &mCameraRequest);
        sSoundMgr->playSE("SE_S_TELEPATHY", NULL);
        sSoundMgr->playLocationBgm(isDarkCourse(sStageMgr->mLocation.mCourse) ? 60 : 15, true);
        break;
    case cFlowEventKind_TelepathyEnd:
        if (mNodeFrames == 0) sPlayerMgr->endTelepathy(true);
        if (mNodeFrames < 190) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_Sound:
        sSoundMgr->runFlowSound((u16)param, param >> 16);
        break;
    case cFlowEventKind_MenuFade:
        if (sMenuMgr == NULL) break;
        if (param >> 24 != 0 ? sMenuMgr->isWipeShown() : !sMenuMgr->isWipeClosed()) return cFlowEventResult_Wait;
        break;
    case cFlowEventKind_Fade:
        if (param >> 24 != 0 ? !mIsFadeDone : mFade.mInFrames != 0 || mFade.mHoldFrames == 0) return cFlowEventResult_Wait;
        break;
    case 46: // where the next messages appear
        if (sMenuMgr != NULL && !sMenuMgr->isMessageClosed()) {
            closeMessage();
            return cFlowEventResult_Wait;
        }
        mMessagePosition = mNode->mParam;
        break;
    case 47: // gives the race up
        if (sMiniGameMgr->mKind == cMiniGameKind_Race) sMiniGameMgr->cancel();
        break;
    case cFlowEventKind_SetWalkSpeed:
        mWalkSpeed = param * 0.001f;
        break;
    case 50: // the counter of livers stays on the screen, or goes
        if (sMenuMgr == NULL || sMenuMgr->mCounterDisplay == NULL) break;
        if (param != 0) {
            sMenuMgr->mCounterDisplay->holdLivers(3);
        } else {
            sMenuMgr->mCounterDisplay->endHold();
        }
        break;
    }
    return cFlowEventResult_Done;
}
