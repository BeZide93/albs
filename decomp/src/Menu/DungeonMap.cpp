#include "Menu/MapMgr.hpp"

#include "Actor/ActorParam.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Map/MapPlacement.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionShapeTransform.hpp"
#include "Effect/Emitter.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapRoom.hpp"
#include "Gfx/FrameBuffer.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/Viewport.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutDrawTraversal.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/DungeonMapArrowButton.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Menu/DungeonMapFloorLight.hpp"
#include "Menu/DungeonMapIcon.hpp"
#include "Menu/DungeonMapIconKind.hpp"
#include "Menu/DungeonMapTexture.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MapIcon.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "Types.hpp"

extern s32 data_007134E4;
extern u8 data_007271A8[];
extern s32 data_007271AC;
extern u8 data_007271B0[];
extern s32 data_007271B4;
extern u8 data_007271B8[];
extern s32 data_007271BC;
extern u8 data_007271C0[];
extern s32 data_007271C4;
extern s32 sMaskImageNum;
extern s32 sMaskImageNumMax;
extern void** sMaskImages;
extern void* sMaskImageBuffer[64];

void TouchButton::unlockTouch()
{
    s32 state = (u8)mStateMachine.mState;
    mIsTouchEnabled = true;
    if (state != 3) {
        TouchArea* touchArea = mTouchArea;
        touchArea->mFlags |= 64;
    }
}

nngx::Command* nw::lyt::Drawer::drawPane(nngx::Command* command, nw::lyt::Pane* pane, nw::lyt::DrawInfo* drawInfo)
{
    s32 visitor[4];
    s32 visitorRef[1];
    nngx::Command* command2 = command;
    nngx::Command* command3 = command2;
    nw::lyt::Pane* pane2 = pane;
    if (command3) pane = (nw::lyt::Pane*)drawInfo->mLayout;
    if (command3 && pane && drawInfo->mDrawer) {
        field<s32>(visitor, 0x0) = (s32)data_006A85F4;
        field<s32>(visitor, 0x4) = (s32)command2;
        field<s32>(visitor, 0x8) = (s32)drawInfo;
        field<s32>(visitor, 0xC) = (s32)this;
        field<s32>(visitorRef, 0x0) = (s32)visitor;
        ((nw::lyt::DrawTraversal*)visitorRef)->visitPanes(pane2);
        command2 = (nngx::Command*)field<s32>(visitor, 0x4);
    }
    return command2;
}

void DungeonMap::updateLayout()
{
    LayoutWidget::updateLayout();
    for (s32 i = 0; i < 0x21; i++) {
        void* icon = (u32)mIcons.mPtrNum > (u32)i ? mIcons.mPtrs[i] : NULL;
        vcall<void>(icon, 0x8);
    }
}

void DungeonMap::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateIcons();
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(i, 4)];
            if ((*p2)->mFloor == mPlayerFloor) {
                DungeonMapFloorButton* playerButton = mFloorButtons[safeIndex(i, 4)];
                s32 itemLevel = sPlayerMgr->getItemLevel(0x1F);
                playerButton->mLinkColorAnim.setFrame(itemLevel == 3 ? 1.0f : (itemLevel == 4 ? 2.0f : 0.0f));
            }
        }
    }
}

bool DungeonMap::isInDone()
{
    return true;
}

void DungeonMap::showIcon(sead::Vector2f* position, DungeonMapIconKind kind, s32 index, u8 isOn)
{
    sead::Vector2f iconPosition;
    f32 x;
    f32 y;
    s32 ptrNum = mIcons.mPtrNum;
    for (s32 i = 1; i < 0x21; i++) {
        void* p = (u32)ptrNum > (u32)i ? mIcons.mPtrs[i] : NULL;
        if (field<u8>(p, 0xD) != 0 || field<u8>(p, 0xE) != 0) {
            void* p2 = (u32)ptrNum > (u32)i ? mIcons.mPtrs[i] : NULL;
            if (field<s32>(p2, 0xA0) == index) {
                void* p3 = (u32)ptrNum > (u32)i ? mIcons.mPtrs[i] : NULL;
                if (field<u8>(p3, 0x88) == kind) {
                    s32 v7 = i;
                    if ((u32)ptrNum > (u32)v7) i = (s32)mIcons.mPtrs[i];
                    s32 x10 = bits(position->x);
                    s32 y2 = bits(position->y);
                    if ((u32)ptrNum <= (u32)v7) i = 0;
                    field<s32>(i, 0x8C) = x10;
                    field<s32>(i, 0x90) = y2;
                    field<u8>(i, 0xB0) = 1;
                    field<u8>(i, 0xA4) = isOn;
                    return;
                }
            }
        }
    }
    s32 j = 1;
    for (;;) {
        void* p4 = (u32)mIcons.mPtrNum > (u32)j ? mIcons.mPtrs[j] : NULL;
        if (field<u8>(p4, 0xD) == 0 && field<u8>(p4, 0xE) == 0) break;
        j++;
        if (j >= 0x21) return;
    }
    s32 v = mIcons.mPtrNum;
    s32 v2 = j;
    if ((u32)v > (u32)v2) j = (s32)mIcons.mPtrs[j];
    x = position->x;
    y = position->y;
    if ((u32)v <= (u32)v2) j = 0;
    iconPosition.x = x;
    iconPosition.y = y;
    ((DungeonMapIcon*)j)->show(kind, &iconPosition, index, isOn);
    sortPtrArray(&mIcons, (void*)&compareDungeonMapIcons);
}

void DungeonMap::startWait()
{
    LayoutWidget::startWait();
    updateFloors();
    updateFloorIcons();
    showSelectedFloor();
    if (mFloorNum >= 5) {
        DungeonMapArrowButton* upButton = mUpButton;
        if ((u8)upButton->mState == 0 && (u8)upButton->mNextState == 0) upButton->mNextState = 1;
        DungeonMapArrowButton* downButton = mDownButton;
        if ((u8)downButton->mState == 0 && (u8)downButton->mNextState == 0) downButton->mNextState = 1;
        resetArrowButtons();
    }
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
        if ((u8)button->mState == 0 && (u8)button->mNextState == 0) mFloorButtons[safeIndex(i, 4)]->mNextState = 1;
    }
    DungeonMapFloorLight* floorLight = mFloorLight;
    if ((u8)floorLight->mState == 0 && (u8)floorLight->mNextState == 0) floorLight->mNextState = 1;
    mIsTouchDisabled = false;
}

bool DungeonMap::isOutDone()
{
    if (mFloorNum >= 5) {
        DungeonMapArrowButton* upButton = mUpButton;
        s8 state = upButton->mState;
        if (state == 0 && (u8)upButton->mNextState == 0) {
            upButton = mDownButton;
            s8 state2 = upButton->mState;
            if (state2 == 0 && (u8)upButton->mNextState == 0) goto L1C;
            if (state2 != 3 || (u8)upButton->mNextState != 3) return false;
        } else if (state != 3 || (u8)upButton->mNextState != 3) {
            return false;
        }
        upButton->mNextState = 0;
        return false;
    }
L1C:;
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            DungeonMapFloorButton* floorButtons = mFloorButtons[safeIndex(i, 4)];
            if ((u8)floorButtons->mState != 0 || (u8)floorButtons->mNextState != 0) {
                DungeonMapFloorButton* floorButtons2 = mFloorButtons[safeIndex(i, 4)];
                if ((u8)floorButtons2->mState != 3 || (u8)floorButtons2->mNextState != 3) return false;
                mFloorButtons[safeIndex(i, 4)]->mNextState = 0;
                return false;
            }
        }
    }
    s32 ptrNum = mIcons.mPtrNum;
    s32 j = 0;
    for (;;) {
        void* p2 = (u32)ptrNum > (u32)j ? mIcons.mPtrs[j] : NULL;
        if (field<u8>(p2, 0xD) != 0 || field<u8>(p2, 0xE) != 0) break;
        j++;
        if (j >= 0x21) return true;
    }
    void* p3 = (u32)ptrNum > (u32)j ? mIcons.mPtrs[j] : NULL;
    if (field<u8>(p3, 0xD) == 3 && field<u8>(p3, 0xE) == 3) field<u8>((u32)ptrNum > (u32)j ? mIcons.mPtrs[j] : NULL, 0xE) = 0;
    return false;
}

void DungeonMap::startOut()
{
    InOutWidget::startOut();
    for (s32 i = 0; i < 0x21; i++) {
        ((u32)mIcons.mPtrNum > (u32)i ? (DungeonMapIcon*)mIcons.mPtrs[i] : NULL)->clear();
    }
    if (mFloorNum >= 5) {
        mUpButton->mNextState = 0;
        mDownButton->mNextState = 0;
    }
    for (s32 j = 0; j < 4; j++) {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(j, 4)];
        if (*p) mFloorButtons[safeIndex(j, 4)]->mNextState = 0;
    }
    DungeonMapFloorLight* floorLight = mFloorLight;
    floorLight->onHidden();
    floorLight->mNextState = 0;
    floorLight->mState = 0;
}

void DungeonMap::setPlayerFloor(s8 floor)
{
    s32 v11;
    u16* p2;
    s32 shownBottom;
    s32 shownTop;
    if (mHasFloors) {
        mPlayerFloor = floor;
        s8 playerFloor = mPlayerFloor;
        mSelectedFloor = playerFloor;
        s32 topFloor = mTopFloor;
        if (mPlayerFloor != topFloor) {
            s8 bottomFloor = mBottomFloor;
            if (playerFloor != bottomFloor) {
                if (playerFloor == 1) {
                    mShownBottomFloor = 0xFF;
                } else {
                    mShownBottomFloor = playerFloor - 1;
                    if (playerFloor == -1) {
                        topFloor = 1;
                        goto L35;
                    }
                }
                topFloor = playerFloor + 1;
            } else {
                s32 v = bottomFloor;
                s32 v2 = 2;
                if (v + v2 != 0) {
                    v = bottomFloor;
                    v2 = 1;
                }
                mShownBottomFloor = bottomFloor;
                if (v + v2 == 0) {
                    shownTop = bottomFloor + 3;
                    if (shownTop >= topFloor) goto L35;
                } else {
                    shownTop = bottomFloor + 2;
                    if (topFloor <= shownTop) goto L35;
                }
                topFloor = shownTop;
            }
        } else {
            s8 bottomFloor2 = mBottomFloor;
            if (topFloor == 2 || topFloor == 1) {
                shownBottom = topFloor - 3;
                if (shownBottom > bottomFloor2) goto L19;
            } else {
                shownBottom = topFloor - 2;
                if (shownBottom > bottomFloor2) goto L19;
            }
            shownBottom = bottomFloor2;
        L19:;
            mShownBottomFloor = shownBottom;
        }
    L35:;
        mShownTopFloor = topFloor;
        for (s32 i = 0; i < 4; i++) {
            DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
            if (*p) {
                s32 buttonFloor = mShownBottomFloor + i;
                if (mBottomFloor < 0 && buttonFloor >= 0) buttonFloor++;
                DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
                button->mFloor = buttonFloor;
                button->updateFloorText();
                if (mPlayerFloor != buttonFloor) {
                    DungeonMapFloorButton* otherButton = mFloorButtons[safeIndex(i, 4)];
                    otherButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOff);
                    if (otherButton->mIsTouchDisabled) goto L72;
                    TouchArea* touchArea = otherButton->mTouchArea;
                    touchArea->mFlags |= 64;
                    otherButton->mTouchArea->reset();
                    TouchArea* touchArea2 = otherButton->mTouchArea;
                    p2 = &touchArea2->mFlags;
                    v11 = touchArea2->mFlags | 2;
                } else {
                    DungeonMapFloorButton* playerButton = mFloorButtons[safeIndex(i, 4)];
                    playerButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOn);
                    TouchArea* touchArea3 = playerButton->mTouchArea;
                    touchArea3->mFlags &= ~64;
                    playerButton->mTouchArea->reset();
                    TouchArea* touchArea4 = playerButton->mTouchArea;
                    p2 = &touchArea4->mFlags;
                    v11 = touchArea4->mFlags & ~2;
                }
                *p2 = v11;
            }
        L72:;
        }
    }
}

void DungeonMap::executeFloorUp()
{
    s16 index = mDownAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_Standby);
}

