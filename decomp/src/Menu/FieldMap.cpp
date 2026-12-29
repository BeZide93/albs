#include "Menu/MapSlitPosition.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/Vector4f.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/AreaMapArrow.hpp"
#include "Menu/DestinationIcon.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FieldMapSlit.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapArrowButton.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSlits.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Menu/Pin.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinSticked.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Menu/WindowTouchedCheck.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays13.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

extern u8 data_006F2C0C[];

void SoundHandle::setTempoRatio(f32 ratio)
{
    SndObj* sndObj = mSndObj;
    if (!sndObj) return;
    sndObj->setTempoRatio(ratio);
}

void MapSlits::setSmallAlpha(f32 alpha)
{
    if (alpha < 0.0f) {
        alpha = 0.0f;
    } else if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    mSmallAlpha = alpha;
}

// Writes the mesh that isn't being drawn, 29 slits at most of each size.
void MapSlits::updateMeshes()
{
    s32 vertices[19];
    s32 nextBufferIndex = 1 - mBufferIndex;
    mBufferIndex = nextBufferIndex;
    s32 buffer = (s32)((u8*)this + nextBufferIndex * 20);
    s32 mesh = field<s32>(buffer, 0x24);
    s32 meshEnd = mesh + (field<s32>(buffer, 0x1C) << 2);
    while (mesh != meshEnd) {
        s32 clearedMesh = field<s32>(mesh, 0x0);
        mesh += 4;
        field<s32>(clearedMesh, 0x15E4) = 0;
    }
    s32 slit = (s32)((u8*)mSlits.mNext + -0x4C);
    while (slit != (s32)((u8*)this + -0x8)) {
        s32 i = 0;
        f32 centerX = sMapSlitsCenterX;
        f32 sMapSlitsCenterY2 = sMapSlitsCenterY;
        do {
            s32 vertexOffset = i * 3;
            i++;
            s32 sourceVertex = slit + (vertexOffset << 2);
            s32 vertex = (s32)vertices + (vertexOffset << 2);
            field<f32>(vertex, 0x0) = field<f32>(sourceVertex, 0x0) - centerX;
            field<f32>(vertex, 0x4) = field<f32>(sourceVertex, 0x4) - sMapSlitsCenterY2;
            field<s32>(vertex, 0x8) = field<s32>(sourceVertex, 0x8);
        } while (i < 6);
        s32 bufferIndex = mBufferIndex;
        s32 meshIndex = field<s32>(slit, 0x48);
        s32 buffer2 = (s32)((u8*)this + bufferIndex * 20);
        s32 slitMesh = (u32)field<s32>(buffer2, 0x1C) > (u32)meshIndex ? field<s32>(field<s32>(buffer2, 0x24), meshIndex * 4) : 0;
        s32 slitCount = field<s32>(slitMesh, 0x15E4);
        if ((u32)slitCount < 0x3A) {
            s32 floatIndex = slitCount * 0x12;
            if ((u32)floatIndex < 0x20A) {
                memcpy((void*)(slitMesh + (floatIndex << 2)), vertices, 0x48);
                field<s32>(slitMesh, 0x15E4)++;
            }
        }
        slit = field<s32>(slit, 0x50) - 0x4C;
    }
    s32 bufferIndex2 = mBufferIndex;
    s32 buffer3 = (s32)((u8*)this + bufferIndex2 * 20);
    s32 usedMesh = field<s32>(buffer3, 0x24);
    s32 usedMeshEnd = usedMesh + (field<s32>(buffer3, 0x1C) << 2);
    while (usedMesh != usedMeshEnd) {
        s32 drawnMesh = field<s32>(usedMesh, 0x0);
        s32 drawnSlitCount = field<s32>(drawnMesh, 0x15E4);
        field<s32>(drawnMesh, 0x15DC) = drawnSlitCount * 6;
        ((nn::gr::Vertex*)(field<s32>(usedMesh, 0x0) + 0xE48))->enableAttribute(mColorSymbol, 4, *(sead::Vector4f*)mColors);
        usedMesh += 4;
    }
}

void MapSlits::add(MapSlitPosition* position, s32 isLarge)
{
    if (mSlitNum < mSlitMax) {
        MapSlit* freeSlits = mFreeSlits;
        if (freeSlits) {
            mFreeSlits = (MapSlit*)bits(freeSlits->mVertices[0].x);
            freeSlits->mIsLarge = 0;
            freeSlits->mListNode.mPrev = NULL;
            freeSlits->mListNode.mNext = NULL;
        }
        mSlits.insertFront(&freeSlits->mListNode);
        mSlitNum++;
        if (freeSlits) {
            f32 halfHeight = isLarge == 1 ? 8.0f : 4.0f;
            s32 vertexIndex = 0;
            s32 movedVertexNum = vertexIndex;
            freeSlits->mVertices[0].y = -halfHeight;
            freeSlits->mVertices[1].y = halfHeight;
            freeSlits->mVertices[2].x = 4.0f;
            freeSlits->mVertices[2].y = halfHeight;
            freeSlits->mVertices[3].y = -halfHeight;
            freeSlits->mVertices[4].x = 4.0f;
            freeSlits->mVertices[0].x = -4.0f;
            freeSlits->mVertices[0].z = 1.0f;
            freeSlits->mVertices[1].x = -4.0f;
            freeSlits->mVertices[1].z = 1.0f;
            freeSlits->mVertices[2].z = 1.0f;
            freeSlits->mVertices[3].x = -4.0f;
            freeSlits->mVertices[3].z = 1.0f;
            freeSlits->mVertices[4].y = halfHeight;
            freeSlits->mVertices[4].z = 1.0f;
            freeSlits->mVertices[5].x = 4.0f;
            freeSlits->mVertices[5].y = -halfHeight;
            freeSlits->mVertices[5].z = 1.0f;
            do {
                sead::Vector3f* vector3f = &freeSlits->mVertices[vertexIndex];
                movedVertexNum += 2;
                sead::Vector3f* vector3f2 = &freeSlits->mVertices[vertexIndex + 1];
                vertexIndex += 2;
                vector3f->x -= position->mX;
                vector3f->y -= position->mY;
                vector3f2->x -= position->mX;
                vector3f2->y -= position->mY;
            } while (movedVertexNum < 6);
            freeSlits->mIsLarge = isLarge;
        }
    }
}

