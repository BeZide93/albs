#include "Menu/FieldMapOut.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSlits.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinSticked.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Scene/StageMgr.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "Types.hpp"

bool FieldMap::isOutDone()
{
    s32 isDone = InOutWidget::isOutDone();
    s8 state = mStateMachine.mState;
    if (state == 1) {
        mStateMachine.change(cState_Area);
        isDone = 0;
    } else if (state == 3) {
        mStateMachine.change(cState_Field);
        isDone = 0;
    }
    MapScopeButton* scopeButton = mScopeButton;
    s8 scopeState = scopeButton->mState;
    if (scopeState != 0 || (u8)scopeButton->mNextState != 0) {
        if (scopeState == 3 && (u8)scopeButton->mNextState == 3) scopeButton->requestOut();
        isDone = 0;
    }
    MapKinStaButton* kinStaButton = mKinStaButton;
    s8 kinStaState = kinStaButton->mState;
    if (kinStaState != 0 || (u8)kinStaButton->mNextState != 0) {
        if (kinStaState == 3 && (u8)kinStaButton->mNextState == 3) kinStaButton->requestOut();
        isDone = 0;
    }
    MapSwitchButton* mapSwitch = mMapSwitch;
    s8 switchState = mapSwitch->mState;
    if (switchState != 0 || (u8)mapSwitch->mNextState != 0) {
        if (switchState == 3 && (u8)mapSwitch->mNextState == 3) mapSwitch->requestOut();
        isDone = 0;
    }
    return isDone;
}

void FieldMap::startOut()
{
    InOutWidget::startOut();
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    s32 pane = 0;
    touchArea->mPane = (nw::lyt::Pane*)pane;
    if (pane != 0) pane = 1;
    u16 flags = touchArea->mFlags;
    touchArea->mFlags = pane != 0 ? flags | 64 : flags & ~64;
    bool isItemMenuOpen = sMenuMgr->isItemMenuOpen();
    if (!isItemMenuOpen) hideMarkers();
    MapScopeButton* scopeButton = mScopeButton;
    if ((u8)scopeButton->mState == 3 && (u8)scopeButton->mNextState == 3) scopeButton->requestOut();
    MapKinStaButton* kinStaButton = mKinStaButton;
    if ((u8)kinStaButton->mState == 3 && (u8)kinStaButton->mNextState == 3) kinStaButton->requestOut();
    MapSwitchButton* mapSwitch = mMapSwitch;
    if ((u8)mapSwitch->mState == 3 && (u8)mapSwitch->mNextState == 3) mapSwitch->requestOut();
    MapSlits* mapSlits = sMenuMgr->mMainSystemBase->mMapSlits;
    if (!mapSlits) return;
    mapSlits->clear();
}

void FieldMap::loadMapResources()
{
    s32 lightPathString[3];
    s32 mapPath[67];
    s32 otherMapPath[67];
    s32 worldPath[67];
    s32 otherWorldPath[52];
    s32 loadArgs[65];
    s32 length;
    s32 bufferSize;
    new ((void*)((s32)loadArgs + 0x98)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArgs, 0xA0) = 0;
    field<s32>(loadArgs, 0xA4) = 0;
    field<s32>(loadArgs, 0xA8) = 32;
    field<s32>(loadArgs, 0xAC) = 0;
    field<s32>(loadArgs, 0xB4) = 0;
    field<s32>(loadArgs, 0xB8) = 0;
    field<s32>(loadArgs, 0xC8) = (s32)"World";
    field<u8>(loadArgs, 0xCC) = 7;
    field<u8>(loadArgs, 0xCD) = 4;
    field<s32>(loadArgs, 0xB0) = 0;
    field<s32>(loadArgs, 0xBC) = 0;
    field<s32>(loadArgs, 0xC0) = 0;
    field<u8>(loadArgs, 0xCE) = 0;
    field<s32>(loadArgs, 0xC4) = (s32)data_006F5988;
    field<u8>(loadArgs, 0xCF) = 0;
    field<u8>(loadArgs, 0xD0) = 0;
    new ((void*)((s32)loadArgs + 0xD4)) sead::SafeString("");
    field<s32>(loadArgs, 0xDC) = 0;
    s32 isLight = 1;
    field<s32>(loadArgs, 0xE0) = 0;
    field<s32>(loadArgs, 0x4C) = (s32)data_006C57E0;
    field<u8>(loadArgs, 0xE4) = isLight;
    field<s32>(loadArgs, 0x48) = (s32)data_006F5988;
    field<s32>(loadArgs, 0x50) = 0;
    field<s32>(loadArgs, 0x54) = 0;
    field<s32>(loadArgs, 0x58) = 32;
    field<s32>(loadArgs, 0x5C) = 0;
    field<s32>(loadArgs, 0x68) = 0;
    field<u8>(loadArgs, 0x7C) = 7;
    field<u8>(loadArgs, 0x7D) = 4;
    field<s32>(loadArgs, 0x60) = 0;
    field<s32>(loadArgs, 0x64) = 0;
    field<s32>(loadArgs, 0x6C) = 0;
    field<s32>(loadArgs, 0x70) = 0;
    field<u8>(loadArgs, 0x7E) = 0;
    new ((void*)((s32)loadArgs + 0x74)) sead::SafeString("World");
    field<u8>(loadArgs, 0x7F) = 0;
    field<u8>(loadArgs, 0x80) = 0;
    new ((void*)((s32)loadArgs + 0x84)) sead::SafeString("");
    field<s32>(loadArgs, 0x8C) = 0;
    field<u8>(loadArgs, 0x94) = isLight;
    field<s32>(loadArgs, 0x90) = 0;
    new ((void*)((s32)loadArgs + 0xF8)) sead::SafeString("Layout/MapTexture/");
    func_00688E10((sead::BufferedSafeString*)mapPath, *(sead::SafeString*)((s32)loadArgs + 0xF8));
    func_00688E10((sead::BufferedSafeString*)otherMapPath, "Layout/MapTexture/");
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_DungeonWind) {
        if (course > cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto LA4;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto LA4;
        }
        new ((void*)((s32)loadArgs + 0xE8)) sead::SafeString("Lyt_FieldDark.bch");
        ((sead::BufferedSafeString*)mapPath)->append(*(sead::SafeString*)((s32)loadArgs + 0xE8), -1);
        goto L67;
    }
