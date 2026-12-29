#pragma once

#include "Gfx/Viewport.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Math/Vector.hpp"
#include "Menu/FieldMapSlit.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinColor.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class GameTextBox;
class MapArrowButton;
class MapKinStaButton;
class MapScopeButton;
class MapSwitchButton;
class ModelResource;
class TouchArea;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// The map on the lower screen: the whole field with its icons, pins and cracks, or an area of it close up, which can be scrolled.
// 0x418 bytes
class FieldMap : public WidgetGroup
{
public:
    enum State {
        cState_Field = 0,
        cState_AreaAnim = 1,
        cState_Area = 2,
        cState_FieldAnim = 3,
        cState_PrepareKinsta = 4,
        cState_StartKinsta = 5,
        cState_Kinsta = 6,
        cState_EndKinsta = 7,
        cState_SwitchWarp = 9,
        cState_Warp = 10,
        cState_EndWarpReq = 11,
        cState_EndWarp = 12,
    };

    SEAD_RTTI_OVERRIDE(FieldMap, WidgetGroup);
    FieldMap(); // 0044BB94
    virtual void updateLayout(); // 00445C68 v08
    virtual void update(); // 0044B264 v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0044B0E0 v10
    virtual void startIn(); // 00446304 v14
    virtual bool isInDone(); // 004460E4 v18
    virtual void startWait(); // 00446254 v24
    virtual void updateWait(); // 00445FC4 v28
    virtual void startOut(); // 00446DEC v2C
    virtual bool isOutDone(); // 00446D0C v30
    virtual void onHidden(); // 0044B400 v34
    void onMapDestinationSet(); // 0044A9F8
    void exitCourse(); // 00446824
    void prepareCourse(); // 0044AF94
    void skipWarpAnimations(); // 004493C4
    void enableTouch(); // 0044AD64
    void disableTouch(); // 00448E30
    void enableTouchForKinsta(); // 0044AE1C
    void disableTouchForKinsta(); // 0044A108
    void storePins(); // 00446828
    void exitStage(); // 0044B62C
    void pickUpPin(PinColor color, f32 x, f32 y); // 00446B50
    void placePin(sead::Vector2f* position, PinColor color); // 00446980
    void stickPin(sead::Vector2f* position, PinColor color); // 00446A68
    void separatePin(sead::Vector2f* position); // 0044A374
    f32 findNearestPin(sead::Vector2f* position, sead::Vector2f* outOffset, sead::Vector2f* outPinPosition); // 0044A2D8
    void setPinsEnabled(bool isEnabled); // 004490C4
    void showPinBase(); // 00448700
    void hidePinBase(); // 00448FD0
    void enterField(); // 004483A8
    void executeField(); // 004458B4
    void enterAreaAnim(); // 004490FC
    void executeAreaAnim(); // 00447B00
    void enterArea(); // 00447C28
    void executeArea(); // 0044B758
    void enterFieldAnim(); // 00449680
    void executeFieldAnim(); // 00448354
    void enterPrepareKinsta(); // 0044AAE8
    void executePrepareKinsta(); // 00449A00
    void enterStartKinsta(); // 0044A238
    void executeStartKinsta(); // 00448DA8
    void enterKinsta(); // 00448880
    void executeKinsta(); // 00446B60
    void enterEndKinsta(); // 004494C0
    void executeEndKinsta(); // 00448244
    void enterSwitchWarp(); // 00449D7C
    void executeSwitchWarp(); // 004488CC
    void enterWarp(); // 00447E24
    void executeWarp(); // 0044BB74
    void enterEndWarpReq(); // 00449D78
    void executeEndWarpReq(); // 00448850
    void enterEndWarp(); // 00448CA8
    void executeEndWarp(); // 00447770
    void hideMarkers(); // 004460EC
    void loadPins(); // 00446668
    void loadMapResources(); // 00446EAC
    void setMapTexture(s32 index, nw::lyt::Pane* pane, s32 isOtherWorld); // 00447E28
    void holdMoveSE(s32 isShort, f32 distance); // 00448138
    void updateScroll(); // 004484E0
    void updateDrag(); // 00448A94
    void scrollTowardPin(); // 00449B1C
    void scrollToPlayer(); // 00449C40
    void updateIcons(bool isAnimated); // 00449FD0
    void updateArrows(); // 0044AEC8
    void updatePinStock(); // 0044AFE8
    void resetPinBase(); // 0044A198
    void resetPinBaseHidden(); // 0044AA80
    s32 updateOtherWorld(); // 0044A798
    void prepareStage(); // 00447390
    void showMarkers(); // 00447A40
    void resetState(); // 004479B4
    void turnOffKinStaButton(); // 0044797C
    void updateTouchViewport(); // 004478BC
    void closeControls(); // 00445EDC
    void openControls(); // 00448ECC
    void showKinStaButton(); // 00446C4C