void FieldMap::updateLayout()
{
    MapSlitPosition position;
    f32 x;
    LayoutWidget::updateLayout();
    for (s32 i = 0; i < 0x14; i++) {
        ((u32)mStuckPins.mPtrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->updatePlace();
    }
    MapSlits* mapSlits = sMenuMgr->mMainSystemBase->mMapSlits;
    if (mapSlits && mNeedsSlitUpdate) {
        mapSlits->clear();
        nw::lyt::Pane* areaMapPane = mAreaMapPane;
        f32 y = areaMapPane->mTranslate.y;
        f32 negatedX = -areaMapPane->mTranslate.x;
        f32 scaleX = areaMapPane->mScale.x;
        f32 y2 = areaMapPane->mScale.y;
        for (s32 j = 0; j < 0x1E; j++) {
            FieldMapSlit* fieldMapSlit = &mSlits[safeIndex(j, 0x1E)];
            if (fieldMapSlit->mIsUsed) {
                f32 exactX = 1.90625f * (mSlits[safeIndex(j, 0x1E)].mPosition.x * scaleX) - negatedX;
                f32 roundedX = (f32)toInt(exactX >= 0.0f ? exactX + 0.5f : exactX - 0.5f);
                position.mX = roundedX;
                f32 exactY = y - 1.90625f * (mSlits[safeIndex(j, 0x1E)].mPosition.y * y2);
                f32 offsetX = roundedX + -15.0f;
                f32 roundedY = (f32)toInt(exactY >= 0.0f ? exactY + 0.5f : exactY - 0.5f);
                position.mY = roundedY;
                if (offsetX > -107.0f && offsetX < 77.0f) {
                    f32 offsetY = roundedY + 16.0f;
                    if (offsetY < 108.0f && offsetY > -76.0f) {
                        s8 state = mStateMachine.mState;
                        if (state == 1 || state == 3) {
                            mapSlits->add(&position, 1);
                            mapSlits->add(&position, 0);
                            mapSlits->setSmallAlpha((scaleX - 1.0f) / -0.64100003f);
                        } else if (state == 2) {
                            mapSlits->add(&position, 1);
                            mapSlits->setSmallAlpha(0.0f);
                        } else {
                            mapSlits->add(&position, 0);
                            mapSlits->setSmallAlpha(1.0f);
                        }
                    }
                }
            }
        }
        mapSlits->updateMeshes();
        mNeedsSlitUpdate = false;
    }
}

void FieldMap::updateWait()
{
    StateMachine<FieldMap>* stateMachine;
    StateMachine<FieldMap>::Execute* executeEntry;
    s32 adjust;
    s32 object;
    if (!sEventMgr->isFlagOn(0x20A)) {
        stateMachine = &mStateMachine;
        s8 state = stateMachine->mState;
        StateMachine<FieldMap>::Execute* execute = stateMachine->mExecute;
        executeEntry = &execute[state];
        adjust = field<s32>(execute, state * 8 + 0x4);
        object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
        if ((adjust & 1) == 0) goto L31;
    } else {
        s8 state2 = mStateMachine.mState;
        if (state2 != 0 && state2 != 2) {
            stateMachine = &mStateMachine;
            s8 state3 = stateMachine->mState;
            StateMachine<FieldMap>::Execute* execute2 = stateMachine->mExecute;
            executeEntry = &execute2[state3];
            adjust = field<s32>(execute2, state3 * 8 + 0x4);
            object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
            if ((adjust & 1) == 0) goto L31;
        } else {
            nw::lyt::Pane* pane = mLayout->findPane("L_MapSwitch_00");
            if ((pane->mFlags & 1) != 0) {
                stateMachine = &mStateMachine;
                s8 state4 = stateMachine->mState;
                StateMachine<FieldMap>::Execute* execute3 = stateMachine->mExecute;
                executeEntry = &execute3[state4];
                adjust = field<s32>(execute3, state4 * 8 + 0x4);
                object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
                if ((adjust & 1) == 0) goto L31;
            } else {
                mLayout->setPaneVisible(pane, 1);
                MapSwitchButton* mapSwitch = mMapSwitch;
                if ((u8)mapSwitch->mState == 0) {
                    if ((u8)mapSwitch->mNextState == 0) {
                        mapSwitch->mNextState = 1;
                        stateMachine = &mStateMachine;
                        s8 state5 = stateMachine->mState;
                        StateMachine<FieldMap>::Execute* execute4 = stateMachine->mExecute;
                        executeEntry = &execute4[state5];
                        adjust = field<s32>(execute4, state5 * 8 + 0x4);
                        object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
                        if ((adjust & 1) == 0) goto L31;
                    } else {
                        stateMachine = &mStateMachine;
                        s8 state6 = stateMachine->mState;
                        StateMachine<FieldMap>::Execute* execute5 = stateMachine->mExecute;
                        executeEntry = &execute5[state6];
                        adjust = field<s32>(execute5, state6 * 8 + 0x4);
                        object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
                        if ((adjust & 1) == 0) goto L31;
                    }
                } else {
                    stateMachine = &mStateMachine;
                    s8 state7 = stateMachine->mState;
                    StateMachine<FieldMap>::Execute* execute6 = stateMachine->mExecute;
                    executeEntry = &execute6[state7];
                    adjust = field<s32>(execute6, state7 * 8 + 0x4);
                    object = (s32)((u8*)stateMachine->mOwner + (adjust >> 1));
                    if ((adjust & 1) == 0) goto L31;
                }
            }
        }
    }
    executeEntry = (StateMachine<FieldMap>::Execute*)(field<s32>(executeEntry, 0x0) + field<s32>(object, 0x0));
L31:;
    ((void (*)(s32))field<s32>(executeEntry, 0x0))(object);
    EventPlayer* events = stateMachine->mEvents;
    s32 timer = (s32)stateMachine->mTimer + 1;
    stateMachine->mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

bool FieldMap::isInDone()
{
    return true;
}

void FieldMap::hideMarkers()
{
    if (mIsOtherWorldShown) {
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
        mIsOtherWorldShown = false;
        loadPins();
        updateIcons(false);
    }
    sMenuMgr->closeLinkChecker();
    sMenuMgr->closeDestinationIcons();
    sMenuMgr->closeRaceGoalIcon();
    sMenuMgr->hidePins();
    for (s32 i = 0; i < 0x14; i++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        void* pin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(pin, 0xD) != 0 || field<u8>(pin, 0xE) != 0) {
            void* shownPin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
            vcall<void>(shownPin, 0x34);
            field<u8>(shownPin, 0xE) = 0;
            field<u8>(shownPin, 0xD) = 0;
        }
    }
    for (s32 j = 0; j < 4; j++) {
        MapArrowButton* arrowButton = mArrows[safeIndex(j, 4)];
        if ((u8)arrowButton->mState != 0 || (u8)arrowButton->mNextState != 0) {
            MapArrowButton* shownArrowButton = mArrows[safeIndex(j, 4)];
            shownArrowButton->onHidden();
            shownArrowButton->mNextState = 0;
            shownArrowButton->mState = 0;
        }
    }
    sMenuMgr->closeKinStaWindow();
}

void FieldMap::startWait()
{
    LayoutWidget::startWait();
    s8 state = mStateMachine.mState;
    if (state == 2) {
        enterArea();
        if ((u8)mPinStockNum != 0) goto L21;
    } else {
        if (state != 0) {
            sMenuMgr->showLinkChecker();
            goto LD;
        }
        enterField();
        if ((u8)mPinStockNum != 0) goto L21;
    }
    resetPinBaseHidden();
    goto LD;
L21:;
    resetPinBase();
LD:;
    mWindow->addTouchArea(mPinBaseTouchArea);
    mPinBaseTouchArea->reset();
    mTouchArea->reset();
}

void FieldMap::startIn()
{
    MapKinStaButton* kinStaButton2;
    f32 speed2;
    LayoutAnim* layoutAnim3;
    LayoutAnim* layoutAnim4;
    LayoutAnim* layoutAnim5;
    f32 speed;
    LayoutAnim* layoutAnim;
    LayoutAnim* layoutAnim2;
    WidgetGroup::startIn();
    mIsTouchDisabled = false;
    mNeedsSlitUpdate = true;
    MapScopeButton* scopeButton = mScopeButton;
    if ((u8)scopeButton->mState == 0 && (u8)scopeButton->mNextState == 0) {
        bool isOn = scopeButton->mIsOn;
        if (!mIsArea) {
            if (!isOn) goto L25;
            scopeButton->turnOff(true);
            speed = 1.0f;
            layoutAnim = &scopeButton->mShrinkAnim;
        } else {
            if (isOn) goto L25;
            scopeButton->turnOn(true);
            speed = 1.0f;
            layoutAnim = &scopeButton->mExtendAnim;
        }
        layoutAnim->play(speed);
    L25:;
        MapScopeButton* scopeButton2 = mScopeButton;
        if ((u8)scopeButton2->mState == 0 && (u8)scopeButton2->mNextState == 0) {
            scopeButton2->mFlags &= ~4;
            if (!scopeButton2->mIsOn) {
                scopeButton2->mShrinkAnim.stop();
                layoutAnim2 = &scopeButton2->mExtendAnim;
            } else {
                scopeButton2->mExtendAnim.stop();
                layoutAnim2 = &scopeButton2->mShrinkAnim;
            }
            layoutAnim2->showFirstFrame();
            scopeButton2->mNextState = 3;
        }
    }
    if (sEventMgr->isFlagOn(0x3B6)) {
        MapKinStaButton* kinStaButton = mKinStaButton;
        if ((u8)kinStaButton->mState == 0 && (u8)kinStaButton->mNextState == 0) {
            s8 state = mStateMachine.mState;
            if (state != 6) {
                if (state == 4) {
                    enterPrepareKinsta();
                    goto L5E;
                }
                if (state == 5) {
                    if (sMenuMgr->isKinStaWindowClosed() && (sMenuMgr->isItemSelectionDone() || mIsDisabledForKinsta) && sMenuMgr->isItemTutorialClosed() && sMenuMgr->isCollectMenuClosed()) sMenuMgr->openKinStaWindow();
                    sMenuMgr->showLinkCheckerMapState();
                    MapKinStaButton* kinStaButton3 = mKinStaButton;
                    if (!kinStaButton3->mIsOn) {
                        kinStaButton3->turnOn(true);
                        kinStaButton3->mOnAnim.play(1.0f);
                    }
                    layoutAnim4 = &mScopeOutAnim;
                } else {
                    if (state != 7) {
                        if (!kinStaButton->mIsOn) goto L5E;
                        kinStaButton->turnOff(true);
                        speed2 = 1.0f;
                        layoutAnim3 = &kinStaButton->mOffAnim;
                        goto L5D;
                    }
                    enterEndKinsta();
                    layoutAnim4 = &mScopeInAnim;
                }
                layoutAnim4->finish();
                goto L5E;
            }
            if (!kinStaButton->mIsOn) {
                kinStaButton->turnOn(true);
                kinStaButton->mOnAnim.play(1.0f);
            }
            mKinStaButton->setTouchable(true, false);
            kinStaButton2 = mKinStaButton;
            if (kinStaButton2->mIsOn) goto L5E;
            kinStaButton2->turnOn(true);
            speed2 = 1.0f;
            layoutAnim3 = &kinStaButton2->mOnAnim;
        L5D:;
            layoutAnim3->play(speed2);
        L5E:;
            MapKinStaButton* kinStaButton4 = mKinStaButton;
            if ((u8)kinStaButton4->mState == 0 && (u8)kinStaButton4->mNextState == 0) {
                kinStaButton4->mFlags &= ~4;
                if (!kinStaButton4->mIsOn) {
                    kinStaButton4->mOnAnim.stop();
                    layoutAnim5 = &kinStaButton4->mOffAnim;
                } else {
                    kinStaButton4->mOffAnim.stop();
                    layoutAnim5 = &kinStaButton4->mOnAnim;
                }
                layoutAnim5->showLastFrame();
                kinStaButton4->mNextState = 3;
            }
            mKinStaInAnim.showLastFrame();
            mKinStaOutAnim.stop();
        }
    }
    s8 state2 = mStateMachine.mState;
    if (state2 == 6 || state2 == 4 || state2 == 5 || state2 == 7) return;
    if (sEventMgr->isFlagOn(0x20A)) mMapSwitch->requestIn();
    sMenuMgr->reopenRaceGoalIcon();
    showMarkers();
}

void FieldMap::loadPins()
{
    s32 record[3];
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if ((u32)course <= 5 || (u32)(course - 0x16) <= 4) {
            s32 isLightWorld = 1;
            if (course != cCourse_DungeonWind) {
                if (course >= cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L18;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    goto L18;
                }
                isLightWorld = 0;
            }
        L18:;
            s32 i = 0;
            if (mIsOtherWorldShown) isLightWorld ^= 1;
            s32 zero_ = i;
            do {
                copySixBytes(record, sMenuMgr->getPinRecord(isLightWorld, i));
                u8 color = field<u8>(record, 0x4);
                if (color < 4) {
                    s16 pinX = field<s16>(record, 0x0);
                    f32 distanceX = (f32)pinX;
                    if (!(distanceX > 0.0f)) distanceX = -distanceX;
                    if (distanceX <= 256.0f) {
                        s16 pinY = field<s16>(record, 0x2);
                        f32 distanceY = (f32)pinY;
                        if (!(distanceY > 0.0f)) distanceY = -distanceY;
                        if (distanceY <= 256.0f) {
                            if (color == 0) goto L5E;
                            ((u32)mStuckPins.mPtrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->setColor((PinColor)color);
                            ((u32)mStuckPins.mPtrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->place((f32)pinX, (f32)pinY);
                            goto L65;
                        }
                    }
                }
                field<u16>(record, 0x0) = zero_;
                field<u8>(record, 0x4) = zero_;
                field<u16>(record, 0x2) = zero_;
            L5E:;
                ((u32)mStuckPins.mPtrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->remove();
            L65:;
                i++;
            } while (i < 0x14);
        }
    }
}

void FieldMap::holdMoveSE(s32 isShort, f32 distance)
{
    if (distance > 0.05f) {
        SoundHandle handle;
        holdSE(sead::SafeString("SE_S_MAP_MOVE"), &handle);
        if (handle.isAttached()) {
            f32 volume = distance * 0.1f;
            if (volume < 0.3f) {
                volume = 0.3f;
            } else if (volume > 1.0f) {
                volume = 1.0f;
            }
            handle.setVolume(0, volume);
            handle.setTempoRatio(1.0f + distance * 0.5f);
            if (isShort != 0 && distance < 3.0f) handle.extendHold(3);
        }
    }
}

void FieldMap::updateScroll()
{
    f32 velocityX = mScrollVelocity.x;
    f32 y = mScrollVelocity.y;
    if (velocityX != 0.0f || y != 0.0f) {
        f32 targetX = mTargetScroll.x + velocityX;
        if (targetX < -164.0f) {
            targetX = -164.0f;
        } else if (targetX > 164.0f) {
            targetX = 164.0f;
        }
        s32 roundedX = toInt(targetX);
        if ((f32)roundedX != targetX && !(0.0f <= targetX)) roundedX--;
        f32 newTargetX = (f32)roundedX;
        mTargetScroll.x = newTargetX;
        f32 targetY = mTargetScroll.y + y;
        if (targetY < -164.0f) {
            targetY = -164.0f;
        } else if (targetY > 164.0f) {
            targetY = 164.0f;
        }
        s32 roundedY = toInt(targetY);
        if ((f32)roundedY != targetY && !(0.0f <= targetY)) roundedY--;
        mTargetScroll.y = (f32)roundedY;
        f32 moveX = newTargetX - mScroll.x;
        f32 moveY = (f32)roundedY - mScroll.y;
        holdMoveSE(mIsDragging, __builtin_sqrtf(moveX * moveX + moveY * moveY));
        mStartScroll.x = mScroll.x;
        mStartScroll.y = mScroll.y;
        mScrollFramesLeft = 1.0f;
        f32 velocityX2 = mScrollVelocity.x;
        f32 brakeX = sVector2Zero.x - velocityX2;
        f32 brakeY = sVector2Zero.y - mScrollVelocity.y;
        f32 velocityLength = __builtin_sqrtf(brakeX * brakeX + brakeY * brakeY);
        if (!(velocityLength <= 0.5f)) {
            f32 lengthInverse = 1.0f / velocityLength;
            f32 newVelocityY = mScrollVelocity.y + 0.5f * (brakeY * lengthInverse);
            mScrollVelocity.x = velocityX2 + 0.5f * (brakeX * lengthInverse);
            mScrollVelocity.y = newVelocityY;
        } else {
            mScrollVelocity = *&sVector2Zero;
        }
        f32 targetXBits = mTargetScroll.x;
        if ((targetXBits < -164.0f && 0.0f > mScrollVelocity.x) || (targetXBits > 164.0f && mScrollVelocity.x > 0.0f)) mScrollVelocity.x = 0.0f;
        f32 y2 = mTargetScroll.y;
        if ((y2 < -164.0f && 0.0f > mScrollVelocity.y) || (y2 > 164.0f && mScrollVelocity.y > 0.0f)) mScrollVelocity.y = 0.0f;
    }
}

void FieldMap::showPinBase()
{
    updatePinStock();
    TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
    if (((pinBaseTouchArea->mFlags & 64) == 0 || !pinBaseTouchArea->mPane) && mPinStockNum > 0 && !sMenuMgr->isPinHeld()) {
        s8 state = mStateMachine.mState;
        if ((state == 0 || state == 3 || state == 2 || state == 1) && !mIsTouchDisabled) {
            TouchArea* pinBaseTouchArea2 = mPinBaseTouchArea;
            s32 pinBasePane = (s32)mPinBasePane;
            pinBaseTouchArea2->mPane = (nw::lyt::Pane*)pinBasePane;
            if (pinBasePane != 0) pinBasePane = 1;
            u16 flags = pinBaseTouchArea2->mFlags;
            pinBaseTouchArea2->mFlags = pinBasePane != 0 ? flags | 64 : flags & ~64;
            mPinBaseTouchArea->reset();
            if ((u8)mPinStockAnim.mMode == 0) {
                mPinStockAnim.mMode = 2;
                mPinStockAnim.play(1.0f);
                bool isPlaying = mBackToBaseAnim.isPlaying();
                if (!isPlaying) {
                    mBackToBaseAnim.showLastFrame();
                    mLeaveBaseAnim.stop();
                    mBaseValidAnim.mMode = 2;
                    mBaseValidAnim.play(1.0f);
                } else {
                    mLeaveBaseAnim.stop();
                    mBaseValidAnim.showFirstFrame();
                }
                mPinValidAnim.mMode = 2;
                mPinValidAnim.play(1.0f);
            }
        }
    }
}

void FieldMap::executeEndWarpReq()
{
    if (sMenuMgr->isWarpChoicesClosed()) mStateMachine.change(cState_EndWarp);
}

void FieldMap::enterKinsta()
{
    mKinStaButton->setTouchable(true, false);
    MapKinStaButton* kinStaButton = mKinStaButton;
    if (kinStaButton->mIsOn) return;
    kinStaButton->turnOn(true);
    kinStaButton->mOnAnim.play(1.0f);
}

void FieldMap::executeSwitchWarp()
{
    void* isPlaying;
    s32 isDone = 1;
    for (s32 i = 0; i < 4; i++) {
        MapArrowButton* arrowButton = mArrows[safeIndex(i, 4)];
        if ((u8)arrowButton->mState != 0 || (u8)arrowButton->mNextState != 0) {
            MapArrowButton* waitingArrowButton = mArrows[safeIndex(i, 4)];
            if ((u8)waitingArrowButton->mState == 3 && (u8)waitingArrowButton->mNextState == 3) mArrows[safeIndex(i, 4)]->requestOut();
            isDone = 0;
        }
    }
    for (s32 j = 0; j < 0x14; j++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        isPlaying = (void*)field<u8>((u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL, 0x6C);
        if (isPlaying) {
            void* pin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
            if (field<u8>(pin, 0xD) == 0) {
                isPlaying = (void*)field<u8>(pin, 0xE);
                if (!isPlaying) goto L43;
            }
            isPlaying = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
            if (field<u8>(isPlaying, 0xD) == 3) {
                isPlaying = (void*)field<u8>(isPlaying, 0xE);
                if ((u32)(s32)isPlaying == (u32)3) {
                    isPlaying = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
                    ((LayoutWidget*)isPlaying)->requestOut();
                }
            }
            isDone = 0;
        }
    L43:;
    }
    if (isDone != 0) {
        s16 index = mSetWarpAnim.mIndex;
        AnimLayout* layout = mLayout;
        if (index >= 0) {
            isPlaying = (void*)((u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks)->mIsPlaying;
            if (isPlaying) return;
        }
        s16 index2 = mScopeOutAnim.mIndex;
        if (index2 >= 0) {
            isPlaying = (void*)((u32)layout->mTrackNum > (u32)index2 ? &layout->mTracks[index2] : layout->mTracks)->mIsPlaying;
            if (isPlaying) return;
        }
        s16 index3 = mKinStaOutAnim.mIndex;
        if (index3 >= 0) {
            isPlaying = (void*)((u32)layout->mTrackNum > (u32)index3 ? &layout->mTracks[index3] : layout->mTracks)->mIsPlaying;
            if (isPlaying) return;
        }
        mStateMachine.change(cState_Warp);
    }
}

void FieldMap::updateDrag()
{
    f32 roomX;
    f32 y;
    f32 roomY;
    if ((mTouchArea->mFlags & 8) != 0 || (isWindowTouched(sWindowFocusMgr) && mIsDragging)) {
        mIsZoomedByStage = false;
        void* sWindowFocusMgr2 = sWindowFocusMgr;
        f32 touchX = field<f32>(sWindowFocusMgr2, 0x10);
        f32 touchY = field<f32>(sWindowFocusMgr2, 0x14);
        if (mTouchArea->mTouchFrames > 2 || mIsDragging) {
            f32 dragX = touchX - mTouchPosition.x;
            f32 dragY = touchY - mTouchPosition.y;
            f32 x5 = dragX;
            if (!(dragX > 0.0f)) x5 = -x5;
            if (x5 <= 0.5f) {
                f32 x6 = dragY;
                if (!(dragY > 0.0f)) x6 = -x6;
                if (x6 <= 0.5f) return;
            }
            mScrollVelocity.x = dragX;
            mScrollVelocity.y = dragY;
            if ((mTouchArea->mFlags & 8) != 0) {
                f32 x7 = mScrollVelocity.x;
                f32 x8 = mScroll.x;
                if (!(x7 > 0.0f)) {
                    roomX = -164.0f - x8;
                    if (roomX > 0.0f) goto L44;
                } else {
                    roomX = 164.0f - x8;
                    if (roomX > 0.0f) goto L44;
                }
                roomX = -roomX;
            L44:;
                f32 sign = 1.0f;
                if (x7 * x7 > roomX) mScrollVelocity.x = (x7 >= 0.0f ? sign : -1.0f) * __builtin_sqrtf(roomX);
                y = mScroll.y;
                if (!(dragY > 0.0f)) {
                    roomY = -164.0f - y;
                    if (roomY > 0.0f) goto L5F;
                } else {
                    roomY = 164.0f - y;
                    if (roomY > 0.0f) goto L5F;
                }
                roomY = -roomY;
            L5F:;
                if (dragY * dragY > roomY) {
                    f32 maxSpeedY = __builtin_sqrtf(roomY);
                    if (!(dragY >= 0.0f)) sign = -1.0f;
                    mScrollVelocity.y = sign * maxSpeedY;
                }
            }
            f32 newVelocityX = mScrollVelocity.x;
            f32 y2 = mScrollVelocity.y;
            f32 velocityLength = __builtin_sqrtf(newVelocityX * newVelocityX + y2 * y2);
            if (velocityLength > 16.0f && velocityLength > 0.0f) {
                f32 lengthRatio = 16.0f / velocityLength;
                mScrollVelocity.x = newVelocityX * lengthRatio;
                mScrollVelocity.y = y2 * lengthRatio;
            }
            mIsDragging = true;
        }
    }
}

void FieldMap::scrollTowardPin()
{
    f32 x;
    if (sMenuMgr->isPinOutsideMap()) {
        void* sWindowFocusMgr2 = sWindowFocusMgr;
        f32 x5 = field<f32>(sWindowFocusMgr2, 0x10) - -15.0f;
        f32 directionY = field<f32>(sWindowFocusMgr2, 0x14) - 16.0f;
        f32 directionLength = __builtin_sqrtf(x5 * x5 + directionY * directionY);
        if (directionLength > 0.0f) {
            f32 lengthRatio = 4.0f / directionLength;
            x5 *= lengthRatio;
            directionY *= lengthRatio;
        }
        f32 targetX = mTargetScroll.x - x5;
        f32 targetY = mTargetScroll.y - directionY;
        mTargetScroll.x = targetX;
        mTargetScroll.y = targetY;
        if (targetX < -164.0f) {
            targetX = -164.0f;
        } else if (targetX > 164.0f) {
            targetX = 164.0f;
        }
        mTargetScroll.x = targetX;
        if (targetY < -164.0f) {
            targetY = -164.0f;
        } else if (targetY > 164.0f) {
            targetY = 164.0f;
        }
        mTargetScroll.y = targetY;
        f32 moveX = targetX - mScroll.x;
        f32 moveY = targetY - mScroll.y;
        holdMoveSE(1, __builtin_sqrtf(moveX * moveX + moveY * moveY));
        mScroll.x = mTargetScroll.x;
        mScroll.y = mTargetScroll.y;
    }
}

void FieldMap::scrollToPlayer()
{
    f32 x;
    f32 z;
    StageMgr* sStageMgr2 = sStageMgr;
    s32 stage = sStageMgr2->mLocation.mStage;
    if (sStageMgr2->mLocation.mCourse == cCourse_FieldLight && stage == 0xF) {
        sead::Vector3f* vector3f = &sMapMgr->mStageOffset;
        x = vector3f->x;
        z = vector3f->z;
    } else {
        sead::Vector3f* linkCheckerPlace = sMenuMgr->getLinkCheckerPlace();
        x = linkCheckerPlace->x;
        z = linkCheckerPlace->z;
    }
    f32 targetX = x * -1.90625f;
    if (targetX < -164.0f) {
        targetX = -164.0f;
    } else if (targetX > 164.0f) {
        targetX = 164.0f;
    }
    s32 roundedX = toInt(targetX);
    if ((f32)roundedX != targetX && !(0.0f <= targetX)) roundedX--;
    mTargetScroll.x = (f32)roundedX;
    f32 targetY = z * 1.90625f;
    if (targetY < -164.0f) {
        targetY = -164.0f;
    } else if (targetY > 164.0f) {
        targetY = 164.0f;
    }
    s32 roundedY = toInt(targetY);
    if ((f32)roundedY != targetY && !(0.0f <= targetY)) roundedY--;
    mTargetScroll.y = (f32)roundedY;
    mScrollVelocity.x = 0.0f;
    mScrollVelocity.y = 0.0f;
}

void FieldMap::enterEndWarpReq()
{

}

void FieldMap::enterSwitchWarp()
{
    f32 x;
    mSetMapAnim.stop();
    mSetWarpAnim.play(1.0f);
    sMenuMgr->mMainSystemBase->playBaseAnim();
    if ((u8)mStateMachine.mPrevState == cState_Area) {
        mZoomAnim.mMode = 2;
        mZoomAnim.play(1.0f);
        mAreaScroll = mScroll;
        mStartScroll.x = mScroll.x;
        mStartScroll.y = mScroll.y;
        mTargetScroll.x = 0.0f;
        mTargetScroll.y = 0.0f;
        mScrollFramesLeft = 24.0f;
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
    }
    if (!mKinStaButton->mIsOn) {
        mScopeInAnim.stop();
        mScopeOutAnim.play(1.0f);
        mScopeButton->setTouchable(false);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 hasPane = 0;
        if (hasPane != 0) hasPane = 1;
        touchArea->mPane = NULL;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = hasPane != 0 ? flags | 64 : flags & ~64;
        mMapSwitch->requestClose();
        if ((u8)mPinStockNum != 0) hidePinBase();
        for (s32 i = 0; i < 4; i++) {
            mArrows[safeIndex(i, 4)]->requestClose();
        }
    }
    mKinStaInAnim.stop();
    mKinStaOutAnim.play(1.0f);
    mKinStaButton->setTouchable(false, false);
    sMenuMgr->requestCloseLinkChecker();
    sMenuMgr->closeDestinationIcons();
    sMenuMgr->closeRaceGoalIcon();
    sMenuMgr->hidePins();
    for (s32 j = 0; j < 0x14; j++) {
        s32 ptrNum = mStuckPins.mPtrNum;
        void* pin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
        if (field<u8>(pin, 0x6C) != 0) {
            void* placedPin = (u32)ptrNum > (u32)j ? mStuckPins.mPtrs[j] : NULL;
            if (field<u8>(placedPin, 0xD) == 3 && field<u8>(placedPin, 0xE) == 3) ((u32)ptrNum > (u32)j ? (LayoutWidget*)mStuckPins.mPtrs[j] : NULL)->requestOut();
        }
    }
    updatePinStock();
    mPriority = 0x16;
    mWindow->sortWidgets();
    mIsWarpRequested = false;
}

void FieldMap::updateIcons(bool isAnimated)
{
    f32 x;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        if (!mIsOtherWorldShown) {
            sMapMgr2->getIcons(&mMapIcons, 1);
        } else {
            sMapMgr2->getOtherWorldIcons(&mMapIcons);
        }
        sMenuMgr->hideOldDestinationIcons(&mMapIcons, isAnimated);
        sMenuMgr->showDestinationIcons(&mMapIcons, isAnimated);
        if (mNeedsSlitSearch) {
            s32 i = 0;
            s32 slitIndex = i;
            s32 zero_ = i;
            do {
                s32 clearedIndex = slitIndex;
                FieldMapSlit* fieldMapSlit = &mSlits[((u32)clearedIndex < 0x1E ? slitIndex : 0)];
                FieldMapSlit* fieldMapSlit2 = &mSlits[0];
                fieldMapSlit->mPosition.x = 0.0f;
                fieldMapSlit->mPosition.y = 0.0f;
                if ((u32)clearedIndex < 0x1E) fieldMapSlit = (FieldMapSlit*)(slitIndex * 3);
                slitIndex++;
                if ((u32)clearedIndex < 0x1E) fieldMapSlit2 = (FieldMapSlit*)((u8*)fieldMapSlit2 + (s32)fieldMapSlit * 4);
                fieldMapSlit2->mIsUsed = zero_;
            } while (slitIndex < 0x1E);
            mNeedsSlitUpdate = zero_;
            void** ptrs = mMapIcons.mPtrs;
            void** ptrsEnd = &ptrs[mMapIcons.mPtrNum];
            while (ptrs != ptrsEnd) {
                void* ptrs2 = *ptrs;
                if ((field<s32>(ptrs2, 0x14) & 0x400000) != 0) {
                    s32 usedIndex = i;
                    FieldMapSlit* fieldMapSlit3 = &mSlits[((u32)usedIndex < 0x1E ? i : 0)];
                    f32 iconZ = field<f32>(ptrs2, 0x8);
                    FieldMapSlit* fieldMapSlit4 = &mSlits[0];
                    fieldMapSlit3->mPosition.x = field<f32>(ptrs2, 0x0);
                    fieldMapSlit3->mPosition.y = iconZ;
                    if ((u32)usedIndex < 0x1E) fieldMapSlit3 = (FieldMapSlit*)(i * 3);
                    i++;
                    if ((u32)usedIndex < 0x1E) fieldMapSlit4 = (FieldMapSlit*)((u8*)fieldMapSlit4 + (s32)fieldMapSlit3 * 4);
                    fieldMapSlit4->mIsUsed = true;
                    mNeedsSlitUpdate = true;
                }
                ptrs = &ptrs[1];
            }
            mNeedsSlitSearch = zero_;
        }
    }
}

void FieldMap::updateArrows()
{
    f32 x;
    MapArrowButton* isTouchDisabled = (MapArrowButton*)mIsTouchDisabled;
    MapArrowButton* mapArrowButton = isTouchDisabled;
    s32 arrowNum = 0;
    if ((u32)(s32)mapArrowButton == (u32)arrowNum) {
        s32 i = 0;
        do {
            s32 direction = (u8)i;
            if (direction == 0) {
                if (mScroll.y <= -163.0f) goto L20;
            } else if (direction == 1) {
                if (mScroll.y >= 163.0f) goto L20;
            } else if (direction == 2) {
                if (mScroll.x >= 163.0f) goto L20;
            } else if (direction == 3 && mScroll.x <= -163.0f) {
                goto L20;
            }
            mArrows[safeIndex(i, 4)]->requestIn();
            goto L2D;
        L20:;
            isTouchDisabled = mArrows[safeIndex(i, 4)];
            isTouchDisabled->requestClose();
        L2D:;
            i++;
            mapArrowButton = (MapArrowButton*)i;
            arrowNum = 4;
        } while ((s32)mapArrowButton < arrowNum);
    }
}

FieldMapSlit::FieldMapSlit()
{

}

void FieldMap::prepareCourse()
{
    loadMapResources();
    setMapTexture(1, mSmallMapPicture, 0);
    setMapTexture(0, mLargeMapPicture, 0);
    mNeedsSlitSearch = true;
    loadPins();
    updatePinStock();
}

void FieldMap::updatePinStock()
{
    s8 pinStockNum = mPinStockNum;
    mPinStockNum = 0;
    s32 ptrNum = mStuckPins.mPtrNum;
    for (s32 i = 0; i < 0x14; i++) {
        void* pin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
        if (field<u8>(pin, 0x6C) == 0) mPinStockNum = (u8)mPinStockNum + 1;
    }
    s32 takenPinNum = sMenuMgr->getTakenPinNum();
    s32 freePinNum = (s8)((u8)mPinStockNum - takenPinNum);
    mPinStockNum = freePinNum;
    if (freePinNum != pinStockNum && mPinStockTextBox) {
        sead::WFixedSafeString<16> text;
        text.format(L"%2d", mPinStockNum);
        GameTextBox* pinStockTextBox = mPinStockTextBox;
        const char16* string = text.cstr();
        pinStockTextBox->setString(string, 0, 2);
    }
}

void FieldMap::update()
{
    f32 x;
    f32 y;
    Widget::update();
    f32 scrollFramesLeft = mScrollFramesLeft;
    if (scrollFramesLeft > 0.0f) {
        f32 startX = mStartScroll.x;
        f32 progress = (24.0f - scrollFramesLeft) / 24.0f;
        f32 progressTerm = progress * progress - progress;
        f32 x8 = progress * progress - progressTerm * progress * 2.0f;
        f32 x9 = progress * progress - progressTerm * progress * 2.0f;
        mScroll.x = startX - x8 * startX + x8 * mTargetScroll.x + (progressTerm * progress - progressTerm) * 0.0f + progressTerm * progress * 0.0f;
        y = mStartScroll.y;
        mScroll.y = y - x9 * y + x9 * mTargetScroll.y + (progressTerm * progress - progressTerm) * 0.0f + progressTerm * progress * 0.0f;
        mScrollFramesLeft = scrollFramesLeft - 1.0f;
    }
    f32 x10 = mScroll.x;
    s32 roundedX = toInt(x10);
    f32 x11 = (f32)roundedX;
    f32 exactX = x10;
    if (x11 != exactX) {
        x11 = 0.0f;
        exactX = x10;
    }
    f32 y2 = mScroll.y;
    if (!(x11 <= exactX)) roundedX--;
    f32 newX = (f32)roundedX;
    s32 roundedY = toInt(y2);
    if ((f32)roundedY != y2 && !(0.0f <= y2)) roundedY--;
    nw::lyt::Pane* areaMapPane = mAreaMapPane;
    f32 newY = (f32)roundedY;
    if (areaMapPane->mTranslate.x != newX || areaMapPane->mTranslate.y != newY) {
        areaMapPane->mTranslate.z = 0.0f;
        areaMapPane->mTranslate.x = newX;
        areaMapPane->mTranslate.y = newY;
        areaMapPane->mFlags = areaMapPane->mFlags & 0xEF | 16;
        nw::lyt::Pane* fieldMapPane = mFieldMapPane;
        fieldMapPane->mTranslate.z = 0.0f;
        fieldMapPane->mTranslate.x = newX;
        fieldMapPane->mTranslate.y = newY;
        fieldMapPane->mFlags = fieldMapPane->mFlags & 0xEF | 16;
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
        mNeedsSlitUpdate = true;
    }
}

void FieldMap::onHidden()
{
    if (mIsOtherWorldShown) {
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
        mIsOtherWorldShown = false;
        loadPins();
        updateIcons(false);
    }
    s8 state = mStateMachine.mState;
    if (state == 4 || state == 5) {
        mZoomAnim.mMode = 2;
        mZoomAnim.play(1.0f);
        mStartScroll = mScroll;
        mScroll = mTargetScroll;
        mScrollFramesLeft = 0.0f;
        mStateMachine.change(cState_Kinsta);
    } else if (state == 7) {
        mScopeInAnim.finish();
        mZoomAnim.mMode = 0;
        mZoomAnim.finish();
        mTargetScroll = mAreaScroll;
        mStartScroll = mScroll;
        mScroll = mTargetScroll;
        mScrollFramesLeft = 0.0f;
        if (!mIsArea) {
            mStateMachine.change(cState_Field);
        } else {
            mStateMachine.change(cState_Area);
        }
    }
    mWindow->removeTouchArea(mPinBaseTouchArea);
    WidgetGroup::onHidden();
    hideMarkers();
    MapScopeButton* scopeButton = mScopeButton;
    if ((u8)scopeButton->mState != 0 || (u8)scopeButton->mNextState != 0) {
        scopeButton->onHidden();
        scopeButton->mNextState = 0;
        scopeButton->mState = 0;
    }
    MapKinStaButton* kinStaButton = mKinStaButton;
    if ((u8)kinStaButton->mState != 0 || (u8)kinStaButton->mNextState != 0) {
        kinStaButton->onHidden();
        kinStaButton->mNextState = 0;
        kinStaButton->mState = 0;
    }
    MapSwitchButton* mapSwitch = mMapSwitch;
    if ((u8)mapSwitch->mState != 0 || (u8)mapSwitch->mNextState != 0) {
        mapSwitch->onHidden();
        mapSwitch->mNextState = 0;
        mapSwitch->mState = 0;
    }
    sMenuMgr->closeKinStaWindow();
}

void FieldMap::exitStage()
{
    s8 state = mStateMachine.mState;
    if (state == 2 || state == 1) {
        MapScopeButton* scopeButton = mScopeButton;
        if (!scopeButton || !scopeButton->mIsOn || !mIsZoomedByStage) return;
        StageMgr* sStageMgr2 = sStageMgr;
        Course course = sStageMgr2->mNextLocation.mCourse;
        if ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1 || (u32)(course - 0x18) <= 2 || (course == cCourse_FieldLight && sStageMgr2->mNextLocation.mStage == 0xF)) return;
        scopeButton->turnOff(true);
        scopeButton->mShrinkAnim.play(1.0f);
        bool isFading = sFaderMgr->isFading();
        if (!isFading) {
            mStateMachine.change(cState_FieldAnim);
        } else {
            mScopeButton->mShrinkAnim.finish();
            mStateMachine.change(cState_Field);
            for (s32 i = 0; i < 0x14; i++) {
                s32 ptrNum = mStuckPins.mPtrNum;
                void* pin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
                if (field<u8>(pin, 0x6C) != 0) ((u32)ptrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->standSmall();
            }
        }
    }
    mIsZoomedByStage = false;
}

void FieldMap::executeArea()
{
    f32 x;
    f32 y;
    s32 isTap;
    updateIcons(true);
    s32 doubleTapTimer = mDoubleTapTimer;
    if (doubleTapTimer != 0) mDoubleTapTimer = doubleTapTimer - 1;
    s32 isOtherWorld = updateOtherWorld();
    if (isOtherWorld == 0) {
        MapScopeButton* scopeButton = mScopeButton;
        if (scopeButton->mIsToggled || !scopeButton->mIsOn) {
            mIsZoomedByStage = false;
            mStateMachine.change(cState_FieldAnim);
        } else {
            MapKinStaButton* kinStaButton = mKinStaButton;
            if (!kinStaButton->mIsToggled && !kinStaButton->mIsOn) {
                RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(sEventMgr->mCurrent);
                if (roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_NextStage) {
                    scrollToPlayer();
                    if (mScrollFramesLeft <= 0.0f) mScrollFramesLeft = 1.0f;
                    updateArrows();
                    return;
                }
                if (mIsWarpRequested) {
                    mStateMachine.change(cState_SwitchWarp);
                    return;
                }
                updateDrag();
                updateScroll();
                scrollTowardPin();
                updateArrows();
                bool isTouchDisabled = mIsTouchDisabled;
                s32 i = 0;
                do {
                    MapArrowButton** arrow = &mArrows[safeIndex(i, 4)];
                    i++;
                    MapArrowButton* arrowButton = *arrow;
                    if ((u8)arrowButton->mState == 1 && (u8)arrowButton->mNextState == 1) isTouchDisabled = true;
                } while (i < 4);
                bool isLinkCheckerReady = sMenuMgr->isLinkCheckerReady();
                MenuMgr* sMenuMgr2 = sMenuMgr;
                if (!isLinkCheckerReady) isTouchDisabled = true;
                bool v21 = sMenuMgr2->isItemSelectionDone();
                if (v21 && sMenuMgr->isFieldMapReady() && (mPinBaseTouchArea->mFlags & 8) != 0) {
                    if ((u8)mPinStockNum != 0) {
                        sMenuMgr->takePin();
                        updatePinStock();
                    }
                    isTouchDisabled = true;
                }
                bool isAnyPinTaken = sMenuMgr->isAnyPinTaken();
                if (isAnyPinTaken) isTouchDisabled = true;
                mScopeButton->setTouchable(isTouchDisabled ^ 1);
                mKinStaButton->setTouchable(isTouchDisabled ^ 1, mIsDisabledForKinsta);
                mMapSwitch->setTouchable(isTouchDisabled ^ 1);
                TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
                s32 isTouchable = !mIsTouchDisabled ? 1 : 0;
                u16 flags = pinBaseTouchArea->mFlags;
                pinBaseTouchArea->mFlags = isTouchable != 0 ? flags | 64 : flags & ~64;
                if ((mTouchArea->mFlags & 16) != 0) {
                    f32 tapDistanceX = mTouchPosition.x - mPrevTouchPosition.x;
                    s32 doubleTapTimer2 = mDoubleTapTimer;
                    f32 tapDistanceY = mTouchPosition.y - mPrevTouchPosition.y;
                    s32 touchMask = isTouchDisabled - 1;
                    f32 velocityX = mScrollVelocity.x;
                    y = mScrollVelocity.y;
                    s32 lengthBits = bits(__builtin_sqrtf(velocityX * velocityX + y * y));
                    s32 lengthLimit = 0x40000000;
                    if (lengthBits < lengthLimit) {
                        lengthBits = bits(__builtin_sqrtf(tapDistanceX * tapDistanceX + tapDistanceY * tapDistanceY));
                        lengthLimit = 0x41000000;
                        if (lengthBits < lengthLimit) {
                            isTap = 1;
                            goto LDD;
                        }
                    }
                    isTap = 0;
                LDD:;
                    s32 isTooFar = ((u32)lengthBits >= (u32)lengthLimit);
                    if ((doubleTapTimer2 & touchMask) == 0) {
                        if (isTap != 0) mDoubleTapTimer = 0x14;
                    } else if ((isTap & ~isTouchDisabled) != 0) {
                        mStateMachine.change(cState_FieldAnim);
                    }
                }
                bool isTouched = isWindowTouched(sWindowFocusMgr);
                if (!isTouched) mIsDragging = false;
                s32 touchPosition = (s32)((u8*)sWindowFocusMgr + 0x10);
                f32 touchX = field<f32>(touchPosition, 0x0);
                f32 touchY = field<f32>(touchPosition, 0x4);
                mPrevTouchPosition.x = mTouchPosition.x;
                mPrevTouchPosition.y = mTouchPosition.y;
                mTouchPosition.x = touchX;
                mTouchPosition.y = touchY;
                return;
            }
            if (mIsDisabledForKinsta || (sMenuMgr->isItemSelectionDone() && sMenuMgr->isFieldMapReady())) mStateMachine.change(cState_PrepareKinsta);
            if (mKinStaButton->mIsToggled) mKinStaButton->playSE(sead::SafeString("SE_S_MAP_KINSTA_ON_AREA"), NULL);
        }
    }
}

void FieldMap::executeWarp()
{
    if (!mIsWarpEndRequested) return;
    mStateMachine.change(cState_EndWarpReq);
}

FieldMap::FieldMap()
{
    s32 paneStorage[7];
    f32 x;
    LayoutAnim* layoutAnim;
    void* arrow;
    mZoomAnim.mMode = 0;
    mZoomAnim.mIndex = -1;
    mZoomAnim.mFrame = 0.0f;
    mZoomAnim.mLayout = NULL;
    mSetWarpAnim.mMode = 0;
    mSetWarpAnim.mIndex = -1;
    mSetWarpAnim.mFrame = 0.0f;
    mSetWarpAnim.mLayout = NULL;
    mSetMapAnim.mMode = 0;
    mSetMapAnim.mIndex = -1;
    mSetMapAnim.mFrame = 0.0f;
    mSetMapAnim.mLayout = NULL;
    mPinStockAnim.mMode = 0;
    mPinStockAnim.mIndex = -1;
    mPinStockAnim.mFrame = 0.0f;
    mPinStockAnim.mLayout = NULL;
    mScopeInAnim.mMode = 0;
    mScopeInAnim.mIndex = -1;
    mScopeInAnim.mFrame = 0.0f;
    mScopeInAnim.mLayout = NULL;
    mScopeOutAnim.mMode = 0;
    mScopeOutAnim.mIndex = -1;
    mScopeOutAnim.mFrame = 0.0f;
    mScopeOutAnim.mLayout = NULL;
    mKinStaInAnim.mMode = 0;
    mKinStaInAnim.mIndex = -1;
    mKinStaInAnim.mFrame = 0.0f;
    mKinStaInAnim.mLayout = NULL;
    mKinStaOutAnim.mMode = 0;
    mKinStaOutAnim.mIndex = -1;
    mKinStaOutAnim.mFrame = 0.0f;
    mKinStaOutAnim.mLayout = NULL;
    mLeaveBaseAnim.mMode = 0;
    mLeaveBaseAnim.mIndex = -1;
    mLeaveBaseAnim.mFrame = 0.0f;
    mLeaveBaseAnim.mLayout = NULL;
    mBackToBaseAnim.mMode = 0;
    mBackToBaseAnim.mIndex = -1;
    mBackToBaseAnim.mFrame = 0.0f;
    mBackToBaseAnim.mLayout = NULL;
    mPinValidAnim.mMode = 0;
    mPinValidAnim.mIndex = -1;
    mPinValidAnim.mFrame = 0.0f;
    mPinValidAnim.mLayout = NULL;
    mBaseValidAnim.mMode = 0;
    mBaseValidAnim.mIndex = -1;
    mBaseValidAnim.mFrame = 0.0f;
    mBaseValidAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mMapIcons.mPtrNum = 0;
    mMapIcons.mPtrNumMax = 0;
    mMapIcons.mPtrs = NULL;
    unk1A8 = 0;
    mStuckPins.mPtrNum = 0;
    mStuckPins.mPtrNumMax = 0;
    mStuckPins.mPtrs = NULL;
    mStuckPins.setBuffer(0x14, (void*)mStuckPinBuffer);
    mPinStockNum = 0;
    mScopeButton = NULL;
    mKinStaButton = NULL;
    mMapTouchPane = NULL;
    mAreaMapPane = NULL;
    mFieldMapPane = NULL;
    mPinUsableAreaPane = NULL;
    mPinStockTextBox = NULL;
    mPinBasePane = NULL;
    mPinBaseTouchArea = NULL;
    mMapResource = NULL;
    mOtherWorldMapResource = NULL;
    mSmallMapPicture = NULL;
    mLargeMapPicture = NULL;
    mIsOtherWorldShown = false;
    mScroll.x = 0.0f;
    mScroll.y = 0.0f;
    mTargetScroll.x = 0.0f;
    mTargetScroll.y = 0.0f;
    mStartScroll.x = 0.0f;
    mStartScroll.y = 0.0f;
    mScrollFramesLeft = 0.0f;
    mScrollVelocity.x = 0.0f;
    mScrollVelocity.y = 0.0f;
    mTouchPosition.x = 0.0f;
    mTouchPosition.y = 0.0f;
    mPrevTouchPosition.x = 0.0f;
    mPrevTouchPosition.y = 0.0f;
    mIsDragging = false;
    mDoubleTapTimer = 0;
    mIsWarpRequested = false;
    mIsWarpEndRequested = false;
    mAreaScroll.x = 0.0f;
    mAreaScroll.y = 0.0f;
    mIsArea = false;
    mIsZoomedByStage = false;
    mIsTouchDisabled = false;
    mIsDisabledForKinsta = false;
    mNeedsSlitSearch = false;
    mNeedsSlitUpdate = false;
    mPriority = 0x84;
    init(sFieldMapLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0x14);
    layout->addTrack(0, "Switch", NULL);
    layout->addTrack(1, "SetWarp", NULL);
    layout->addTrack(2, "SetMap", NULL);
    layout->addTrack(3, "PinStockState", NULL);
    layout->addTrack(4, "InBtnScope", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_00"))->cstr()));
    layout->addTrack(5, "OutBtnScope", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_00"))->cstr()));
    layout->addTrack(6, "TouchOn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BtnScope_00"))->cstr()));
    layout->addTrack(7, "TouchDecideExtension", NULL);
    layout->addTrack(8, "TouchDecideShrink", NULL);
    layout->addTrack(9, "DecideExtension", NULL);
    layout->addTrack(0xA, "DecideShrink", NULL);
    layout->addTrack(0xB, "TouchOn", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BtnKinsta_00"))->cstr()));
    layout->addTrack(0xC, "TouchDecideOn", NULL);
    layout->addTrack(0xD, "TouchDecideOff", NULL);
    layout->addTrack(0xE, "LeaveBase", NULL);
    layout->addTrack(0xF, "BacktoBase", NULL);
    layout->addTrack(16, "Valid", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_PinValid_00"))->cstr()));
    layout->addTrack(0x11, "Valid", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Valid_00"))->cstr()));
    layout->addTrack(0x12, "InBtnScope", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_01"))->cstr()));
    layout->addTrack(0x13, "OutBtnScope", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_InOut_01"))->cstr()));
    mZoomAnim.mLayout = layout;
    mZoomAnim.mIndex = 0;
    mZoomAnim.mMode = 0;
    mSetWarpAnim.mLayout = layout;
    mSetWarpAnim.mIndex = 1;
    mSetWarpAnim.mMode = 0;
    mSetMapAnim.mLayout = layout;
    mSetMapAnim.mIndex = 2;
    mSetMapAnim.mMode = 0;
    mPinStockAnim.mLayout = layout;
    mPinStockAnim.mIndex = 3;
    mPinStockAnim.mMode = 0;
    mScopeInAnim.mLayout = layout;
    mScopeInAnim.mIndex = 4;
    mScopeInAnim.mMode = 0;
    mScopeOutAnim.mLayout = layout;
    mScopeOutAnim.mIndex = 5;
    mScopeOutAnim.mMode = 0;
    mLeaveBaseAnim.mLayout = layout;
    mLeaveBaseAnim.mIndex = 0xE;
    mLeaveBaseAnim.mMode = 0;
    mBackToBaseAnim.mLayout = layout;
    mBackToBaseAnim.mIndex = 0xF;
    mBackToBaseAnim.mMode = 0;
    mPinValidAnim.mLayout = layout;
    mPinValidAnim.mIndex = 16;
    mPinValidAnim.mMode = 0;
    mBaseValidAnim.mLayout = layout;
    mBaseValidAnim.mIndex = 0x11;
    mBaseValidAnim.mMode = 0;
    mKinStaInAnim.mLayout = layout;
    mKinStaInAnim.mIndex = 0x12;
    mKinStaInAnim.mMode = 0;
    mKinStaOutAnim.mLayout = layout;
    mKinStaOutAnim.mIndex = 0x13;
    mKinStaOutAnim.mMode = 0;
    mScopeButton = new MapScopeButton(layout);
    mScopeOutAnim.showFirstFrame();
    mKinStaButton = new MapKinStaButton(layout);
    bool hasKinSta = sEventMgr->isFlagOn(0x3B6);
    if (hasKinSta) {
        layoutAnim = &mKinStaOutAnim;
    } else {
        layout->setPaneVisible(layout->findPane("N_BtnKinsta_00"), 0);
        layoutAnim = &mKinStaInAnim;
    }
    layoutAnim->showFirstFrame();
    mMapSwitch = new MapSwitchButton(layout, "L_MapSwitch_00");
    bool canSwitchMap = sEventMgr->isFlagOn(0x20A);
    if (!canSwitchMap) layout->setPaneVisible(layout->findPane("L_MapSwitch_00"), 0);
    mAreaMapPane = layout->findPane("N_AreaMap_00");
    mFieldMapPane = layout->findPane("N_FieldMap_00");
    mPinUsableAreaPane = layout->findPane("B_PinUsableArea_00");
    sMenuMgr->setAreaMapPane(mAreaMapPane);
    sead::allocatePtrArrayBuffer(&mMapIcons, 64, NULL, 4);
    s32 i = 0;
    do {
        void* arrowBuffer = operator new(0x94);
        if (!arrowBuffer) {
            arrow = NULL;
        } else {
            s32 direction = (u8)i;
            field<s32>(paneStorage, 0x8) = (s32)layout->findPane(sFieldMapArrowPaneNames[i]);
            new (arrowBuffer) MapArrowButton();
            arrow = arrowBuffer;
            field<u8>(arrowBuffer, 0x90) = 0;
            AreaMapArrow** areaMapArrow = &sMenuMgr->mAreaMapArrows[0];
            if ((u32)direction < 4) areaMapArrow = &areaMapArrow[direction];
            f32 layout2 = flt((s32)(*areaMapArrow)->mLayout);
            field<f32>(arrow, 0x1C) = layout2;
            field<s32>(arrow, 0x18) |= 0x18;
            field<f32>(arrow, 0x28) = layout2;
            field<u16>(arrow, 0x22) = 0;
            field<u16>(arrow, 0x20) = 0;
            field<f32>(arrow, 0x34) = layout2;
            field<u16>(arrow, 0x2E) = 1;
            field<u16>(arrow, 0x2C) = 0;
            nw::lyt::Pane* pane = (nw::lyt::Pane*)field<s32>(paneStorage, 0x8);
            AreaMapArrow** areaMapArrow2 = &sMenuMgr->mAreaMapArrows[0];
            if ((u32)direction < 4) areaMapArrow2 = &areaMapArrow2[direction];
            (*areaMapArrow2)->setPosition(pane);
            field<u8>(arrow, 0x90) = direction;
            ((LayoutAnim*)((u8*)arrow + 0x20))->showFirstFrame();
        }
        MapArrowButton** arrowSlot = &mArrows[safeIndex(i, 4)];
        i++;
        *arrowSlot = (MapArrowButton*)arrow;
    } while (i < 4);
    TouchArea* pinBaseTouchArea = new TouchArea();
    mPinBaseTouchArea = pinBaseTouchArea;
    (pinBaseTouchArea)->connect(this, NULL);
    mPinBasePane = layout->findPane("B_StateBase_00");
    sMenuMgr->setFieldMap(this);
    mStuckPins.mPtrNum = 0;
    for (s32 j = 0; j < 0x14; j++) {
        PinSticked* pin = new PinSticked(this);
        field<s32>(pin, 0xB4) = (s32)mAreaMapPane;
        field<s32>(pin, 0xB8) = (s32)mPinUsableAreaPane;
        s32 ptrNum = mStuckPins.mPtrNum;
        if (ptrNum < mStuckPins.mPtrNumMax) {
            mStuckPins.mPtrs[ptrNum] = pin;
            mStuckPins.mPtrNum++;
        }
    }
    nw::lyt::Pane* pane2 = layout->findPane("T_PinStock_00");
    if (pane2) {
        s32 typeInfo = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L2F1;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    pane2 = NULL;
L2F1:;
    mPinStockTextBox = (GameTextBox*)pane2;
    updatePinStock();
    mPinStockAnim.showLastFrame();
    nw::lyt::Pane* pane3 = mLayout->findPane("P_SampleMapS_00");
    if (pane3) {
        s32 typeInfo2 = pane3->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo2 == (u32)(s32)&sPictureTypeInfo) goto L30A;
            typeInfo2 = field<s32>(typeInfo2, 0x0);
        } while (typeInfo2 != 0);
    }
    pane3 = NULL;
L30A:;
    mSmallMapPicture = pane3;
    nw::lyt::Pane* pane4 = mLayout->findPane("P_SampleMapL_00");
    if (pane4) {
        s32 typeInfo3 = pane4->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo3 == (u32)(s32)&sPictureTypeInfo) goto L34B;
            typeInfo3 = field<s32>(typeInfo3, 0x0);
        } while (typeInfo3 != 0);
    }
    pane4 = NULL;
L34B:;
    mLargeMapPicture = pane4;
    TouchArea* touchArea_ = new TouchArea();
    mTouchArea = touchArea_;
    (touchArea_)->connect(this, NULL);
    mMapTouchPane = layout->findPane("B_AreaMap_00");
    for (s32 k = 0; k < 4; k++) {
        addChild(mArrows[safeIndex(k, 4)]);
    }
    for (s32 m = 0; m < 0x14; m++) {
        addChild((u32)mStuckPins.mPtrNum > (u32)m ? (LayoutWidget*)mStuckPins.mPtrs[m] : NULL);
    }
    addChild(mScopeButton);
    addChild(mKinStaButton);
    addChild(mMapSwitch);
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Field, "cState_Field", &FieldMap::enterField, &FieldMap::executeField, NULL);
    mStateMachine.registerState(cState_AreaAnim, "cState_AreaAnim", &FieldMap::enterAreaAnim, &FieldMap::executeAreaAnim, NULL);
    mStateMachine.registerState(cState_Area, "cState_Area", &FieldMap::enterArea, &FieldMap::executeArea, NULL);
    mStateMachine.registerState(cState_FieldAnim, "cState_FieldAnim", &FieldMap::enterFieldAnim, &FieldMap::executeFieldAnim, NULL);
    mStateMachine.registerState(cState_PrepareKinsta, "cState_PrepareKinsta", &FieldMap::enterPrepareKinsta, &FieldMap::executePrepareKinsta, NULL);
    mStateMachine.registerState(cState_StartKinsta, "cState_StartKinsta", &FieldMap::enterStartKinsta, &FieldMap::executeStartKinsta, NULL);
    mStateMachine.registerState(cState_Kinsta, "cState_Kinsta", &FieldMap::enterKinsta, &FieldMap::executeKinsta, NULL);
    mStateMachine.registerState(cState_EndKinsta, "cState_EndKinsta", &FieldMap::enterEndKinsta, &FieldMap::executeEndKinsta, NULL);
    mStateMachine.registerState(cState_SwitchWarp, "cState_SwitchWarp", &FieldMap::enterSwitchWarp, &FieldMap::executeSwitchWarp, NULL);
    mStateMachine.registerState(cState_Warp, "cState_Warp", &FieldMap::enterWarp, &FieldMap::executeWarp, NULL);
    mStateMachine.registerState(cState_EndWarpReq, "cState_EndWarpReq", &FieldMap::enterEndWarpReq, &FieldMap::executeEndWarpReq, NULL);
    mStateMachine.registerState(cState_EndWarp, "cState_EndWarp", &FieldMap::enterEndWarp, &FieldMap::executeEndWarp, NULL);
    mStateMachine.change(cState_Field);
    s32 n = 0;
    do {
        s32 slitIndex = n;
        FieldMapSlit* fieldMapSlit = &mSlits[((u32)slitIndex < 0x1E ? n : 0)];
        FieldMapSlit* fieldMapSlit2 = &mSlits[0];
        fieldMapSlit->mPosition.x = 0.0f;
        fieldMapSlit->mPosition.y = 0.0f;
        if ((u32)slitIndex < 0x1E) fieldMapSlit = (FieldMapSlit*)(n * 3);
        n++;
        if ((u32)slitIndex < 0x1E) fieldMapSlit2 = (FieldMapSlit*)((u8*)fieldMapSlit2 + (s32)fieldMapSlit * 4);
        fieldMapSlit2->mIsUsed = false;
    } while (n < 0x1E);
}

void PinSticked::updatePlace()
{
    sead::Vector2f panePosition;
    if (((u8)mState != 0 || (u8)mNextState != 0) && (u8)mStateMachine.mState != cState_Invalid) {
        nw::lyt::Pane* areaMapPane = mAreaMapPane;
        f32 y = areaMapPane->mScale.y;
        f32 centerY = areaMapPane->mTranslate.y + 16.0f;
        panePosition.x = areaMapPane->mTranslate.x + -15.0f + (mPosition.x - -15.0f) * areaMapPane->mScale.x;
        panePosition.y = centerY + (mPosition.y - 16.0f) * y;
        setPanePosition(&panePosition);
    }
    updateFade();
}

void AreaMapArrow::setPosition(nw::lyt::Pane* pane)
{
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    if (pane) {
        f32 positionY = pane->mTranslate.y + 16.0f;
        rootPane->mTranslate.x = pane->mTranslate.x + -15.0f;
        rootPane->mTranslate.y = positionY;
        rootPane->mTranslate.z = 0.0f;
        rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
    }
}

void MenuMgr::closeRaceGoalIcon()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && mainSystemBase->mIsRaceGoalShown) {
        RaceGoalIcon* raceGoalIcon = mRaceGoalIcon;
        if (raceGoalIcon && ((u8)raceGoalIcon->mState != 0 || (u8)raceGoalIcon->mNextState != 0)) {
            raceGoalIcon->requestClose();
            mRaceGoalIcon->skipOut();
        }
    }
}

void MenuMgr::closeLinkChecker()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker || ((u8)linkChecker->mState == 0 && (u8)linkChecker->mNextState == 0)) return;
    linkChecker->requestClose();
    mLinkChecker->skipOut();
}