LA4:;
    new ((void*)((s32)loadArgs + 0xE8)) sead::SafeString("Lyt_FieldLight.bch");
    ((sead::BufferedSafeString*)mapPath)->append(*(sead::SafeString*)((s32)loadArgs + 0xE8), -1);
L67:;
    field<s32>(lightPathString, 0x4) = (s32)"Layout/MapTexture/Lyt_FieldLight.bch";
    vcall<void>(mapPath, 0x8);
    const char* pathString = ((sead::SafeString*)mapPath)->cstr();
    const char* i = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("Layout/MapTexture/Lyt_FieldLight.bch"))->cstr();
    if (pathString != i) {
        s32 lightPath = field<s32>(lightPathString, 0x4);
        s32 v11 = field<s32>(mapPath, 0x4);
        i = NULL;
        do {
            s32 i2 = (s8)i[v11];
            if (i2 != (s8)i[lightPath]) break;
            if (i2 == 0) goto L88;
            i = &i[1];
        } while ((s32)i <= 0x40000);
        isLight = 0;
    }
L88:;
    s32 isLightMap = isLight;
    if (isLightMap != 0) {
        field<s32>(loadArgs, 0xEC) = (s32)"Layout/MapTexture/Lyt_FieldDark.bch";
    } else {
        i = "Layout/MapTexture/Lyt_FieldLight.bch";
    }
    field<s32>(loadArgs, 0xE8) = (s32)data_006F5988;
    if (isLightMap == 0) field<s32>(loadArgs, 0xEC) = (s32)i;
    void* buffer = (void*)field<s32>(otherMapPath, 0x4);
    if (isLightMap == 0) {
        length = ((sead::SafeString*)((s32)loadArgs + 0xE8))->calcLength();
        bufferSize = field<s32>(otherMapPath, 0x8);
        if (bufferSize > length) goto LEF;
    } else {
        length = ((sead::SafeString*)((s32)loadArgs + 0xE8))->calcLength();
        bufferSize = field<s32>(otherMapPath, 0x8);
        if (bufferSize > length) goto LEF;
    }
    length = bufferSize - 1;
LEF:;
    memcpy(buffer, (void*)((sead::SafeString*)((s32)loadArgs + 0xE8))->cstr(), length);
    field<u8>(buffer, length) = 0;
    func_00688E10((sead::BufferedSafeString*)worldPath, "World/");
    ((sead::BufferedSafeString*)worldPath)->append(*(sead::SafeString*)mapPath, -1);
    sead::FileDevice* fileDevice = sGameResourceMgr->findDevice(*(sead::SafeString*)worldPath, -1);
    field<s32>(loadArgs, 0xE0) = (s32)fileDevice;
    if (fileDevice) {
        field<s32>(loadArgs, 0xD8) = field<s32>(mapPath, 0x4);
        field<u8>(loadArgs, 0xE4) = 0;
        field<u8>(loadArgs, 0xCE) = 0xC;
        mMapResource = sModelResourceMgr->load((ModelLoadArg*)((s32)loadArgs + 0x98));
        func_00688E10((sead::BufferedSafeString*)otherWorldPath, "World/");
        ((sead::BufferedSafeString*)otherWorldPath)->append(*(sead::SafeString*)otherMapPath, -1);
        sead::FileDevice* otherDevice = sGameResourceMgr->findDevice(*(sead::SafeString*)otherWorldPath, -1);
        field<s32>(loadArgs, 0x90) = (s32)otherDevice;
        if (otherDevice) {
            s32 otherPathString = field<s32>(otherMapPath, 0x4);
            field<u8>(loadArgs, 0x94) = 0;
            field<s32>(loadArgs, 0x88) = otherPathString;
            field<u8>(loadArgs, 0xCE) = 0xC;
            mOtherWorldMapResource = sModelResourceMgr->load((ModelLoadArg*)((s32)loadArgs + 0x48));
        }
    }
}