void DungeonMap::executeStandby()
{
    DungeonMapArrowButton* upButton;
    DungeonMapArrowButton* downButton;
    s32 isAnimating = 0;
    s32 buttonIndex = isAnimating;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(buttonIndex, 4)];
        if (*p) {
            DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(buttonIndex, 4)];
            if ((*p2)->mLayout) {
                s8 state = mFloorButtons[safeIndex(buttonIndex, 4)]->mStateMachine.mState;
                if (state == 1 || state == 3) isAnimating = 1;
            }
        }
        buttonIndex++;
    } while (buttonIndex < 4);
    s32 i = 0;
    if (isAnimating == 0) {
        do {
            DungeonMapFloorButton** p3 = &mFloorButtons[safeIndex(i, 4)];
            if (((*p3)->mFlags & 4) == 0) {
                DungeonMapFloorButton* floorButtons = mFloorButtons[safeIndex(i, 4)];
                if ((u8)floorButtons->mStateMachine.mState == cState_Standby && !floorButtons->mIsTouchDisabled) {
                    TouchArea* touchArea = floorButtons->mTouchArea;
                    touchArea->mFlags |= 64;
                }
            }
            i++;
        } while (i < 4);
        MapMgr* sMapMgr2 = sMapMgr;
        if (sMapMgr2 && sStageMgr) {
            s8 playerFloor = mPlayerFloor;
            MapRoom* currentMapRoom = sMapMgr2->getCurrentMapRoom();
            if (currentMapRoom) {
                s32 newPlayerFloor = (s8)(u16)currentMapRoom->mParam.mArgs[1];
                mPlayerFloor = newPlayerFloor;
                if (newPlayerFloor != playerFloor) {
                    s8 selectedFloor3 = mSelectedFloor;
                    setPlayerFloor(newPlayerFloor);
                    updateFloorIcons();
                    showSelectedFloor();
                    if (mSelectedFloor != selectedFloor3) moveFloorLight();
                    updateArrowButtons();
                    goto LAF;
                }
            }
        }
        upButton = mUpButton;
        if ((!upButton->mHasRepeated && upButton->mIsDecideStarted) || upButton->mIsRepeated) {
            s8 shownTopFloor = mShownTopFloor;
            s8 topFloor = mTopFloor;
            if (shownTopFloor + 1 <= topFloor) {
                if (shownTopFloor < topFloor) mStateMachine.change(cState_FloorUp);
            } else {
                s8 selectedFloor = mSelectedFloor;
                if (selectedFloor == -1) {
                    selectFloor(1);
                } else {
                    selectFloor(selectedFloor + 1);
                }
            }
        }
        downButton = mDownButton;
        if ((!downButton->mHasRepeated && downButton->mIsDecideStarted) || downButton->mIsRepeated) {
            s8 shownBottomFloor = mShownBottomFloor;
            s8 bottomFloor = mBottomFloor;
            if (shownBottomFloor - 1 >= bottomFloor) {
                if (shownBottomFloor > bottomFloor) mStateMachine.change(cState_FloorDown);
            } else {
                s8 selectedFloor2 = mSelectedFloor;
                if (selectedFloor2 == 1) {
                    selectFloor(-1);
                } else {
                    selectFloor(selectedFloor2 - 1);
                }
            }
        }
    LAF:;
        for (s32 j = 0; j < 4; j++) {
            DungeonMapFloorButton** p4 = &mFloorButtons[safeIndex(j, 4)];
            if (*p4) {
                DungeonMapFloorButton** p5 = &mFloorButtons[safeIndex(j, 4)];
                if (((*p5)->mFlags & 4) == 0) {
                    if (mFloorNum > 4 && j == 3) return;
                    DungeonMapFloorButton** p6 = &mFloorButtons[safeIndex(j, 4)];
                    if ((*p6)->mIsDecided) {
                        selectFloor(mFloorButtons[safeIndex(j, 4)]->mFloor);
                        return;
                    }
                }
            }
        }
        return;
    }
    do {
        DungeonMapFloorButton** p7 = &mFloorButtons[safeIndex(i, 4)];
        i++;
        TouchArea* touchArea2 = (*p7)->mTouchArea;
        touchArea2->mFlags &= ~64;
    } while (i < 4);
}

void DungeonMap::updateSlideViewport()
{
    sead::Matrix34f globalMtx;
    f32 x;
    nw::lyt::Pane* slideAreaPane = mSlideAreaPane;
    if (!slideAreaPane) return;
    if (mLayout->mLayout) {
        nn::math::MTX34Copy(&globalMtx, &slideAreaPane->mGlobalMtx);
        nw::lyt::Pane* slideAreaPane2 = mSlideAreaPane;
        f32 centerY = globalMtx.m[1][3];
        f32 width = slideAreaPane2->mSize.x;
        f32 halfHeight = slideAreaPane2->mSize.y * 0.5f;
        f32 x7 = centerY - halfHeight + 120.0f - 1.0f;
        s32 v2 = toInt(x7);
        f32 x8 = (f32)v2;
        f32 x9 = x7;
        if (x8 != x9) {
            x8 = 0.0f;
            x9 = x7;
        }
        if (!(x8 <= x9)) v2--;
        f32 topY = (f32)v2;
        f32 bottom = centerY + (halfHeight + 120.0f) - 1.0f;
        s32 v3 = toInt(bottom);
        f32 x12 = (f32)v3;
        f32 x13 = bottom;
        if (x12 != x13) {
            x12 = 0.0f;
            x13 = bottom;
        }
        if (!(x12 <= x13)) v3--;
        f32 bottomY = (f32)v3;
        if (0.0f < width) {
            mSlideViewport.mMin.x = 0.0f;
            mSlideViewport.mMax.x = width;
        } else {
            mSlideViewport.mMin.x = width;
            mSlideViewport.mMax.x = 0.0f;
        }
        if (topY < bottomY) {
            mSlideViewport.mMin.y = topY;
            mSlideViewport.mMax.y = bottomY;
        } else {
            mSlideViewport.mMin.y = bottomY;
            mSlideViewport.mMax.y = topY;
        }
    }
}

void DungeonMap::prepareCourse(const sead::SafeString& layoutArchive)
{
    loadMapTextures(layoutArchive);
    mHasFloors = false;
    mSelectedFloor = 0;
}

void DungeonMap::updateFloors()
{
    s32 topFloor;
    s32 mapFloorNum;
    f32 x;
    nw::lyt::Pane** p3;
    f32 buttonY;
    MapMgr* sMapMgr2 = sMapMgr;
    StageMgr* sStageMgr2 = sStageMgr;
    if (!sMapMgr2 || !sStageMgr2) {
        mPlayerFloor = 1;
        mapFloorNum = 3;
        mHasFloors = false;
    } else {
        if ((u32)(sStageMgr2->mLocation.mCourse - 9) > 0xC) {
            mapFloorNum = 1;
        } else {
            x = (f32)sMapMgr2->getFloorNum();
            if (x > 15.0f) x = 15.0f;
            mapFloorNum = toInt(x);
            if (mapFloorNum > 0) {
                mHasFloors = true;
                goto L1F;
            }
            mapFloorNum = 3;
        }
        mHasFloors = false;
    L1F:;
        MapRoom* currentMapRoom = sMapMgr2->getCurrentMapRoom();
        if (currentMapRoom) {
            mPlayerFloor = (u16)currentMapRoom->mParam.mArgs[1];
        } else {
            mPlayerFloor = 1;
            mHasFloors = false;
        }
        mMarkedFloor = (u16)sMapMgr2->mCourseInfo->mMarkedFloor;
    }
    s8 selectedFloor = mSelectedFloor;
    if (mHasFloors) {
        s8 playerFloor = mPlayerFloor;
        s32 v2 = selectedFloor;
        s32 v3 = 0;
        if (v2 != v3) {
            v2 = playerFloor;
            v3 = selectedFloor;
        }
        mSelectedFloor = playerFloor;
        if (v2 != v3) moveFloorLight();
    }
    if (sMapMgr2) {
        mBottomFloor = (u16)sMapMgr2->mCourseInfo->mBottomFloor;
        mTopFloor = (u16)sMapMgr2->mCourseInfo->mTopFloor;
        mFloorNum = sMapMgr2->getFloorNum();
        CourseInfo* courseInfo = sMapMgr2->mCourseInfo;
        s16 hiddenFloorFlag = courseInfo->mHiddenFloorFlag;
        if ((hiddenFloorFlag > 0 && courseInfo->isSavedFlagOn(hiddenFloorFlag)) || courseInfo->mHiddenFloor <= 0) {
            CourseInfo* courseInfo2 = sMapMgr2->mCourseInfo;
            s16 hiddenFloorFlag2 = courseInfo2->mHiddenFloorFlag;
            if ((hiddenFloorFlag2 <= 0 || !courseInfo2->isSavedFlagOn(hiddenFloorFlag2)) && courseInfo2->mHiddenFloor < 0) {
                mBottomFloor = (u8)mBottomFloor + 1;
                mFloorNum--;
            }
        } else {
            mTopFloor = (u8)mTopFloor - 1;
            mFloorNum--;
        }
    }
    if (mapFloorNum >= 5) {
        s8 playerFloor2 = mPlayerFloor;
        topFloor = mTopFloor;
        if (playerFloor2 != topFloor) {
            s8 bottomFloor = mBottomFloor;
            if (playerFloor2 != bottomFloor) {
                if (playerFloor2 == 1) {
                    mShownBottomFloor = -1;
                } else {
                    mShownBottomFloor = playerFloor2 - 1;
                    if (playerFloor2 == -1) goto L83;
                }
                topFloor = playerFloor2 + 1;
            } else {
                s32 v6 = bottomFloor;
                s32 v7 = 1;
                if (v6 + v7 != 0) {
                    v6 = bottomFloor;
                    v7 = 2;
                }
                mShownBottomFloor = bottomFloor;
                topFloor = v6 + v7 == 0 ? bottomFloor + 3 : bottomFloor + 2;
            }
        } else {
            mShownBottomFloor = topFloor == 2 || topFloor == 1 ? topFloor - 3 : topFloor - 2;
        }
    } else {
        mShownBottomFloor = (u8)mBottomFloor;
        topFloor = (u8)mTopFloor;
    }
    mShownTopFloor = topFloor;
L83:;
    if (mHasFloors) {
        resetArrowButtons();
        updateFloorButtons();
        updateNameText();
        f32 y = mSlideAreaPane->mTranslate.y;
        f32 buttonX = mFloorButtonPanes[0]->mTranslate.x;
        for (s32 i = 0; i < 4; i++) {
            u8 floorNum3 = mFloorNum;
            if (floorNum3 == 1) {
                nw::lyt::Pane** p = &mFloorButtonPanes[0];
                f64 x19 = (f64)(y + (f32)i * 43.0f);
                s32 v14 = (s32)x19;
                if ((f64)v14 != x19 && !(0.0 <= x19)) v14--;
                s32 v15 = v14;
                if ((u32)i < 4) p = &p[i];
                nw::lyt::Pane* p2 = *p;
                p2->mTranslate.z = 0.0f;
                p2->mTranslate.x = buttonX;
                p2->mTranslate.y = (f32)v15;
                p2->mFlags = p2->mFlags & 0xEF | 16;
            } else {
                if (floorNum3 == 2) {
                    p3 = &mFloorButtonPanes[0];
                    f64 x20 = (f64)(y + ((f32)i - 0.5f) * 43.0f);
                    s32 v16 = (s32)x20;
                    if ((f64)v16 != x20 && !(0.0 <= x20)) v16--;
                    buttonY = (f32)v16;
                    if ((u32)i >= 4) goto LFC;
                } else {
                    f32 x22 = (f32)i;
                    if (floorNum3 == 4) {
                        nw::lyt::Pane** p4 = &mFloorButtonPanes[0];
                        f64 x23 = (f64)(y + (x22 - 1.5f) * 43.0f);
                        s32 v17 = (s32)x23;
                        f64 x24 = (f64)v17;
                        f64 x25 = x23;
                        if (x24 != x25) {
                            x24 = 0.0;
                            x25 = x23;
                        }
                        if (!(x24 <= x25)) v17--;
                        s32 v18 = v17;
                        if ((u32)i < 4) p4 = &p4[i];
                        nw::lyt::Pane* p42 = *p4;
                        p42->mTranslate.x = buttonX;
                        p42->mTranslate.y = (f32)v18;
                        p42->mTranslate.z = 0.0f;
                        p42->mFlags = p42->mFlags & 0xEF | 16;
                        goto L105;
                    }
                    p3 = &mFloorButtonPanes[0];
                    f64 x26 = (f64)(y + (x22 - 1.0f) * 43.0f);
                    s32 v19 = (s32)x26;
                    if ((f64)v19 != x26 && !(0.0 <= x26)) v19--;
                    buttonY = (f32)v19;
                    if ((u32)i >= 4) goto LFC;
                }
                p3 = &p3[i];
            LFC:;
                nw::lyt::Pane* p32 = *p3;
                p32->mTranslate.x = buttonX;
                p32->mTranslate.y = buttonY;
                p32->mTranslate.z = 0.0f;
                p32->mFlags = p32->mFlags & 0xEF | 16;
            }
        L105:;
        }
        AnimLayout* layout = mLayout;
        nw::lyt::DrawInfo* drawInfo = &sLayoutMgr->mDrawInfo;
        if (field<s32>(layout, 0x10) == 0) {
            AnimLayout* parent = layout->mParent;
            if (!parent) {
                GameLayout* layout2 = layout->mLayout;
                layout2->calculate(drawInfo, true);
            } else {
                GameLayout* layout3 = parent->mLayout;
                layout3->calculate(drawInfo, true);
            }
        }
        s32 j = 0;
        do {
            nw::lyt::Pane* floorButtonPanes = mFloorButtonPanes[safeIndex(j, 4)];
            nw::lyt::Pane** p5 = &mTouchPanes[safeIndex(j, 4)];
            j++;
            nw::lyt::Pane* p52 = *p5;
            f32 m = floorButtonPanes->mGlobalMtx.m[0][1];
            f32 m2 = floorButtonPanes->mGlobalMtx.m[0][2];
            f32 m3 = floorButtonPanes->mGlobalMtx.m[0][3];
            f32 m4 = floorButtonPanes->mGlobalMtx.m[1][0];
            f32 m5 = floorButtonPanes->mGlobalMtx.m[1][1];
            f32 m6 = floorButtonPanes->mGlobalMtx.m[1][2];
            f32 m7 = floorButtonPanes->mGlobalMtx.m[1][3];
            p52->mGlobalMtx.m[0][0] = floorButtonPanes->mGlobalMtx.m[0][0];
            p52->mGlobalMtx.m[0][1] = m;
            p52->mGlobalMtx.m[0][2] = m2;
            p52->mGlobalMtx.m[0][3] = m3;
            p52->mGlobalMtx.m[1][0] = m4;
            p52->mGlobalMtx.m[1][1] = m5;
            p52->mGlobalMtx.m[1][2] = m6;
            p52->mGlobalMtx.m[1][3] = m7;
            f32 m8 = floorButtonPanes->mGlobalMtx.m[2][2];
            f32 m10 = floorButtonPanes->mGlobalMtx.m[2][0];
            f32 m9 = floorButtonPanes->mGlobalMtx.m[2][1];
            p52->mGlobalMtx.m[2][3] = floorButtonPanes->mGlobalMtx.m[2][3];
            p52->mGlobalMtx.m[2][2] = m8;
            p52->mGlobalMtx.m[2][0] = m10;
            p52->mGlobalMtx.m[2][1] = m9;
            p52->mFlags = p52->mFlags & 0xBF | 64;
        } while (j < 4);
    }
}