void MenuMgr::closeDestinationIcons()
{
    for (s32 i = 0; i < 8; i++) {
        DestinationIcon** icon = &mDestinationIcons[safeIndex(i, 8)];
        if (*icon) {
            DestinationIcon* destinationIcon = mDestinationIcons[safeIndex(i, 8)];
            if ((u8)destinationIcon->mState != 0 || (u8)destinationIcon->mNextState != 0) {
                DestinationIcon** shownIcon = &mDestinationIcons[safeIndex(i, 8)];
                if ((*shownIcon)->mIndex > -1) {
                    mDestinationIcons[safeIndex(i, 8)]->requestClose();
                    mDestinationIcons[safeIndex(i, 8)]->skipOut();
                }
            }
        }
    }
}

s32 MenuMgr::getTakenPinNum()
{
    s32 i = 0;
    s32 pinIndex = i;
    do {
        Pin** pin = &mPins[safeIndex(pinIndex, 3)];
        if (*pin) {
            Pin** usedPin = &mPins[safeIndex(pinIndex, 3)];
            if ((u8)(*usedPin)->mStateMachine.mState != 0) {
                Pin** takenPin = &mPins[safeIndex(pinIndex, 3)];
                if ((u8)(*takenPin)->mStateMachine.mState != 4) i++;
            }
        }
        pinIndex++;
    } while (pinIndex < 3);
    return i;
}