void FieldMap::prepareStage()
{
    sead::Vector3f* place;
    MenuMgr* sMenuMgr3;
    bool isFading;
    f32 x;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        s32 stage = sStageMgr2->mLocation.mStage;
        MenuMgr* sMenuMgr2 = sMenuMgr;
        if ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) {
            if (course == cCourse_IndoorLight) {
                if (stage == 0) {
                    sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceIndoorLight0);
                    goto L67;
                }
                if (stage != 0xA) goto L26;
            } else {
                if (course != cCourse_CaveDark) {
                    if (course == cCourse_CaveLight) {
                        if (stage != 0x11) goto L67;
                        sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceCaveLight17);
                        goto L67;
                    }
                    if (course == cCourse_AttractionDark) {
                        if (stage != 1) goto L67;
                        sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceAttractionDark1);
                        goto L67;
                    }
                    if (course != cCourse_IndoorDark) {
                        if (course == cCourse_IndoorLight) goto L26;
                        goto L67;
                    }
                    if (stage != 3) goto L67;
                    sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceIndoorDark3);
                    goto L67;
                }
                if (stage != 4) goto L67;
            }
            sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceCaveDark4);
            goto L67;
        L26:;
            if (stage == 0xD) sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceIndoorLight13);
        } else {
            if (course == cCourse_FieldLight) {
                if (stage == 0x25) {
                    sMenuMgr2->setLinkCheckerPlace(&sLinkPlaceFieldLight37);
                } else if (stage == 0x21) {
                    place = &sLinkPlaceFieldLight37;
                    sMenuMgr3 = sMenuMgr2;
                    goto L66;
                }
                if (stage != 0x2C) goto L67;
            } else if (course != cCourse_FieldDark || stage != 0x26) {
                goto L67;
            }
            place = &sLinkPlaceFieldLight44;
            sMenuMgr3 = sMenuMgr;
        L66:;
            sMenuMgr3->setLinkCheckerPlace(place);
        }
    L67:;
        if ((u8)mStateMachine.mState == cState_Field) {
            Course course2 = sStageMgr2->mLocation.mCourse;
            if ((u32)(course2 - 2) <= 3 || (u32)(course2 - 0x16) <= 1 || (u32)(course2 - 0x18) <= 2 || (course2 == cCourse_FieldLight && sStageMgr2->mLocation.mStage == 0xF)) {
                MapScopeButton* scopeButton = mScopeButton;
                if (!scopeButton->mIsOn) {
                    scopeButton->turnOn(true);
                    scopeButton->mExtendAnim.play(1.0f);
                }
                mIsZoomedByStage = true;
                isFading = sFaderMgr->isFading();
                if (!isFading) {
                    mStateMachine.change(cState_AreaAnim);
                } else {
                    mScopeButton->mExtendAnim.finish();
                    mStateMachine.change(cState_Area);
                    for (s32 i = 0; i < 0x14; i++) {
                        s32 ptrNum = mStuckPins.mPtrNum;
                        void* pin = (u32)ptrNum > (u32)i ? mStuckPins.mPtrs[i] : NULL;
                        if (field<u8>(pin, 0x6C) != 0) ((u32)ptrNum > (u32)i ? (PinSticked*)mStuckPins.mPtrs[i] : NULL)->standLarge();
                    }
                }
            }
        }
        MapScopeButton* scopeButton2 = mScopeButton;
        if (scopeButton2 && scopeButton2->mIsOn) {
            sMenuMgr->updateLinkCheckerPlace();
            scrollToPlayer();
            if (mScrollFramesLeft <= 0.0f) {
                mStartScroll.x = mScroll.x;
                mStartScroll.y = mScroll.y;
                mScrollFramesLeft = 24.0f;
            }
            if ((u8)mStateMachine.mState == cState_Area) updateArrows();
            if (mKinStaButton->mIsOn) {
                mAreaScroll.x = mTargetScroll.x;
                mAreaScroll.y = mTargetScroll.y;
                mTargetScroll.x = 0.0f;
                mTargetScroll.y = 0.0f;
            }
            bool isFadingNow = sFaderMgr->isFading();
            if (isFadingNow && !mKinStaButton->mIsOn) {
                mScroll.x = mTargetScroll.x;
                mScroll.y = mTargetScroll.y;
                mStartScroll.x = mTargetScroll.x;
                mStartScroll.y = mTargetScroll.y;
                mScrollFramesLeft = 0.0f;
            }
        }
        mIsWarpEndRequested = false;
        mIsWarpRequested = false;
        setMapTexture(1, mSmallMapPicture, 0);
        setMapTexture(0, mLargeMapPicture, 0);
        mNeedsSlitSearch = true;
    }
}