DungeonMapMask::DungeonMapMask()
{
    mImage = NULL;
    mClipNum = 0;
    mClipNumMax = 64;
    mClipImages = NULL;
    if (mClipImageBuffer) mClipImages = &mClipImageBuffer[0];
}

void DungeonMap::loadMapTextures(const sead::SafeString& name)
{
    s32 work[174];
    s32 commandState;
    DungeonMapTexture* dungeonMapTexture;
    s32 v55;
    s32 v61;
    s32 onesDigit;
    const char* tensDigit;
    const char* basementLetter;
    const char* clipOnesDigit;
    const char* clipTensDigit;
    field<s32>(work, 0x24C) = 0;
    field<s32>(work, 0x250) = 0;
    new ((void*)((s32)work + 0x240)) sead::SafeString((const char*)data_006F5988);
    field<s32>(work, 0x248) = (s32)data_006C57E0;
    field<s32>(work, 0x254) = 32;
    field<s32>(work, 0x258) = 0;
    field<s32>(work, 0x268) = 0;
    s32 v = field<s32>(work, 0x240);
    field<s32>(work, 0x25C) = 0;
    field<s32>(work, 0x260) = 0;
    field<s32>(work, 0x270) = v;
    field<s32>(work, 0x274) = (s32)"World";
    field<s32>(work, 0x264) = 0;
    field<u8>(work, 0x278) = 7;
    field<u8>(work, 0x279) = 4;
    field<u8>(work, 0x27C) = 0;
    s32 v2 = field<s32>(work, 0x240);
    field<s32>(work, 0x284) = 0x466318;
    field<u8>(work, 0x290) = 1;
    field<s32>(work, 0x26C) = 0;
    field<s32>(work, 0x280) = v2;
    field<s32>(work, 0x114) = v2;
    field<s32>(work, 0x118) = (s32)"Layout/MapTexture/";
    field<s32>(work, 0x288) = 0;
    field<s32>(work, 0x4) = (s32)work + 0xC;
    field<s32>(work, 0x8) = 0x100;
    field<u8>(work, 0x27A) = 0;
    field<u8>(work, 0x27B) = 0;
    field<s32>(work, 0x28C) = 0;
    field<u8>(work, 0x10B) = 0;
    field<s32>(work, 0x0) = (s32)data_006F6B90;
    ((sead::BufferedSafeString*)work)->copy(*(sead::SafeString*)((s32)work + 0x114));
    field<s32>(work, 0x0) = (s32)data_006F5BD0;
    s32 path = field<s32>(work, 0x4);
    s32 pathLength = ((sead::SafeString*)work)->calcLength();
    s32 pathEnd = pathLength;
    if (pathEnd < 0) pathEnd = 0;
    s32 nameLength = name.calcLength();
    s32 space = field<s32>(work, 0x8) - pathEnd;
    if (space <= nameLength) nameLength = space - 1;
    if (nameLength > 0) {
        field<s32>(work, 0x234) = path + pathEnd;
        const char* p = name.cstr();
        memcpy((void*)field<s32>(work, 0x234), (void*)p, nameLength);
        s32 newLength = pathEnd + nameLength;
        if (newLength > pathLength) field<u8>(path, newLength) = 0;
    }
    field<s32>(work, 0x114) = field<s32>(work, 0x240);
    field<s32>(work, 0x118) = (s32)"World/";
    field<s32>(work, 0x120) = (s32)work + 0x128;
    field<s32>(work, 0x124) = 0x100;
    field<u8>(work, 0x227) = 0;
    field<s32>(work, 0x11C) = (s32)data_006F6B90;
    ((sead::BufferedSafeString*)((s32)work + 0x11C))->copy(*(sead::SafeString*)((s32)work + 0x114));
    field<s32>(work, 0x11C) = (s32)data_006F5BD0;
    s32 fullPath = field<s32>(work, 0x120);
    s32 v12 = ((sead::SafeString*)((s32)work + 0x11C))->calcLength();
    s32 v13 = v12;
    if (v13 < 0) v13 = 0;
    s32 pathLength2 = ((sead::SafeString*)work)->calcLength();
    s32 space2 = field<s32>(work, 0x124) - v13;
    if (space2 <= pathLength2) pathLength2 = space2 - 1;
    if (pathLength2 > 0) {
        memcpy((void*)(fullPath + v13), (void*)((sead::SafeString*)work)->cstr(), pathLength2);
        s32 newLength2 = v13 + pathLength2;
        if (newLength2 > v12) field<u8>(fullPath, newLength2) = 0;
    }
    sead::FileDevice* fileDevice = sGameResourceMgr->findDevice(*(sead::SafeString*)((s32)work + 0x11C), -1);
    field<s32>(work, 0x28C) = (s32)fileDevice;
    if (fileDevice) {
        s32 v20 = field<s32>(work, 0x4);
        field<u8>(work, 0x27A) = 0xC;
        field<s32>(work, 0x284) = v20;
        field<u8>(work, 0x290) = 0;
        ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)((s32)work + 0x244));
        mMapResource = modelResource;
        if (modelResource) {
            s32 i = 0;
            sead::Heap* currentHeap = sGameResourceMgr->mCurrentHeap;
            do {
                mMasks[safeIndex(i, 2)].mImage = currentHeap->tryAlloc(0x8000, 128);
                __aeabi_memclr(mMasks[safeIndex(i, 2)].mImage, 0x8000);
                DungeonMapMask* dungeonMapMask = &mMasks[safeIndex(i, 2)];
                i++;
                dungeonMapMask->mClipNum = 0;
            } while (i < 2);
            H3dResource* h3dResource = mMapResource->mH3dResource;
            field<s32>(work, 0x29C) = (s32)h3dResource;
            u16 loadedTextureNum = field<u16>(h3dResource->mContents, 0x28);
            if (loadedTextureNum != 0) {
                s32 r1_57 = 4;
                if (loadedTextureNum > 0) {
                    void* textureBuffer = operator new[](loadedTextureNum * 0x18, NULL, r1_57);
                    if (textureBuffer) {
                        mTextures = (DungeonMapTexture*)textureBuffer;
                        mTextureNumMax = loadedTextureNum;
                        mTextureNum = 0;
                    }
                }
                s32 v27 = field<u16>(field<s32>(field<s32>(work, 0x29C), 0x30), 0x28);
                s32 textureIndex = 0;
                field<s32>(work, 0x2A0) = textureIndex;
                if (v27 != 0) {
                    do {
                        s32 v29 = field<s32>(work, 0x29C);
                        s32 width = 0;
                        field<s32>(work, 0x22C) = width;
                        s32 height = width;
                        s32 texture = field<s32>(field<s32>(field<s32>(v29, 0x30), 0x24), textureIndex * 4);
                        field<s32>(work, 0x2A4) = texture;
                        s32 commands = field<s32>(texture, 0x0);
                        s32 commandsEnd = commands + (field<s32>(texture, 0x4) << 2);
                        s32 nextCommand = commands;
                        if (commands != commandsEnd) {
                            s32 v36 = field<s32>(nextCommand, 0x4);
                            r1_57 = nextCommand;
                            v27 = (u32)v27 >> 16 << 16 | (u16)v36;
                            s32 v37 = (u32)(v36 << 4) >> 0x18;
                            s32 v38 = nextCommand + 8;
                            s32 v39 = ((u32)v12 >> 16 << 16 | 1 | (u32)(v36 << 0xC) >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v37 << 16 & 0xFF0000;
                            s32 v40 = (u32)v36 >> 0x1F;
                            if (v40 != 0) v40 = 1;
                            nextCommand = v38 + (v37 << 2);
                            v12 = v40 << 0x18;
                            if ((u32)nextCommand >= (u32)commandsEnd) nextCommand = commandsEnd;
                            commandState = v39 & 0xFFFFFF | v12;
                            if (nextCommand != commandsEnd) {
                                s32 v42 = (nextCommand - commands) * 0x20000000;
                                if ((s32)((u32)v42 >> 0x1F) != 0) nextCommand += 4;
                            }
                        } else {
                            commandState = v12 & ~0xFF;
                        }
                        if ((s8)commandState != 0) {
                            v12 = 1;
                            do {
                                s32 registerNum = (u16)v27;
                                if (registerNum == 0x82) {
                                    s32 v44 = field<s32>(r1_57, 0x0);
                                    height = (u16)v44;
                                    width = (u32)v44 >> 16;
                                } else if (registerNum == 0x85) {
                                    field<s32>(work, 0x22C) = field<s32>(r1_57, 0x0) << 3;
                                }
                                if (nextCommand != commandsEnd) {
                                    r1_57 = nextCommand;
                                    s32 v45 = field<s32>(nextCommand, 0x4);
                                    s32 v46 = (u32)(v45 << 4) >> 0x18;
                                    v27 = (u32)v27 >> 16 << 16 | (u16)v45;
                                    commandState = (((commandState & ~0xFF | v12) & ~0xFF00 | (u32)(v45 << 0xC) >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v46 << 16 & 0xFF0000) & 0xFFFFFF | (u32)v45 >> 0x1F << 0x18;
                                    nextCommand = nextCommand + (v46 << 2) + 8;
                                    if ((u32)commandsEnd <= (u32)nextCommand) nextCommand = commandsEnd;
                                    if (nextCommand != commandsEnd) {
                                        s32 v47 = (nextCommand - commands) * 0x20000000;
                                        if ((s32)((u32)v47 >> 0x1F) != 0) nextCommand += 4;
                                    }
                                } else {
                                    commandState &= ~0xFF;
                                }
                            } while ((s8)commandState != 0);
                            if (field<s32>(work, 0x22C) != 0) {
                                s32 textureNum = mTextureNum;
                                if (mTextureNumMax <= textureNum) {
                                    dungeonMapTexture = NULL;
                                } else {
                                    dungeonMapTexture = &mTextures[textureNum];
                                    mTextureNum = textureNum + 1;
                                }
                                s32 v48 = 0;
                                dungeonMapTexture->mIsClip = v48;
                                field<u8>(dungeonMapTexture, 0xE) = v48;
                                dungeonMapTexture->mWidth = width;
                                dungeonMapTexture->mHeight = height;
                                dungeonMapTexture->mPhysicalAddress = field<s32>(work, 0x22C);
                                s32 physicalAddress = field<s32>(work, 0x22C);
                                s32 v51 = nngxGetPhysicalAddr((void*)0x1F5FFFFF);
                                if (((s32&)data_007271C0 & 1) != 0) {
                                    if (((s32&)data_007271B8 & 1) != 0) goto L1F0;
                                } else {
                                    s32 v52 = __cxa_guard_acquire((s32*)data_007271C0);
                                    if (v52 == 0) {
                                        if (((s32&)data_007271B8 & 1) != 0) goto L1F0;
                                    } else {
                                        data_007271C4 = nngxGetPhysicalAddr((void*)0x14000000);
                                        if (((s32&)data_007271B8 & 1) != 0) goto L1F0;
                                    }
                                }
                                v55 = __cxa_guard_acquire((s32*)data_007271B8);
                                if (v55 != 0) data_007271BC = nngxGetPhysicalAddr((void*)0x1BFFFFFF);
                            L1F0:;
                                if ((u32)physicalAddress >= (u32)data_007271C4 && (u32)data_007271BC >= (u32)physicalAddress) {
                                    v48 = physicalAddress + (s32)(s32)0xF4000000;
                                } else {
                                    if (((s32&)data_007271B0 & 1) != 0) {
                                        if (((s32&)data_007271A8 & 1) != 0) goto L219;
                                    } else {
                                        s32 v58 = __cxa_guard_acquire((s32*)data_007271B0);
                                        if (v58 == 0) {
                                            if (((s32&)data_007271A8 & 1) != 0) goto L219;
                                        } else {
                                            data_007271B4 = nngxGetPhysicalAddr((void*)0x1F000000);
                                            if (((s32&)data_007271A8 & 1) != 0) goto L219;
                                        }
                                    }
                                    v61 = __cxa_guard_acquire((s32*)data_007271A8);
                                    if (v61 != 0) data_007271AC = nngxGetPhysicalAddr((void*)0x1F5FFFFF);
                                L219:;
                                    if (((u32)physicalAddress >= (u32)data_007271B4 && (u32)physicalAddress <= (u32)data_007271AC) || v51 + 1 == physicalAddress) v48 = physicalAddress + 0x7000000;
                                }
                                dungeonMapTexture->mImage = (void*)v48;
                                s32 v64 = field<s32>(work, 0x240);
                                s32 v65 = field<s32>(field<s32>(work, 0x2A4), 0x1C);
                                field<s32>(work, 0x294) = v64;
                                field<s32>(work, 0x298) = v65;
                                ((void (*)(s32))field<s32>(v64, 0x8))((s32)work + 0x294);
                                s32 textureName = field<s32>(work, 0x298);
                                s32 j = 0;
                                while (field<u8>(textureName, j) != 0) {
                                    j++;
                                    if (j <= 0x40000) continue;
                                L23C:;
                                    onesDigit = (s32)data_006C57E0;
                                L23D:;
                                    s8 v70 = field<s8>(onesDigit, 0x0);
                                    const char* p3 = ((sead::SafeString*)((s32)work + 0x294))->cstr();
                                    s32 k = 0;
                                    while (p3[k] != 0) {
                                        k++;
                                        if (k <= 0x40000) continue;
                                    L250:;
                                        tensDigit = (const char*)data_006C57E0;
                                    L251:;
                                        s32 v71 = *tensDigit - 0x30;
                                        dungeonMapTexture->mFloor = v71 * 0xA + v70 - 0x30;
                                        const char* p5 = ((sead::SafeString*)((s32)work + 0x294))->cstr();
                                        s32 m = 0;
                                        while (p5[m] != 0) {
                                            m++;
                                            if (m <= 0x40000) continue;
                                        L26A:;
                                            basementLetter = p5;
                                        L26B:;
                                            if (*basementLetter == 0x42) dungeonMapTexture->mFloor = -((u8)dungeonMapTexture->mFloor);
                                            const char* p7 = ((sead::SafeString*)((s32)work + 0x294))->cstr();
                                            s32 n = 0;
                                            for (;;) {
                                                r1_57 = p7[n];
                                                if (r1_57 == 0) break;
                                                n++;
                                                if (n > 0x40000) goto L2B0;
                                            }
                                            if (n > 0x40000 || n <= 3) goto L2B0;
                                            dungeonMapTexture->mIsClip = v12;
                                            const char* p8 = ((sead::SafeString*)((s32)work + 0x294))->cstr();
                                            s32 v72 = 0;
                                            while (p8[v72] != 0) {
                                                v72++;
                                                if (v72 <= 0x40000) continue;
                                            L295:;
                                                clipOnesDigit = (const char*)data_006C57E0;
                                            L296:;
                                                s32 p92 = (s8)*clipOnesDigit;
                                                const char* p10 = ((sead::SafeString*)((s32)work + 0x294))->cstr();
                                                s32 v73 = 0;
                                                for (;;) {
                                                    r1_57 = p10[v73];
                                                    if (r1_57 == 0) break;
                                                    v73++;
                                                    if (v73 <= 0x40000) continue;
                                                L2A9:;
                                                    clipTensDigit = (const char*)data_006C57E0;
                                                L2AA:;
                                                    s32 v74 = *clipTensDigit - 0x30;
                                                    dungeonMapTexture->mClip = v74 * 0xA + p92 - 0x30;
                                                    goto L2B0;
                                                }
                                                if (v73 > 0x40000 || 5 > v73) goto L2A9;
                                                clipTensDigit = &p10[5];
                                                goto L2AA;
                                            }
                                            if (v72 > 0x40000 || 6 > v72) goto L295;
                                            clipOnesDigit = &p8[6];
                                            goto L296;
                                        }
                                        if (m > 0x40000 || m >= 0) goto L26A;
                                        basementLetter = (const char*)data_006C57E0;
                                        goto L26B;
                                    }
                                    if (k > 0x40000 || 1 > k) goto L250;
                                    tensDigit = &p3[1];
                                    goto L251;
                                }
                                if (j > 0x40000 || 2 > j) goto L23C;
                                onesDigit = textureName + 2;
                                goto L23D;
                            }
                        }
                    L2B0:;
                        s32 v75 = field<s32>(field<s32>(work, 0x29C), 0x30);
                        textureIndex = field<s32>(work, 0x2A0) + 1;
                        field<s32>(work, 0x2A0) = textureIndex;
                        v27 = field<u16>(v75, 0x28);
                    } while ((u32)v27 > (u32)textureIndex);
                }
            }
        }
    }
}