void MenuMgr::showDestinationIcons(sead::PtrArrayImpl* mapIcons, bool isAnimated)
{
    sead::Vector2f position;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && mainSystemBase->isItemSelectionDone()) {
        s32 ptrNum = mapIcons->mPtrNum;
        void** ptrs = mapIcons->mPtrs;
        void** ptrsEnd = &ptrs[ptrNum];
        if (ptrNum > 0 && ptrs != ptrsEnd) {
            do {
                void* ptrs2 = *ptrs;
                if ((field<s32>(ptrs2, 0x14) & 0x100000) != 0) {
                    for (s32 i = 0; i < 8; i++) {
                        DestinationIcon** icon = &mDestinationIcons[safeIndex(i, 8)];
                        if (*icon) {
                            DestinationIcon* usedDestinationIcon = mDestinationIcons[safeIndex(i, 8)];
                            if ((u8)usedDestinationIcon->mState != 0 || (u8)usedDestinationIcon->mNextState != 0) {
                                DestinationIcon** shownIcon = &mDestinationIcons[safeIndex(i, 8)];
                                if (field<s32>(ptrs2, 0x1C) == (*shownIcon)->mIndex) goto L5D;
                            }
                        }
                    }
                    s32 j = 0;
                    for (;;) {
                        DestinationIcon** freeSlot = &mDestinationIcons[safeIndex(j, 8)];
                        if (*freeSlot) {
                            DestinationIcon* freeDestinationIcon = mDestinationIcons[safeIndex(j, 8)];
                            if ((u8)freeDestinationIcon->mState == 0 && (u8)freeDestinationIcon->mNextState == 0) {
                                DestinationIcon** unusedIcon = &mDestinationIcons[safeIndex(j, 8)];
                                if ((*unusedIcon)->mIndex <= -1) break;
                            }
                        }
                        j++;
                        if (j >= 8) goto L5D;
                    }
                    void* ptrs3 = *ptrs;
                    f32 iconZ = field<f32>(ptrs3, 0x8);
                    position.x = field<f32>(ptrs3, 0x0);
                    position.y = iconZ;
                    mDestinationIcons[safeIndex(j, 8)]->show(&position, field<s32>(*ptrs, 0x1C), isAnimated);
                }
            L5D:;
                ptrs = &ptrs[1];
            } while (ptrs != ptrsEnd);
        }
    }
}