    LayoutAnim mZoomAnim; // C8
    LayoutAnim mSetWarpAnim; // D4
    LayoutAnim mSetMapAnim; // E0
    LayoutAnim mPinStockAnim; // EC
    LayoutAnim mScopeInAnim; // F8
    LayoutAnim mScopeOutAnim; // 104
    LayoutAnim mKinStaInAnim; // 110
    LayoutAnim mKinStaOutAnim; // 11C
    LayoutAnim mLeaveBaseAnim; // 128
    LayoutAnim mBackToBaseAnim; // 134
    LayoutAnim mPinValidAnim; // 140
    LayoutAnim mBaseValidAnim; // 14C
    StateMachine<FieldMap> mStateMachine; // 158
    sead::PtrArrayImpl mMapIcons; // 17C
    MapArrowButton* mArrows[4]; // 188
    u8 unk198[0x10];
    u8 unk1A8; // 1A8
    u8 unk1A9[0x3];
    sead::PtrArrayImpl mStuckPins; // 1AC
    void* mStuckPinBuffer[20]; // 1B8
    s8 mPinStockNum; // 208
    u8 unk209[0x3];
    MapScopeButton* mScopeButton; // 20C
    MapKinStaButton* mKinStaButton; // 210
    MapSwitchButton* mMapSwitch; // 214
    nw::lyt::Pane* mMapTouchPane; // 218
    nw::lyt::Pane* mAreaMapPane; // 21C
    nw::lyt::Pane* mFieldMapPane; // 220
    nw::lyt::Pane* mPinUsableAreaPane; // 224
    GameTextBox* mPinStockTextBox; // 228
    nw::lyt::Pane* mPinBasePane; // 22C
    TouchArea* mPinBaseTouchArea; // 230
    ModelResource* mMapResource; // 234
    ModelResource* mOtherWorldMapResource; // 238
    nw::lyt::Pane* mSmallMapPicture; // 23C
    nw::lyt::Pane* mLargeMapPicture; // 240
    bool mIsOtherWorldShown; // 244
    u8 unk245[0x3];
    sead::Vector2f mScroll; // 248
    sead::Vector2f mTargetScroll; // 250
    sead::Vector2f mStartScroll; // 258
    f32 mScrollFramesLeft; // 260
    sead::Vector2f mScrollVelocity; // 264
    sead::Vector2f mTouchPosition; // 26C
    sead::Vector2f mPrevTouchPosition; // 274
    bool mIsDragging; // 27C
    u8 unk27D[0x3];
    s32 mDoubleTapTimer; // 280
    bool mIsWarpRequested; // 284
    bool mIsWarpEndRequested; // 285
    u8 unk286[0x2];
    sead::Vector2f mAreaScroll; // 288
    bool mIsArea; // 290
    bool mIsZoomedByStage; // 291
    bool mIsTouchDisabled; // 292
    bool mIsDisabledForKinsta; // 293
    bool mNeedsSlitSearch; // 294
    bool mNeedsSlitUpdate; // 295
    u8 unk296[0x2];
    FieldMapSlit mSlits[30]; // 298
    sead::Viewport mTouchViewport; // 400
};