void DungeonMap::enterStage()
{
    updateFloors();
    updateFloorIcons();
    showSelectedFloor();
}

void DungeonMap::showSelectedFloor()
{
    sead::PtrArrayImpl clips;
    s32 clipBuffer[65];
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2 && sMapMgr2->getCurrentMapRoom()) {
        setFloorTexture(mSelectedFloor);
        clips.mPtrNum = 0;
        clips.mPtrNumMax = 0;
        clips.mPtrs = NULL;
        clips.setBuffer(64, clipBuffer);
        s32 shownClips = sMapMgr->getShownClips(&clips, mSelectedFloor);
        setMask(shownClips == 0 ? NULL : &clips, mSelectedFloor);
    }
    for (s32 i = 0; i < 0x21; i++) {
        ((u32)mIcons.mPtrNum > (u32)i ? (DungeonMapIcon*)mIcons.mPtrs[i] : NULL)->clear();
    }
    updateIcons();
}

void DungeonMap::executeFloorDown()
{
    s16 index = mUpAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_Standby);
}

void DungeonMap::updateIcons()
{
    sead::Vector2f linkPosition;
    sead::Vector2f iconPosition;
    void* ptrs4;
    s32 linkKind;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        MapPlacement* placement = sMapMgr2->getPlacement();
        if (placement) {
            f32 scale = placement->mScale;
            f32 offsetX = placement->mOffset.x;
            f32 offsetY = placement->mOffset.y;
            MapRoom* currentMapRoom = sMapMgr2->getCurrentMapRoom();
            if (currentMapRoom) {
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (sPlayerMgr2) {
                    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
                    f32 linkY = playerPosition->z * scale + offsetY;
                    linkPosition.x = playerPosition->x * scale + offsetX;
                    linkPosition.y = linkY;
                    if (currentMapRoom->mParam.mArgs[1] != mSelectedFloor) {
                        linkKind = 3;
                    } else if (sPlayerMgr2->getItemLevel(0x1F) == 3) {
                        linkKind = 1;
                    } else if (sPlayerMgr2->getItemLevel(0x1F) == 4) {
                        linkKind = 2;
                    } else {
                        linkKind = 0;
                    }
                    showLinkIcon(&linkPosition, (DungeonMapIconKind)linkKind, sPlayerMgr2->getPlayerId());
                }
            }
            if (sMapMgr2->getIcons(&mMapIcons, mSelectedFloor) != 0) {
                void** ptrs = mMapIcons.mPtrs;
                void** iconsEnd = &ptrs[mMapIcons.mPtrNum];
                void** p2 = ptrs;
                void** p3 = iconsEnd;
                while (p2 != p3) {
                    void* ptrs2 = *ptrs;
                    f32 x7 = field<f32>(ptrs2, 0x8);
                    f32 x8 = field<f32>(ptrs2, 0xC) + field<f32>(ptrs2, 0x0) * scale;
                    iconPosition.x = x8;
                    f32 x9 = field<f32>(*ptrs, 0x10) + x7 * scale;
                    iconPosition.y = x9;
                    iconPosition.x = x8 + offsetX;
                    iconPosition.y = x9 + offsetY;
                    void* ptrs3 = *ptrs;
                    s32 kindFlags = field<s32>(ptrs3, 0x14);
                    s32 iconIndex = field<s32>(ptrs3, 0x1C);
                    s32 v6 = (p2 >= p3);
                    s32 v7 = 0x20000001 & ~kindFlags;
                    if (v7 == 0) {
                        showIcon(&iconPosition, (DungeonMapIconKind)6, iconIndex, 0);
                    } else {
                        s32 v10 = 0x20000008 & ~kindFlags;
                        if (v10 == 0) {
                            showIcon(&iconPosition, cDungeonMapIcon_Boss, iconIndex, 0);
                        } else {
                            s32 v13 = ((v6 != 0) != 0);
                            s32 v14 = 0x20000004 & ~kindFlags;
                            if (v14 != 0) {
                                s32 v15 = 0x20000800 & ~kindFlags;
                                if (v15 != 0) {
                                    if ((0x20000002 & ~kindFlags) == 0) {
                                        showIcon(&iconPosition, (DungeonMapIconKind)7, iconIndex, 0);
                                        goto LDD;
                                    }
                                    if ((kindFlags & 16) != 0) {
                                        showIcon(&iconPosition, (DungeonMapIconKind)8, iconIndex, 0);
                                        goto LDD;
                                    }
                                    if ((kindFlags & 32) != 0) {
                                        showIcon(&iconPosition, (DungeonMapIconKind)9, iconIndex, 0);
                                        goto LDD;
                                    }
                                    if ((kindFlags & 128) != 0) {
                                        showIcon(&iconPosition, cDungeonMapIcon_Entrance, iconIndex, 0);
                                        goto LDD;
                                    }
                                    if ((kindFlags & 0x100) != 0) {
                                        showIcon(&iconPosition, cDungeonMapIcon_WarpPoint, iconIndex, 0);
                                        goto LDD;
                                    }
                                    s32 v20 = (0 != 0);
                                    s32 v21 = 0x10000200 & ~kindFlags;
                                    if (v21 != 0) {
                                        ptrs4 = *ptrs;
                                        if ((0x10000400 & ~field<s32>(ptrs4, 0x14)) != 0) goto LDD;
                                    } else {
                                        s32 v23 = ((MapIcon*)ptrs3)->isFlagOn(0);
                                        if (v23 != 0) {
                                            showIcon(&iconPosition, cDungeonMapIcon_Propeller, iconIndex, ((MapIcon*)*ptrs)->isFlagOn(0));
                                            goto LDD;
                                        }
                                        ptrs4 = *ptrs;
                                        if ((0x10000400 & ~field<s32>(ptrs4, 0x14)) != 0) goto LDD;
                                    }
                                    if (!((MapIcon*)ptrs4)->isFlagOn(0)) goto LDD;
                                    showIcon(&iconPosition, cDungeonMapIcon_Valve, iconIndex, ((MapIcon*)*ptrs)->isFlagOn(0));
                                    goto LDD;
                                }
                            }
                            showIcon(&iconPosition, (DungeonMapIconKind)5, iconIndex, 0);
                        }
                    }
                LDD:;
                    ptrs = &ptrs[1];
                    p2 = ptrs;
                    p3 = iconsEnd;
                }
            }
        }
    }
}

void DungeonMap::showLinkIcon(sead::Vector2f* position, DungeonMapIconKind kind, s32 playerId)
{
    sead::Vector2f iconPosition;
    f32 x;
    s32 ptrNum = mIcons.mPtrNum;
    void* linkIcon = ptrNum != 0 ? *mIcons.mPtrs : NULL;
    if (field<u8>(linkIcon, 0xD) != 0 || field<u8>(linkIcon, 0xE) != 0) {
        void* p2 = ptrNum != 0 ? *mIcons.mPtrs : NULL;
        if (field<u8>(p2, 0x88) == kind) {
            (ptrNum != 0 ? (DungeonMapIcon*)*mIcons.mPtrs : NULL)->playLinkAttention();
            s32 y = bits(position->y);
            void* p3 = mIcons.mPtrNum != 0 ? *mIcons.mPtrs : NULL;
            field<s32>(p3, 0x8C) = bits(position->x);
            field<s32>(p3, 0x90) = y;
            field<u8>(p3, 0xB0) = 1;
            field<u8>(p3, 0xA4) = 0;
            return;
        }
    }
    iconPosition = *position;
    (mIcons.mPtrNum != 0 ? (DungeonMapIcon*)*mIcons.mPtrs : NULL)->show(kind, &iconPosition, playerId, false);
    sortPtrArray(&mIcons, (void*)&compareDungeonMapIcons);
}