void MenuMgr::closeKinStaWindow()
{
    s16 index = mBottomSlot.mIndex;
    if (index == 4 || index == 5) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
            window->requestClose();
            mBottomSlot.mWindow->skipOut();
        }
    }
}

void MenuMgr::hideOldDestinationIcons(sead::PtrArrayImpl* mapIcons, bool isAnimated)
{
    void** ptrsEnd = &mapIcons->mPtrs[mapIcons->mPtrNum];
    for (s32 i = 0; i < 8; i++) {
        DestinationIcon** icon = &mDestinationIcons[safeIndex(i, 8)];
        if (*icon) {
            DestinationIcon* destinationIcon = mDestinationIcons[safeIndex(i, 8)];
            if ((u8)destinationIcon->mState != 0 || (u8)destinationIcon->mNextState != 0) {
                DestinationIcon** shownIcon = &mDestinationIcons[safeIndex(i, 8)];
                if ((*shownIcon)->mIndex > -1) {
                    void** ptrs = mapIcons->mPtrs;
                    if (ptrs != ptrsEnd) {
                        DestinationIcon** iconSlot = &mDestinationIcons[i];
                        do {
                            DestinationIcon** comparedIcon = (u32)i < 8 ? iconSlot : &mDestinationIcons[0];
                            void* ptrs2 = *ptrs;
                            if (field<s32>(ptrs2, 0x1C) == (*comparedIcon)->mIndex && (field<s32>(ptrs2, 0x14) & 0x100000) != 0) goto L38;
                            ptrs = &ptrs[1];
                        } while (ptrs != ptrsEnd);
                    }
                    mDestinationIcons[safeIndex(i, 8)]->hide(isAnimated);
                }
            }
        }
    L38:;
    }
}

