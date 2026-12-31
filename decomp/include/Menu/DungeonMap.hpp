#pragma once

#include "Gfx/Viewport.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Math/Vector.hpp"
#include "Menu/DungeonMapIconKind.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class DungeonMapArrowButton;
class DungeonMapFloorButton;
class DungeonMapFloorLight;
class DungeonMapTexture;
class ModelResource;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// The map of a dungeon on the lower screen: one floor at a time, with a button for each floor, arrows when there are more than four, and icons. There is no floor 0; below 1 comes -1.
// 0x450 bytes
class DungeonMap : public WidgetGroup
{
public:
    enum State {
        cState_Standby = 0,
        cState_FloorUp = 1,
        cState_FloorDown = 2,
    };

    SEAD_RTTI_OVERRIDE(DungeonMap, WidgetGroup);
    DungeonMap(); // 00468DB8
    virtual void updateLayout(); // 00464DFC v08
    virtual void update(); // 00468D5C v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 00468820 v10
    virtual bool isInDone(); // 00464F68 v18
    virtual void startWait(); // 004650B4 v24
    virtual void updateWait(); // 00464E3C v28
    virtual void startOut(); // 0046531C v2C
    virtual bool isOutDone(); // 0046518C v30
    void showIcon(sead::Vector2f* position, DungeonMapIconKind kind, s32 index, u8 isOn); // 00464F70
    void updateSlideViewport(); // 0046594C
    void updateFloors(); // 00465A80
    void showSelectedFloor(); // 00466B38
    void updateIcons(); // 00466C40
    void showLinkIcon(sead::Vector2f* position, DungeonMapIconKind kind, s32 playerId); // 00466FE0
    void setFloorTexture(s32 floor); // 004670C4
    void updateFloorButtons(); // 0046776C
    void resetArrowButtons(); // 00467900
    void updateFloorIcons(); // 00467DC4
    s32 setMask(sead::PtrArrayImpl* shownClips, s32 floor); // 00468030
    void moveFloorLight(); // 004683CC
    void updateNameText(); // 004684B0
    void exitCourse(); // 00464DC4
    void prepareCourse(const sead::SafeString& layoutArchive); // 00465A64
    void enableTouch(); // 0046769C
    void disableTouch(); // 002BF358
    void exitFloorUp(s32 next); // 002BEAA4
    void setPlayerFloor(s8 floor); // 004653D0
    void executeFloorUp(); // 004655A8
    void executeStandby(); // 004655F0
    void loadMapTextures(const sead::SafeString& name); // 00466004
    void enterStage(); // 00466B18
    void executeFloorDown(); // 00466BF8
    void selectFloor(s32 floor); // 004671E4
    void exitStandby(s32 next); // 004673C8
    void enterFloorUp(); // 00467448
    void enterStandby(); // 004675E0
    void updateMask(); // 00467704
    void exitFloorDown(s32 next); // 00467ACC
    void enterFloorDown(); // 00467AE4
    void updateArrowButtons(); // 00467F44

    LayoutAnim mDownAnim; // C8
    LayoutAnim mUpAnim; // D4
    StateMachine<DungeonMap> mStateMachine; // E0
    nw::lyt::Pane* mNameText; // 104
    DungeonMapFloorButton* mFloorButtons[4]; // 108
    DungeonMapFloorLight* mFloorLight; // 118
    DungeonMapArrowButton* mUpButton; // 11C
    DungeonMapArrowButton* mDownButton; // 120
    s8 mTopFloor; // 124
    s8 mBottomFloor; // 125
    s8 mShownTopFloor; // 126
    s8 mShownBottomFloor; // 127
    u8 mFloorNum; // 128
    s8 mPlayerFloor; // 129
    s8 mMarkedFloor; // 12A
    s8 mSelectedFloor; // 12B
    bool mHasFloors; // 12C
    u8 unk12D[0x3];
    sead::Viewport mSlideViewport; // 130
    sead::PtrArrayImpl mIcons; // 148
    void* mIconBuffer[33]; // 154
    sead::PtrArrayImpl mMapIcons; // 1D8
    nw::lyt::Pane* mTouchPanes[4]; // 1E4
    nw::lyt::Pane* mFloorButtonPanes[4]; // 1F4
    nw::lyt::Pane* mSlideAreaPane; // 204
    nw::lyt::Pane* mUpButtonPane; // 208
    nw::lyt::Pane* mDownButtonPane; // 20C
    ModelResource* mMapResource; // 210
    nw::lyt::Pane* mMapPicture; // 214
    nw::lyt::Pane* mMaskPicture; // 218
    DungeonMapMask mMasks[2]; // 21C
    s32 mCurrentMask; // 43C
    s32 mTextureNum; // 440
    s32 mTextureNumMax; // 444
    DungeonMapTexture* mTextures; // 448
    bool mIsTouchDisabled; // 44C
    u8 unk44D[0x3];
};