void DungeonMap::setFloorTexture(s32 floor)
{
    nw::lyt::TextureInfo textureInfo;
    if (mMapResource) {
        s32 textureNum = mTextureNum;
        s32 i = 0;
        if (textureNum > 0) {
            DungeonMapTexture* textures = mTextures;
            for (;;) {
                DungeonMapTexture* dungeonMapTexture = (u32)textureNum > (u32)i ? &textures[i] : textures;
                if (!dungeonMapTexture->mIsClip) {
                    DungeonMapTexture* dungeonMapTexture2 = (u32)textureNum > (u32)i ? &textures[i] : textures;
                    if (dungeonMapTexture2->mFloor == floor) break;
                }
                i++;
                if (textureNum <= i) return;
            }
            DungeonMapTexture* dungeonMapTexture3 = (u32)textureNum > (u32)i ? &textures[i] : textures;
            u16 width = dungeonMapTexture3->mWidth;
            f32 physicalAddress = flt(dungeonMapTexture3->mPhysicalAddress);
            u16 height = dungeonMapTexture3->mHeight;
            textureInfo.mWidth = 0;
            textureInfo.mBufferWidth = 0;
            textureInfo.mHeight = 0;
            textureInfo.mBufferHeight = 0;
            textureInfo.mTexture = 1;
            (f32&)textureInfo.mAddress = physicalAddress;
            textureInfo.mFormat = 0xB;
            field<s32>(&textureInfo, 0xC) = (u16)(0 | (u16)width) | (u16)height << 16;
            field<s32>(&textureInfo, 0x4) = (u16)(0 | width) | height << 16;
            textureInfo.unk9 = 0;
            nw::lyt::Pane* mapPicture = mMapPicture;
            nw::lyt::Material* material = mapPicture->getMaterial(0);
            ((nw::lyt::TexMap*)material->mMemory)->set(&textureInfo);
            material->mFlags &= 0xFB;
        }
    }
}

void DungeonMap::selectFloor(s32 floor)
{
    s32 string[2];
    sead::SafeString* safeString;
    DungeonMapFloorButton** p;
    s8 topFloor = mTopFloor;
    f64 clampedFloor = (f64)floor;
    f64 x2 = (f64)mBottomFloor;
    if (clampedFloor < x2) {
        clampedFloor = x2;
    } else if (clampedFloor > (f64)topFloor) {
        clampedFloor = (f64)topFloor;
    }
    s8 selectedFloor = mSelectedFloor;
    s32 newFloor = (s32)clampedFloor;
    if (newFloor == 0) newFloor = topFloor;
    s32 v2 = newFloor;
    if (selectedFloor >= v2) {
        if (selectedFloor <= v2) goto L2B;
        new (((sead::SafeString*)string)) sead::SafeString("SE_S_MAP_FLOOR_DOWN");
        safeString = ((sead::SafeString*)string);
        p = &mFloorButtons[0];
    } else {
        new (((sead::SafeString*)string)) sead::SafeString("SE_S_MAP_FLOOR_UP");
        safeString = ((sead::SafeString*)string);
        p = &mFloorButtons[0];
    }
    (*p)->playSE(*safeString, NULL);
L2B:;
    mSelectedFloor = newFloor;
    showSelectedFloor();
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(i, 4)];
        if ((*p2)->mFloor != mSelectedFloor) {
            DungeonMapFloorButton* otherButton = mFloorButtons[safeIndex(i, 4)];
            s8 state = otherButton->mStateMachine.mState;
            if (state == 2 || state == 1) otherButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOffAnim);
        } else {
            DungeonMapFloorButton* selectedButton = mFloorButtons[safeIndex(i, 4)];
            s8 state2 = selectedButton->mStateMachine.mState;
            if (state2 == 0 || state2 == 1) selectedButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOnAnim);
        }
    }
    updateArrowButtons();
    DungeonMapFloorLight* floorLight = mFloorLight;
    bool v13 = floorLight->mBrightAnim.isPlaying();
    if (!v13) return;
    floorLight->mBrightAnim.finish();
    floorLight->mBrightAnim.stop();
    floorLight->mCheckAnim.mLayout = floorLight->mLayout;
    floorLight->mCheckAnim.mIndex = 2;
    floorLight->mCheckAnim.mMode = 0;
    floorLight->mCheckAnim.play(1.0f);
}

void DungeonMap::exitStandby(s32 next)
{
    if (mFloorNum >= 5) {
        DungeonMapFloorButton* floorButtons = mFloorButtons[3];
        floorButtons->mFlags &= ~4;
    }
    s32 i = 0;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        i++;
        TouchArea* touchArea = (*p)->mTouchArea;
        touchArea->mFlags &= ~64;
    } while (i < 4);
    DungeonMapArrowButton* upButton = mUpButton;
    if (!upButton->mHasRepeated) upButton->disableTouch();
    DungeonMapArrowButton* downButton = mDownButton;
    if (downButton->mHasRepeated) return;
    downButton->disableTouch();
}

void DungeonMap::enterFloorUp()
{
    mUpAnim.stop();
    mDownAnim.play(1.0f);
    DungeonMapArrowButton* downButton = mDownButton;
    if ((downButton->mFlags & 4) == 0) downButton->mMaskAnim.play(1.0f);
    DungeonMapArrowButton* upButton = mUpButton;
    if ((upButton->mFlags & 4) == 0) upButton->mMaskAnim.play(1.0f);
    s32 i = 0;
    s32 nextFloor = (s8)((u8)mSelectedFloor + 1);
    if (nextFloor == 0) nextFloor = 1;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(i, 4)];
            if ((*p2)->mFloor != mSelectedFloor) {
                DungeonMapFloorButton** p3 = &mFloorButtons[safeIndex(i, 4)];
                if ((*p3)->mFloor == nextFloor) {
                    DungeonMapFloorButton* nextButton = mFloorButtons[safeIndex(i, 4)];
                    s8 state = nextButton->mStateMachine.mState;
                    if (state == 0 || state == 1) nextButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOnAnim);
                }
            } else {
                DungeonMapFloorButton* selectedButton = mFloorButtons[safeIndex(i, 4)];
                s8 state2 = selectedButton->mStateMachine.mState;
                if (state2 == 2 || state2 == 1) selectedButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOffAnim);
            }
        }
        i++;
    } while (i < 4);
    if (nextFloor >= mTopFloor) mUpButton->disable();
    mUpButton->playSE(sead::SafeString("SE_S_MAP_FLOOR_UP"), NULL);
}

void DungeonMap::enterStandby()
{
    if (mFloorNum >= 5) {
        DungeonMapFloorButton* floorButtons = mFloorButtons[3];
        floorButtons->mFlags |= 4;
    }
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (((*p)->mFlags & 4) == 0) {
            DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
            if ((u8)button->mStateMachine.mState == cState_Standby && !button->mIsTouchDisabled) {
                TouchArea* touchArea = button->mTouchArea;
                touchArea->mFlags |= 64;
            }
        }
    }
    if (!mIsTouchDisabled) {
        mUpButton->enableTouch();
        mDownButton->enableTouch();
    }
    mDownAnim.showFirstFrame();
}

void DungeonMap::enableTouch()
{
    mIsTouchDisabled = false;
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton* floorButtons = mFloorButtons[safeIndex(i, 4)];
        floorButtons->mIsTouchDisabled = false;
        if ((u8)floorButtons->mStateMachine.mState == cState_Standby) {
            TouchArea* touchArea = floorButtons->mTouchArea;
            touchArea->mFlags |= 64;
        }
    }
    mUpButton->unlockTouch();
    mDownButton->unlockTouch();
}

void DungeonMap::updateMask()
{
    sead::PtrArrayImpl clips;
    s32 clipBuffer[64];
    clips.mPtrNum = 0;
    clips.mPtrNumMax = 0;
    clips.mPtrs = NULL;
    clips.setBuffer(64, clipBuffer);
    s32 shownClips = sMapMgr->getShownClips(&clips, mSelectedFloor);
    setMask(shownClips == 0 ? NULL : &clips, mSelectedFloor);
}

void DungeonMap::updateFloorButtons()
{
    u16* p2;
    s32 v7;
    s32* p4;
    s32 v11;
    for (s32 i = 0; i < 4; i++) {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            s32 floor = mShownBottomFloor + i;
            if (mBottomFloor < 0 && floor >= 0) floor++;
            DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
            button->mFloor = floor;
            button->updateFloorText();
            if (mSelectedFloor != floor) {
                DungeonMapFloorButton* otherButton = mFloorButtons[safeIndex(i, 4)];
                otherButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOff);
                if (otherButton->mIsTouchDisabled) goto L3F;
                TouchArea* touchArea = otherButton->mTouchArea;
                touchArea->mFlags |= 64;
                otherButton->mTouchArea->reset();
                TouchArea* touchArea2 = otherButton->mTouchArea;
                p2 = &touchArea2->mFlags;
                v7 = touchArea2->mFlags | 2;
            } else {
                DungeonMapFloorButton* selectedButton = mFloorButtons[safeIndex(i, 4)];
                selectedButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOn);
                TouchArea* touchArea3 = selectedButton->mTouchArea;
                touchArea3->mFlags &= ~64;
                selectedButton->mTouchArea->reset();
                TouchArea* touchArea4 = selectedButton->mTouchArea;
                p2 = &touchArea4->mFlags;
                v7 = touchArea4->mFlags & ~2;
            }
            *p2 = v7;
        }
    L3F:;
    }
    for (s32 j = 0; j < 4; j++) {
        DungeonMapFloorButton** p3 = &mFloorButtons[safeIndex(j, 4)];
        if (*p3) {
            if (mFloorNum <= j) {
                DungeonMapFloorButton* hiddenButton = mFloorButtons[safeIndex(j, 4)];
                p4 = &hiddenButton->mFlags;
                v11 = hiddenButton->mFlags | 4;
            } else {
                DungeonMapFloorButton* visibleButton = mFloorButtons[safeIndex(j, 4)];
                p4 = &visibleButton->mFlags;
                v11 = visibleButton->mFlags & ~4;
            }
            *p4 = v11;
        }
    }
    if (mFloorNum >= 5) {
        DungeonMapFloorButton* floorButtons6 = mFloorButtons[3];
        floorButtons6->mFlags |= 4;
    }
}

void DungeonMap::resetArrowButtons()
{
    LayoutAnim* layoutAnim;
    LayoutAnim* layoutAnim2;
    DungeonMapArrowButton* upButton = mUpButton;
    s32 flags = upButton->mFlags;
    if (mFloorNum < 5) {
        upButton->mFlags = flags | 4;
        DungeonMapArrowButton* downButton = mDownButton;
        downButton->mFlags |= 4;
        TouchArea* touchArea = mDownButton->mTouchArea;
        if (touchArea) touchArea->mFlags &= ~64;
        TouchArea* touchArea2 = mUpButton->mTouchArea;
        if (touchArea2) touchArea2->mFlags &= ~64;
    } else {
        upButton->mFlags = flags & ~4;
        DungeonMapArrowButton* downButton2 = mDownButton;
        downButton2->mFlags &= ~4;
        TouchArea* touchArea3 = mDownButton->mTouchArea;
        if (touchArea3 && !mIsTouchDisabled) touchArea3->mFlags |= 64;
        TouchArea* touchArea4 = mUpButton->mTouchArea;
        if (touchArea4 && !mIsTouchDisabled) touchArea4->mFlags |= 64;
        DungeonMapArrowButton* upButton2 = mUpButton;
        if (upButton2) {
            if (mShownTopFloor >= mTopFloor) {
                upButton2->disable();
                layoutAnim = &upButton2->mDisableAnim;
            } else {
                upButton2->enable(!mIsTouchDisabled ? 1 : 0);
                layoutAnim = &upButton2->mEnableAnim;
            }
            layoutAnim->showLastFrame();
            DungeonMapArrowButton* upButton3 = mUpButton;
            if ((u8)upButton3->mState == 0 && (u8)upButton3->mNextState == 0) upButton3->mNextState = 1;
        }
        DungeonMapArrowButton* downButton3 = mDownButton;
        if (downButton3) {
            if (mShownBottomFloor <= mBottomFloor) {
                downButton3->disable();
                layoutAnim2 = &downButton3->mDisableAnim;
            } else {
                downButton3->enable(!mIsTouchDisabled ? 1 : 0);
                layoutAnim2 = &downButton3->mEnableAnim;
            }
            layoutAnim2->showLastFrame();
            DungeonMapArrowButton* downButton4 = mDownButton;
            if ((u8)downButton4->mState == 0 && (u8)downButton4->mNextState == 0) downButton4->mNextState = 1;
        }
    }
}