void MenuMgr::setFieldMap(Widget* fieldMap)
{
    for (s32 i = 0; i < 3; i++) {
        Pin** pin = &mPins[safeIndex(i, 3)];
        if (*pin) mPins[safeIndex(i, 3)]->setFieldMap(fieldMap);
    }
}

void MenuMgr::setAreaMapPane(nw::lyt::Pane* pane)
{
    mLinkChecker->mAreaMapPane = pane;
    s32 i = 0;
    do {
        DestinationIcon** icon = &mDestinationIcons[safeIndex(i, 8)];
        i++;
        (*icon)->mAreaMapPane = pane;
    } while (i < 8);
    mRaceGoalIcon->mAreaMapPane = pane;
}

bool Pin::isOutsideMap()
{
    sead::Vector2f pinPosition;
    s32 result;
    if ((u8)mStateMachine.mState == cState_Move) {
        sead::Vector3f* vector3f = &mRootPane->mTranslate;
        f32 x = vector3f->x;
        f32 y = vector3f->y;
        f32 touchPointY = y + mTouchPointPane->mTranslate.y;
        if (x < -97.0f || x > 67.0f || touchPointY > 98.0f || y < -71.0f) {
            pinPosition.x = x;
            pinPosition.y = y;
            if (!mBasePane->isHit(&pinPosition) && (u8)mFieldMap->mStateMachine.mState == cState_MoveCancelBase && mHasBeenOverMap) {
                result = 1;
                return result;
            }
        }
    }
    result = 0;
    return result;
}

s32 MapMgr::getOtherWorldIcons(sead::PtrArrayImpl* outIcons)
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mIsCourseLoading) return 0;
    return mCourseInfo->getOtherWorldIcons(outIcons, &sStageMgr2->mLocation);
}

bool MenuMgr::isLinkCheckerReady()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (linkChecker) linkChecker = (u8)linkChecker->mState != 3 || (u8)linkChecker->mNextState != 3 ? NULL : (LinkChecker*)1;
    return (s32)linkChecker;
}

bool MenuMgr::isPinOutsideMap()
{
    s32 i = 0;
    for (;;) {
        Pin** pin = &mPins[safeIndex(i, 3)];
        if (*pin) {
            bool v = mPins[safeIndex(i, 3)]->isOutsideMap();
            if (v) break;
        }
        i++;
        if (i >= 3) return false;
    }
    return true;
}