void DungeonMap::exitFloorDown(s32 next)
{
    mUpButton->enable(!mIsTouchDisabled ? 1 : 0);
}

void DungeonMap::enterFloorDown()
{
    s32 v23;
    StateMachine<DungeonMapFloorButton>* stateMachine;
    mDownAnim.stop();
    mUpAnim.play(1.0f);
    DungeonMapArrowButton* upButton = mUpButton;
    if ((upButton->mFlags & 4) == 0) upButton->mMaskAnim.play(1.0f);
    DungeonMapArrowButton* downButton = mDownButton;
    if ((downButton->mFlags & 4) == 0) downButton->mMaskAnim.play(1.0f);
    s8 selectedFloor = mSelectedFloor;
    s32 nextFloor = (s8)(selectedFloor - 1);
    s8 bottomFloor = mBottomFloor;
    if (nextFloor == 0) nextFloor = -1;
    if (bottomFloor >= nextFloor) mDownButton->disable();
    mSelectedFloor = nextFloor;
    s32 i = 0;
    s32 v9 = (s8)((u8)mShownTopFloor - 1);
    mShownTopFloor = v9;
    if (v9 == 0) mShownTopFloor = -1;
    s32 v10 = (s8)((u8)mShownBottomFloor - 1);
    mShownBottomFloor = v10;
    if (v10 == 0) mShownBottomFloor = -1;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            s8 shownBottomFloor = mShownBottomFloor;
            if (shownBottomFloor >= 0 || shownBottomFloor + i < 0) {
                DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
                button->mFloor = shownBottomFloor + i;
                button->updateFloorText();
            } else {
                DungeonMapFloorButton* button2 = mFloorButtons[safeIndex(i, 4)];
                button2->mFloor = shownBottomFloor + i + 1;
                button2->updateFloorText();
            }
        }
        i++;
    } while (i < 4);
    updateFloorIcons();
    showSelectedFloor();
    for (s32 j = 0; j < 4; j++) {
        DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(j, 4)];
        if (*p2) {
            s32 floor = (s8)mFloorButtons[safeIndex(j, 4)]->mFloor;
            if (mSelectedFloor != floor) {
                if (floor != selectedFloor) goto LA3;
                DungeonMapFloorButton* oldButton = mFloorButtons[safeIndex(j, 4)];
                oldButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOn);
                TouchArea* touchArea = oldButton->mTouchArea;
                touchArea->mFlags &= ~64;
                oldButton->mTouchArea->reset();
                TouchArea* touchArea2 = oldButton->mTouchArea;
                touchArea2->mFlags &= ~2;
                DungeonMapFloorButton* oldButton2 = mFloorButtons[safeIndex(j, 4)];
                s8 state = oldButton2->mStateMachine.mState;
                if (state != 2 && state != 1) goto LA3;
                v23 = 3;
                stateMachine = &oldButton2->mStateMachine;
            } else {
                DungeonMapFloorButton* selectedButton = mFloorButtons[safeIndex(j, 4)];
                selectedButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOff);
                if (!selectedButton->mIsTouchDisabled) {
                    TouchArea* touchArea3 = selectedButton->mTouchArea;
                    touchArea3->mFlags |= 64;
                    selectedButton->mTouchArea->reset();
                    TouchArea* touchArea4 = selectedButton->mTouchArea;
                    touchArea4->mFlags |= 2;
                }
                DungeonMapFloorButton* selectedButton2 = mFloorButtons[safeIndex(j, 4)];
                s8 state2 = selectedButton2->mStateMachine.mState;
                if (state2 != 0 && state2 != 1) goto LA3;
                v23 = 1;
                stateMachine = &selectedButton2->mStateMachine;
            }
            stateMachine->change(v23);
        }
    LA3:;
    }
    mDownButton->playSE(sead::SafeString("SE_S_MAP_FLOOR_DOWN"), NULL);
}

void DungeonMap::updateFloorIcons()
{
    for (s32 i = 0; i < 4; i++) {
        s32 iconKind = (s32)mFloorButtons[safeIndex(i, 4)];
        if (iconKind != 0) {
            DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
            iconKind = 0;
            if ((*p)->mFloor != mPlayerFloor) {
                DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(i, 4)];
                if ((*p2)->mFloor == mMarkedFloor) iconKind = 2;
            } else {
                DungeonMapFloorButton** p3 = &mFloorButtons[safeIndex(i, 4)];
                iconKind = (*p3)->mFloor == mMarkedFloor ? 3 : 1;
            }
            DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
            if (iconKind == 0) {
                iconKind = (s32)button->mLayout;
                ((AnimLayout*)iconKind)->setPaneVisible(button->mIconPane, 0);
            } else if (iconKind == 1) {
                button->mLayout->setPaneVisible(button->mIconPane, 1);
                button->mIconAnim.setFrame(0.0f);
            } else if (iconKind == 2) {
                button->mLayout->setPaneVisible(button->mIconPane, 1);
                button->mIconAnim.setFrame(1.0f);
            } else if (iconKind == 3) {
                button->mLayout->setPaneVisible(button->mIconPane, 1);
                button->mIconAnim.setFrame(2.0f);
            }
        }
    }
}

void DungeonMap::updateArrowButtons()
{
    DungeonMapArrowButton* upButton = mUpButton;
    s8 state = upButton->mState;
    if (mSelectedFloor < mTopFloor) {
        if (state == 3 && (u8)upButton->mNextState == 3 && !upButton->isTouchEnabled()) mUpButton->enable(!mIsTouchDisabled ? 1 : 0);
    } else if (state == 3 && (u8)upButton->mNextState == 3) {
        upButton->disable();
    }
    DungeonMapArrowButton* downButton = mDownButton;
    s32 state2 = (u8)downButton->mState;
    if (mSelectedFloor > mBottomFloor) {
        if (state2 == 3 && (u8)downButton->mNextState == 3 && !downButton->isTouchEnabled()) mDownButton->enable(mIsTouchDisabled ? 0 : 1);
    } else if (state2 == 3 && (u8)downButton->mNextState == 3) {
        downButton->disable();
    }
}

s32 DungeonMap::setMask(sead::PtrArrayImpl* shownClips, s32 floor)
{
    nw::lyt::TextureInfo textureInfo;
    DungeonMapMask* dungeonMapMask;
    ModelResource* mapResource = mMapResource;
    if (mapResource) {
        if ((data_007134E4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007134E4) != 0) {
            sMaskImages = &sMaskImageBuffer[0];
            sMaskImageNumMax = 64;
            sMaskImageNum = 0;
        }
        sMaskImageNum = 0;
        for (s32 i = 0; mTextureNum > i; i++) {
            s32 textureNum = mTextureNum;
            DungeonMapTexture* dungeonMapTexture = (u32)textureNum > (u32)i ? &mTextures[i] : mTextures;
            if (dungeonMapTexture->mIsClip && dungeonMapTexture->mFloor == floor) {
                if (shownClips) {
                    s32 ptrNum = shownClips->mPtrNum;
                    s8 clip = dungeonMapTexture->mClip;
                    for (s32 j = 0; ptrNum > j; j++) {
                        void* shownClip = (u32)ptrNum > (u32)j ? shownClips->mPtrs[j] : NULL;
                        if (field<s16>(shownClip, 0x2) == clip) goto L4D;
                    }
                }
                DungeonMapTexture* textures = mTextures;
                if ((u32)textureNum > (u32)i) textures = &textures[i];
                void** p2 = &textures->mImage;
                s32 sMaskImageNum2 = sMaskImageNum;
                if (sMaskImageNum2 < sMaskImageNumMax) {
                    void** sMaskImages2 = sMaskImages;
                    void* image = *p2;
                    sMaskImageNum = sMaskImageNum2 + 1;
                    sMaskImages2[sMaskImageNum2] = image;
                }
            }
        L4D:;
        }
        void** sMaskImages3 = sMaskImages;
        s32 sMaskImageNum3 = sMaskImageNum;
        s32 maskIndex = 1 - mCurrentMask;
        s32 k = 0;
        for (;;) {
            dungeonMapMask = &mMasks[safeIndex(k, 2)];
            if (sMaskImageNum3 == dungeonMapMask->mClipNum) {
                DungeonMapMask* dungeonMapMask2 = &mMasks[safeIndex(k, 2)];
                s32 m = 0;
                if (sMaskImageNum3 > 0) {
                    s32 clipNum = dungeonMapMask2->mClipNum;
                    void** clipImages = dungeonMapMask2->mClipImages;
                    do {
                        void** p3 = (u32)sMaskImageNum3 > (u32)m ? &sMaskImages3[m] : sMaskImages3;
                        void** p4 = (u32)clipNum > (u32)m ? &clipImages[m] : clipImages;
                        if (*p3 != *p4) goto L75;
                        m++;
                    } while (sMaskImageNum3 > m);
                }
                maskIndex = k;
                goto LBF;
            }
        L75:;
            k++;
            if (k < 2) continue;
            break;
        LBF:;
            s32 physicalAddress = nngxGetPhysicalAddr(mMasks[safeIndex(maskIndex, 2)].mImage);
            textureInfo.mWidth = 0;
            textureInfo.mBufferWidth = 0;
            textureInfo.mHeight = 0;
            textureInfo.mBufferHeight = 0;
            textureInfo.mFormat = 0x13;
            textureInfo.mAddress = physicalAddress;
            field<s32>(&textureInfo, 0x4) = 0x1000100;
            textureInfo.mTexture = 1;
            field<s32>(&textureInfo, 0xC) = 0x1000100;
            textureInfo.unk9 = 0;
            nw::lyt::Pane* maskPicture = mMaskPicture;
            nw::lyt::Material* material = maskPicture->getMaterial(0);
            mapResource = (ModelResource*)material->mMemory;
            ((nw::lyt::TexMap*)mapResource)->set(&textureInfo);
            material->mFlags &= 0xFB;
            mCurrentMask = maskIndex;
            return (s32)mapResource;
        }
        __aeabi_memclr(mMasks[safeIndex(maskIndex, 2)].mImage, 0x8000);
        s32 sMaskImageNum4 = sMaskImageNum;
        if (sMaskImageNum4 == 0) {
            mMasks[safeIndex(maskIndex, 2)].mClipNum = 0;
            goto LBF;
        }
        s32 n = 0;
        if (sMaskImageNum4 > 0) {
            DungeonMapMask* dungeonMapMask3 = &mMasks[maskIndex];
            do {
                s32 outWords = (s32)((u8*)((u32)maskIndex < 2 ? dungeonMapMask3 : &mMasks[0])->mImage + -0x4);
                s32 inWords = (s32)((u8*)*((u32)sMaskImageNum > (u32)n ? &sMaskImages[n] : sMaskImages) + -0x4);
                if ((0x2000 & 1) != 0) {
                    s32 v6 = field<s32>(inWords, 0x4);
                    inWords += 4;
                    field<s32>(outWords, 0x4) |= v6;
                    outWords += 4;
                }
                s32 pairNum = 0x2000 >> 1;
                if (pairNum != 0) {
                    do {
                        pairNum--;
                        field<s32>(outWords, 0x4) |= field<s32>(inWords, 0x4);
                        s32 v8 = field<s32>(inWords, 0x8);
                        inWords += 8;
                        field<s32>(outWords, 0x8) = v8 | field<s32>(outWords, 0x8);
                        outWords += 8;
                    } while (pairNum != 0);
                }
                n++;
            } while (n < sMaskImageNum4);
        }
        s32 sMaskImageNum5 = sMaskImageNum;
        DungeonMapMask* dungeonMapMask4 = &mMasks[safeIndex(maskIndex, 2)];
        memcpy(dungeonMapMask4->mClipImages, sMaskImages, sMaskImageNum5 << 2);
        if ((u32)dungeonMapMask4->mClipNumMax < (u32)sMaskImageNum5) goto LBF;
        dungeonMapMask4->mClipNum = sMaskImageNum5;
        goto LBF;
    }
    return (s32)mapResource;
}

void DungeonMap::moveFloorLight()
{
    s32 index;
    s8 selectedFloor = mSelectedFloor;
    if (mFloorNum <= 4) {
        index = 0;
        for (;;) {
            DungeonMapFloorButton** p = &mFloorButtons[safeIndex(index, 4)];
            if ((*p)->mFloor == selectedFloor) break;
            index++;
            if (index >= 4) goto L2F;
        }
        if (index != 0) goto L10;
    }
L2F:;
    index = selectedFloor <= mBottomFloor ? 0 : (mTopFloor <= selectedFloor ? 2 : 1);
L10:;
    nw::lyt::Pane* rootPane = mFloorLight->mLayout->mLayout->mRootPane;
    rootPane->mTranslate = mFloorButtonPanes[safeIndex(index, 4)]->mTranslate;
    rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    DungeonMapFloorLight* floorLight = mFloorLight;
    floorLight->mCheckAnim.mLayout = floorLight->mLayout;
    floorLight->mCheckAnim.mIndex = 0;
    floorLight->mCheckAnim.mMode = 0;
    floorLight->mCheckAnim.showLastFrame();
    floorLight->mBrightAnim.play(1.0f);
}

void DungeonMap::updateNameText()
{
    MessageInfo messageInfo;
    if (mNameText) {
        messageInfo.mIndex = -1;
        messageInfo.mText = NULL;
        messageInfo.mFile = NULL;
        messageInfo.mSize = 0;
        sead::FixedSafeString<32> label;
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2) {
            switch (sStageMgr2->mLocation.mCourse - 9) {
            case 0:
                label.format("loc_name_east");
                break;
            case 1:
                label.format("loc_name_wind");
                break;
            case 2:
                label.format("loc_name_hera");
                break;
            case 3:
                label.format("loc_name_inside_castle");
                break;
            case 4:
                label.format("loc_name_dark");
                break;
            case 5:
                label.format("loc_name_water");
                break;
            case 6:
                label.format("loc_name_dokuro");
                break;
            case 7:
                label.format("loc_name_hagure_ajito");
                break;
            case 8:
                label.format("loc_name_ice");
                break;
            case 9:
                label.format("loc_name_sand");
                break;
            case 10:
                label.format("loc_name_kame");
                break;
            case 11:
                label.format("loc_name_ganon");
                break;
            case 12:
                label.format("loc_name_Boss");
                break;
            default:
                break;
            }
        }
        if (sMessageMgr->getMessage(&messageInfo, "LocationNameUpper", label)) {
            sead::WFixedSafeString<32> text;
            s32 length = messageInfo.copyText(&text);
            const char16* p = text.cstr();
            nw::lyt::Pane* nameText = mNameText;
            vcall<void>(nameText, 0x60, (s32)p, 0, (u16)length);
        }
    }
}

void DungeonMap::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    nngx::Command* command;
    if (mLayout) {
        s32 flags = mFlags;
        if ((flags & 4) == 0 && (flags & 16) == 0) {
            updateSlideViewport();
            s32 i = 0;
            if (mFloorNum != 4) {
                do {
                    nw::lyt::Pane* floorButtonPanes = mFloorButtonPanes[safeIndex(i, 4)];
                    if (floorButtonPanes) {
                        u8 flags2 = floorButtonPanes->mFlags;
                        if ((flags2 & 1) != 0) floorButtonPanes->mFlags = flags2 & 0xFE;
                    }
                    i++;
                } while (i < 4);
                mLayout->setPaneVisible(mUpButtonPane, 0);
                mLayout->setPaneVisible(mDownButtonPane, 0);
                AnimLayout* layout = mLayout;
                if (field<s32>(layout, 0x10) == 0) {
                    GameLayout* layout2 = layout->mLayout;
                    if (layout2) setCurrentCommand(drawer->drawLayout(getCurrentCommand(), layout2, drawInfo));
                }
                sead::FrameBuffer* sCurrentFrameBuffer2 = sCurrentFrameBuffer;
                sead::Viewport viewport(sCurrentFrameBuffer2);
                mSlideViewport.applyScissor(sCurrentFrameBuffer2);
                if ((mFloorButtons[3]->mFlags & 4) != 0) {
                    if ((mFloorButtons[0]->mFlags & 4) != 0) goto LD6;
                } else if ((u8)mStateMachine.mState == cState_FloorDown && !mUpButton->mMaskAnim.isPlaying()) {
                    if ((mFloorButtons[0]->mFlags & 4) != 0) goto LD6;
                } else {
                    mLayout->setPaneVisible(mFloorButtonPanes[3], 1);
                    AnimLayout* layout3 = mLayout;
                    nw::lyt::DrawInfo* drawInfo2 = &sLayoutMgr->mDrawInfo;
                    if (field<s32>(layout3, 0x10) == 0) {
                        AnimLayout* parent = layout3->mParent;
                        if (!parent) {
                            GameLayout* layout4 = layout3->mLayout;
                            layout4->calculate(drawInfo2, true);
                        } else {
                            GameLayout* layout5 = parent->mLayout;
                            layout5->calculate(drawInfo2, true);
                        }
                    }
                    drawInfo->mLayout = mLayout->mLayout;
                    nw::lyt::Pane* floorButtonPanes2 = mFloorButtonPanes[3];
                    if (!floorButtonPanes2) {
                        if ((mFloorButtons[0]->mFlags & 4) != 0) goto LD6;
                    } else {
                        setCurrentCommand(drawer->drawPane(getCurrentCommand(), floorButtonPanes2, drawInfo));
                        if ((mFloorButtons[0]->mFlags & 4) != 0) goto LD6;
                    }
                }
                if ((u8)mStateMachine.mState != cState_FloorUp || mDownButton->mMaskAnim.isPlaying()) {
                    mLayout->setPaneVisible(mFloorButtonPanes[0], 1);
                    AnimLayout* layout6 = mLayout;
                    nw::lyt::DrawInfo* drawInfo3 = &sLayoutMgr->mDrawInfo;
                    if (field<s32>(layout6, 0x10) == 0) {
                        AnimLayout* parent2 = layout6->mParent;
                        if (!parent2) {
                            GameLayout* layout7 = layout6->mLayout;
                            layout7->calculate(drawInfo3, true);
                        } else {
                            GameLayout* layout8 = parent2->mLayout;
                            layout8->calculate(drawInfo3, true);
                        }
                    }
                    drawInfo->mLayout = mLayout->mLayout;
                    nw::lyt::Pane* floorButtonPanes3 = mFloorButtonPanes[0];
                    if (floorButtonPanes3) setCurrentCommand(drawer->drawPane(getCurrentCommand(), floorButtonPanes3, drawInfo));
                }
            LD6:;
                for (s32 j = 1; j < 3; j++) {
                    DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(j, 4)];
                    if (((*p2)->mFlags & 4) == 0) {
                        AnimLayout* layout9 = mLayout;
                        nw::lyt::Pane* floorButtonPanes4 = mFloorButtonPanes[safeIndex(j, 4)];
                        if (floorButtonPanes4) {
                            u8 flags3 = floorButtonPanes4->mFlags;
                            if ((flags3 & 1) == 0) {
                                floorButtonPanes4->mFlags = flags3 & 0xFE | 1;
                                layout9->mFlags |= 2;
                            }
                        }
                        drawInfo->mLayout = mLayout->mLayout;
                        nw::lyt::Pane* floorButtonPanes5 = mFloorButtonPanes[safeIndex(j, 4)];
                        if (floorButtonPanes5) setCurrentCommand(drawer->drawPane(getCurrentCommand(), floorButtonPanes5, drawInfo));
                    }
                }
                viewport.applyScissor(sCurrentFrameBuffer2);
                if ((mUpButton->mFlags & 4) != 0) {
                    if ((mDownButton->mFlags & 4) != 0) goto L13A;
                } else {
                    mLayout->setPaneVisible(mUpButtonPane, 1);
                    drawInfo->mLayout = mLayout->mLayout;
                    nw::lyt::Pane* upButtonPane = mUpButtonPane;
                    if (!upButtonPane) {
                        if ((mDownButton->mFlags & 4) != 0) goto L13A;
                    } else {
                        setCurrentCommand(drawer->drawPane(getCurrentCommand(), upButtonPane, drawInfo));
                        if ((mDownButton->mFlags & 4) != 0) goto L13A;
                    }
                }
                mLayout->setPaneVisible(mDownButtonPane, 1);
                drawInfo->mLayout = mLayout->mLayout;
                nw::lyt::Pane* downButtonPane = mDownButtonPane;
                if (!downButtonPane) goto L13A;
                command = drawer->drawPane(getCurrentCommand(), downButtonPane, drawInfo);
            } else {
                do {
                    DungeonMapFloorButton** p3 = &mFloorButtons[safeIndex(i, 4)];
                    if (((*p3)->mFlags & 4) == 0) {
                        AnimLayout* layout10 = mLayout;
                        nw::lyt::Pane* floorButtonPanes6 = mFloorButtonPanes[safeIndex(i, 4)];
                        if (floorButtonPanes6) {
                            u8 flags4 = floorButtonPanes6->mFlags;
                            if ((flags4 & 1) == 0) {
                                floorButtonPanes6->mFlags = flags4 & 0xFE | 1;
                                layout10->mFlags |= 2;
                            }
                        }
                    }
                    i++;
                } while (i < 4);
                AnimLayout* layout11 = mLayout;
                if (field<s32>(layout11, 0x10) != 0) goto L13A;
                GameLayout* layout12 = layout11->mLayout;
                if (!layout12) goto L13A;
                nngx::Command* currentCommand = getCurrentCommand();
                command = drawer->drawLayout(currentCommand, layout12, drawInfo);
            }
            setCurrentCommand(command);
        L13A:;
            s32 k = 32;
            do {
                void* p4 = (u32)mIcons.mPtrNum > (u32)k ? mIcons.mPtrs[k] : NULL;
                if ((field<s32>(p4, 0x18) & 2) != 0) vcall<void>(p4, 0x10, (s32)drawer, (s32)drawInfo);
                k--;
            } while (k >= 0);
        }
    }
}

void DungeonMap::update()
{
    Widget::update();
    for (s32 i = 0; i < 0x21; i++) {
        void* icon = (u32)mIcons.mPtrNum > (u32)i ? mIcons.mPtrs[i] : NULL;
        bool isIconActive = ((Widget*)icon)->isActive();
        if (isIconActive) vcall<void>(icon, 0xC);
    }
}

DungeonMap::DungeonMap()
{
    mDownAnim.mMode = 0;
    mDownAnim.mIndex = -1;
    mDownAnim.mFrame = 0.0f;
    mDownAnim.mLayout = NULL;
    mUpAnim.mMode = 0;
    mUpAnim.mIndex = -1;
    mUpAnim.mFrame = 0.0f;
    mUpAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mNameText = NULL;
    mFloorLight = NULL;
    mUpButton = NULL;
    mDownButton = NULL;
    mTopFloor = 3;
    mBottomFloor = 1;
    mShownTopFloor = 3;
    mShownBottomFloor = 1;
    mPlayerFloor = 2;
    mMarkedFloor = 4;
    mSelectedFloor = 0;
    mHasFloors = false;
    mIcons.mPtrNum = 0;
    mIcons.mPtrNumMax = 0;
    mIcons.mPtrs = NULL;
    mIcons.setBuffer(0x21, (void*)mIconBuffer);
    mMapIcons.mPtrNum = 0;
    mMapIcons.mPtrNumMax = 0;
    mMapIcons.mPtrs = NULL;
    mSlideAreaPane = NULL;
    mUpButtonPane = NULL;
    mDownButtonPane = NULL;
    mMapResource = NULL;
    mMapPicture = NULL;
    mMaskPicture = NULL;
    mCurrentMask = 1;
    mTextureNum = 0;
    mTextureNumMax = 0;
    mTextures = NULL;
    mIsTouchDisabled = false;
    mPriority = 0x83;
    AnimLayout* p2 = new AnimLayout();
    mLayout = p2;
    (p2)->load(sDungeonMapLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "Down", NULL);
    layout->addTrack(1, "Up", NULL);
    mDownAnim.mLayout = layout;
    mDownAnim.mIndex = 0;
    mDownAnim.mMode = 0;
    mUpAnim.mLayout = layout;
    mUpAnim.mIndex = 1;
    mUpAnim.mMode = 0;
    void* p3 = operator new(0x98);
    void* p4 = p3;
    if (p4) {
        new (p4) DungeonMapArrowButton(layout, "L_UpButton_00");
        p3 = p4;
    }
    mUpButton = (DungeonMapArrowButton*)p3;
    void* p5 = operator new(0x98);
    void* p6 = p5;
    if (p6) {
        new (p6) DungeonMapArrowButton(layout, "L_DownButton_00");
        p5 = p6;
    }
    mDownButton = (DungeonMapArrowButton*)p5;
    mUpButtonPane = mLayout->findPane("L_UpButton_00");
    mDownButtonPane = mLayout->findPane("L_DownButton_00");
    mFloorButtons[3] = new DungeonMapFloorButton(layout, "L_FloorButton_00", mBottomFloor + 3, 0);
    mFloorButtons[2] = new DungeonMapFloorButton(layout, "L_FloorButton_01", mBottomFloor + 2, 0);
    mFloorButtons[1] = new DungeonMapFloorButton(layout, "L_FloorButton_02", mBottomFloor + 1, 0);
    mFloorButtons[0] = new DungeonMapFloorButton(layout, "L_FloorButton_03", mBottomFloor, 1);
    mFloorButtonPanes[0] = mLayout->findPane("L_FloorButton_03");
    mFloorButtonPanes[1] = mLayout->findPane("L_FloorButton_02");
    mFloorButtonPanes[2] = mLayout->findPane("L_FloorButton_01");
    mFloorButtonPanes[3] = mLayout->findPane("L_FloorButton_00");
    s32 i = 0;
    do {
        DungeonMapFloorButton* floorButtons = mFloorButtons[safeIndex(i, 4)];
        nw::lyt::Pane** p12 = &mTouchPanes[safeIndex(i, 4)];
        i++;
        *p12 = floorButtons->mTouchPane;
    } while (i < 4);
    mFloorLight = new DungeonMapFloorLight();
    for (s32 j = 0; j < 0x21; j++) {
        void* p14 = operator new(0xB4);
        void* p15 = p14;
        if (p15) {
            new (p15) DungeonMapIcon(layout, "P_SampleMap_00");
            p14 = p15;
        }
        s32 ptrNum = mIcons.mPtrNum;
        if (ptrNum < mIcons.mPtrNumMax) {
            mIcons.mPtrs[ptrNum] = p14;
            mIcons.mPtrNum++;
        }
    }
    sead::allocatePtrArrayBuffer(&mMapIcons, 64, NULL, 4);
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Standby, "cState_Standby", &DungeonMap::enterStandby, &DungeonMap::executeStandby, &DungeonMap::exitStandby);
    mStateMachine.registerState(cState_FloorUp, "cState_FloorUp", &DungeonMap::enterFloorUp, &DungeonMap::executeFloorUp, &DungeonMap::exitFloorUp);
    mStateMachine.registerState(cState_FloorDown, "cState_FloorDown", &DungeonMap::enterFloorDown, &DungeonMap::executeFloorDown, &DungeonMap::exitFloorDown);
    mStateMachine.change(cState_Standby);
    nw::lyt::Pane* namePane = mLayout->findPane(sDungeonMapNamePaneName);
    if (namePane) {
        s32 runtimeTypeInfo = namePane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L1E2;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    namePane = NULL;
L1E2:;
    mNameText = namePane;
    updateNameText();
    nw::lyt::Pane* mapPane = mLayout->findPane(sDungeonMapSamplePaneName);
    if (mapPane) {
        s32 runtimeTypeInfo7 = mapPane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sPictureTypeInfo) goto L1F5;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    mapPane = NULL;
L1F5:;
    mMapPicture = mapPane;
    nw::lyt::Pane* maskPane = mLayout->findPane(sDungeonMapMaskPaneName);
    if (maskPane) {
        s32 runtimeTypeInfo13 = maskPane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo13 == (u32)(s32)&sPictureTypeInfo) goto L206;
            runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
        } while (runtimeTypeInfo13 != 0);
    }
    maskPane = NULL;
L206:;
    mMaskPicture = maskPane;
    mSlideAreaPane = mLayout->findPane("N_SlideAreaCenter_00");
    addChild(mUpButton);
    addChild(mDownButton);
    addChild(mFloorLight);
    for (s32 k = 0; k < 4; k++) {
        DungeonMapFloorButton** p17 = &mFloorButtons[safeIndex(k, 4)];
        if (*p17) addChild(mFloorButtons[safeIndex(k, 4)]);
    }
}

void DungeonMapIcon::playLinkAttention()
{
    if (mLinkAttentionAnim.isPlaying() || !sPlayerMgr->isPlayerState(0x86)) return;
    mLinkAttentionAnim.play(1.0f);
}

void DungeonMapIcon::show(DungeonMapIconKind kind, sead::Vector2f* position, s32 index, bool isOn)
{
    nw::lyt::Pane** p;
    nw::lyt::Pane** p2;
    LayoutAnim* layoutAnim;
    AnimLayout* layout;
    switch (kind) {
    case cDungeonMapIcon_Link: case 1: case 2: case cDungeonMapIcon_LinkOtherFloor:
        mLayout->setPaneVisible(mPanes[3], 1);
        mPictureAnim.mLayout = mLayout;
        mPictureAnim.mIndex = 5;
        mPictureAnim.mMode = 5;
        mPictureAnim.setFrame(kind == cDungeonMapIcon_Link ? 0.0f : (kind == (DungeonMapIconKind)1 ? 1.0f : (kind == (DungeonMapIconKind)2 ? 2.0f : 3.0f)));
        goto L86;
    case cDungeonMapIcon_Boss:
        p = &mPanes[2];
        goto L30;
    case 5: case 6: case 7:
        mLayout->setPaneVisible(mPanes[1], 1);
        layout = mLayout;
        mInLayout = layout;
        mInAnim = 0;
        mInMode = 0;
        mPictureAnim.mLayout = layout;
        mPictureAnim.mIndex = 4;
        layoutAnim = &mPictureAnim;
        mPictureAnim.mMode = 0;
        if (kind == (DungeonMapIconKind)5) goto L68;
        if (kind == (DungeonMapIconKind)6) {
            layoutAnim->play(0.0f);
            AnimLayout* layout2 = mLayout;
            s16 index2 = mPictureAnim.mIndex;
            AnimLayoutTrack* tracks = layout2->mTracks;
            if ((u32)layout2->mTrackNum > (u32)index2) tracks = &tracks[index2];
            tracks->mFrame = 1.0f;
            tracks->mTransform->mFrame = 1.0f;
            goto L86;
        }
        break;
    case 8: case 9:
        mLayout->setPaneVisible(mPanes[0], 1);
        mPictureAnim.mLayout = mLayout;
        mPictureAnim.mIndex = 3;
        layoutAnim = &mPictureAnim;
        mPictureAnim.mMode = 0;
        if (kind != (DungeonMapIconKind)8) goto L68;
        break;
    case cDungeonMapIcon_Valve:
        p = &mPanes[4];
        goto L30;
    case cDungeonMapIcon_Propeller:
        p2 = &mPanes[5];
        goto L75;
    case cDungeonMapIcon_WarpPoint:
        mLayout->setPaneVisible(mPanes[6], 1);
        mInLayout = mLayout;
        mInAnim = 7;
        mInMode = 0;
        goto L86;
    case cDungeonMapIcon_Entrance:
        p2 = &mPanes[7];
        goto L75;
    default:
        goto L86;
    }
    layoutAnim->showFirstFrame();
    goto L86;
L68:;
    layoutAnim->showLastFrame();
    goto L86;
L30:;
    mLayout->setPaneVisible(*p, 1);
    mInLayout = mLayout;
    mInAnim = 0;
    mInMode = 0;
    goto L86;
L75:;
    mLayout->setPaneVisible(*p2, 1);
L86:;
    ((LayoutAnim*)&mInMode)->setFrame(0);
    mKind = kind;
    mFlags &= ~4;
    mPosition = *position;
    updatePosition();
    mIndex = index;
    mIsOn = isOn;
    if ((u8)mState == 0 && (u8)mNextState == 0) mNextState = 1;
    mIsUpdated = true;
}

bool CourseInfo::isSavedFlagOn(s32 num)
{
    s32 flag = mSavedFlags[((u32)num >> 5)] & lsl(1, num & 0x1F);
    if (flag != 0) flag = 1;
    return flag;
}

s32 CourseInfo::getIcons(sead::PtrArrayImpl* outIcons, StageLocation* location, s32 floor)
{
    s32 ptrNum;
    if (!outIcons) return 0;
    s32 i = 0;
    outIcons->mPtrNum = i;
    s32 num = mIcons.mNum;
    MapIcon* icons = mIcons.mIcons;
    if ((u32)(location->mCourse - 9) > 0xC) {
        if (num == 0) return outIcons->mPtrNum;
        for (;;) {
            MapIcon* mapIcon = &icons[i];
            if ((s32)(mapIcon->mKindFlags & 0x40000000) == 0 && (mapIcon->mFlagNums[0] == 0 || mapIcon->isFlagOn(0)) && !icons[i].isFlagOn(1)) {
                ptrNum = outIcons->mPtrNum;
                if (ptrNum >= outIcons->mPtrNumMax) break;
                outIcons->mPtrs[ptrNum] = &icons[i];
                outIcons->mPtrNum++;
            }
            i++;
            if (i == num) return outIcons->mPtrNum;
        }
    } else {
        if (num == 0) return outIcons->mPtrNum;
        for (;;) {
            MapIcon* mapIcon2 = &icons[i];
            u32 kindFlags = mapIcon2->mKindFlags;
            if ((s32)(kindFlags & 0x40000000) == 0 && ((s32)(kindFlags & 0x10000000) != 0 || mapIcon2->mFlagNums[0] == 0 || mapIcon2->isFlagOn(0)) && !icons[i].isFlagOn(1)) {
                MapIcon* mapIcon3 = &icons[i];
                if (mapIcon3->mFloor == floor && ((s32)(mapIcon3->mKindFlags & 0x20000000) == 0 || (s32)(mSavedFlags[0] & 1) != 0)) {
                    ptrNum = outIcons->mPtrNum;
                    if (ptrNum >= outIcons->mPtrNumMax) break;
                    outIcons->mPtrs[ptrNum] = mapIcon3;
                    outIcons->mPtrNum++;
                }
            }
            i++;
            if (i == num) return outIcons->mPtrNum;
        }
    }
    return ptrNum;
}

s32 CourseInfo::getShownClips(sead::PtrArrayImpl* outClips, StageLocation* location, s32 floor)
{
    s32 ptrNum;
    if (outClips && (u32)(location->mCourse - 9) <= 0xC) {
        s32 i = 0;
        outClips->mPtrNum = i;
        DungeonMapClip* clips = mClips;
        if (clips) {
            s32 clipNum = mClipNum;
            s32 j = 0;
            if (clipNum != 0) {
                for (;;) {
                    DungeonMapClip* dungeonMapClip = &clips[i];
                    if (dungeonMapClip->mFloor == floor && (s32)(mKinStaFlags[((u32)j >> 5)] & lsl(1, j & 0x1F)) != 0) {
                        ptrNum = outClips->mPtrNum;
                        if (outClips->mPtrNumMax <= ptrNum) break;
                        outClips->mPtrs[ptrNum] = dungeonMapClip;
                        outClips->mPtrNum++;
                    }
                    i++;
                    j++;
                    if (i == clipNum) return outClips->mPtrNum;
                }
                return ptrNum;
            }
            return outClips->mPtrNum;
        }
    }
    return 0;
}

void sead::Viewport::applyScissor(sead::FrameBuffer* frameBuffer)
{
    sead::Vector2f position;
    sead::Vector2f size;
    f32 x;
    getOnFrameBufferPos(&position, frameBuffer);
    getOnFrameBufferSize(&size, frameBuffer);
    sead::Graphics* sGraphics2 = sGraphics;
    sGraphics2->setScissorImpl(position.x, position.y, size.x, size.y);
}

MapPlacement* MapMgr::getPlacement()
{
    s32 environmentName[3];
    s32 keyChar;
    s32 nodeChar;
    getEnvironmentName(((sead::SafeString*)environmentName), sStageMgr->mLocation.mCourse);
    u32 node = mStageInfo.mFlags;
    s32 placement = 0;
    if ((s32)node != 0) {
    LE:;
        for (;;) {
            ((sead::SafeString*)environmentName)->assureTermination();
            const char* key = ((sead::SafeString*)environmentName)->cstr();
            const char* nodeKey = ((sead::SafeString*)((s32)node + 16))->cstr();
            if (key == nodeKey) break;
            const char* stringTop = ((sead::SafeString*)environmentName)->mStringTop;
            s32 i = 0;
            for (;;) {
                keyChar = (s8)stringTop[i];
                if (keyChar == 0 && nodeKey[i] == 0) goto L32;
                if (keyChar == 0) break;
                nodeChar = (s8)nodeKey[i];
                if (nodeChar != 0) {
                    if (keyChar < nodeChar) break;
                    if (keyChar <= nodeChar) {
                        i++;
                        if (0x40000 > i) continue;
                        goto L32;
                    }
                }
                node = field<s32>(node, 0x8);
            L3A:;
                if ((s32)node != 0) goto LE;
                return (MapPlacement*)placement;
            }
            node = field<s32>(node, 0x4);
            goto L3A;
        }
    L32:;
        if ((s32)node != 0) placement = (s32)node + 0x18;
    }
    return (MapPlacement*)placement;
}

s32 MapMgr::getFloorNum()
{
    if ((u32)(sStageMgr->mLocation.mCourse - 9) <= 0xC) {
        CourseInfo* courseInfo = mCourseInfo;
        s32 topFloor = courseInfo->mTopFloor;
        s16 bottomFloor = courseInfo->mBottomFloor;
        s32 floorProduct = (s16)topFloor * (s16)bottomFloor;
        if (floorProduct != 0) {
            if (floorProduct < 0) return topFloor + ((bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F));
            if (topFloor <= 0) topFloor = (bottomFloor ^ bottomFloor >> 0x1F) - (bottomFloor >> 0x1F);
            return topFloor;
        }
    }
    return 1;
}

s32 MapMgr::getIcons(sead::PtrArrayImpl* outIcons, s32 floor)
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mIsCourseLoading) return 0;
    return mCourseInfo->getIcons(outIcons, &sStageMgr2->mLocation, floor);
}

s32 MapMgr::getShownClips(sead::PtrArrayImpl* outClips, s32 floor)
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mIsCourseLoading) return 0;
    return mCourseInfo->getShownClips(outClips, &sStageMgr2->mLocation, floor);
}
