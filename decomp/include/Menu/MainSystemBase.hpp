#pragma once

#include "Event/MessageFlowPlayer.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/BButtonIcon.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBaseDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimTouchButton;
class DungeonMap;
class FieldMap;
class InOutWidget;
class ItemMenu;
class MapSlits;
class MenuSaveData;
class MessageWriter;
namespace nw { namespace lyt { class Pane; } }

// The lower screen during play: rupees, the B button's icon, the buttons for bell, collection and items, the map and the item menu.
// 0x1a0 bytes
class MainSystemBase : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MainSystemBase, LayoutWindow);
    MainSystemBase(MenuSaveData* a1); // 0043E278
    virtual void startIn(); // 0043C2C8 v14
    virtual bool isInDone(); // 0043C25C v18
    virtual void startWait(); // 0043C2A4 v24
    virtual void updateWait(); // 0043C134 v28
    virtual void startOut(); // 0043C460 v2C
    virtual bool isOutDone(); // 0043C418 v30
    virtual void onHidden(); // 0043DF84 v34
    void enterStepMap(); // 002BECDC
    void executeStepMap(s32 a1, s32 a2, s32 a3); // 002BEEA8
    void updateBButtonIcon(); // 0043E11C
    nw::lyt::Pane* findSwordPane(s32 icon); // 00573650
    void onMapDestinationSet(); // 0043C48C
    void showNewItem(s32 item); // 0043DB7C
    void openForGetItem(u8 kind); // 0043D280
    void startItemShortCut(); // 0043DCD4
    void endItemShortCut(); // 0043DD68
    void playShortCutIn(); // 0043D898
    void exitCourse(); // 0043BFD4
    void prepareCourse(); // 0043C870
    void setButtonWidth(f32 width); // 0043C520
    void exitStage(); // 0043E0AC
    void closeWarpMap(); // 0043DAF0
    void closeForGetItem(); // 0043D33C
    bool isItemMenuOpen(); // 005737F8
    void hideRaceGoal(); // 0043DBCC
    bool isWarpMapOpen(); // 00573824
    void cancelItemSelection(); // 00476BA0
    void showRaceGoal(); // 0043DB5C
    void guideToButtons(); // 0047A724
    void guideToSlider(); // 0047A844
    void guideToItem(); // 0043D904
    void hideGuides(); // 004789F8
    void enableButtons(); // 00478928
    void enableSlider(); // 004789A8
    void startSliderDemo(); // 0047A4D4
    void endSliderDemo(); // 0047A488
    bool isItemMenuReady(); // 005737B8
    void openWarpMapForNewPoint(); // 0043D944
    void enterNormal(); // 0043D474
    void executeNormal(); // 0043C408
    void enterWarp(); // 0043D0D8
    void executeWarp(); // 0043E268
    void exitWarp(); // 0047AE34
    void enterWarpPointAdd(); // 0043DE30
    void executeWarpPointAdd(); // 0043DAE0
    void exitWarpPointAdd(); // 0043DDD8
    void enterCollect(); // 0043D78C
    void executeCollect(); // 0043C684
    void exitCollect(); // 0043D73C
    void enterItem(); // 0043CFFC
    void executeItem(); // 0043E258
    void exitItem(); // 0043CFA8
    void enterItemViewer(); // 0043DC28
    void executeItemViewer(); // 0043D4F4
    void exitItemViewer(); // 0043C6B8
    void enterStepTutorial(); // 0043DA74
    void executeStepTutorial(); // 0043D13C
    void exitStepTutorial(); // 0043D9EC
    void enterStepBellGet(); // 0043CE28
    void executeStepBellGet(); // 0043C658
    void enterStepBellOpen(); // 0043DA18
    void executeStepBellOpen(); // 0043CF5C
    void enterStepTutorialKinsta(); // 0043DF04
    void exitStepTutorialKinsta(); // 0043DEC8
    void executeStepItemOpen(); // 0043D104
    void enterStepItemSelect(); // 00478DBC
    void executeStepItemSelect(); // 0043D488
    void exitStepItemSelect(); // 0043DBD8
    void executeStepItemClose(); // 0043D2B8
    void enterStepWarpOpen(); // 0043DAD0
    void executeStepWarpOpen(); // 0043D18C
    void executeStepWarpClose(); // 0043D2E0
    void executeStepCollectOpen(); // 0043D6A4
    void enterStepCollectWait(); // 0043DD2C
    void executeStepCollectWait(); // 0043D6D4
    void executeStepCollectClose(); // 0043D9B4
    void showButtons(); // 0043C6E4
    void hideButtons(); // 0043CE2C
    void showRupeesAndBButton(); // 0043D388
    void hideRupeesAndBButton(); // 0043D1D4
    void showRupees(); // 0043D5CC
    void showAll(); // 0043D370
    void onButtonsShown(); // 0043D560
    void onShortCutShown(); // 001B6C24
    void playBaseAnim(); // 0043C4FC
    void openWarpMap(); // 0043D434
    void storePins(); // 0043C3F4
    void disableMapTouch(); // 0043D7EC
    void enableMapTouch(); // 0043DE84
    void disableMapTouchForKinsta(); // 0043DC90
    void enableMapTouchForKinsta(); // 0043DF40
    bool areButtonsShown(); // 00573738
    bool isTutorialKinsta(); // 005737A4
    void enterStage(); // 002314C0
    void enterStepCollectClose(); // 0043DE20
    void enterStepItemOpen(); // 0043DA70
    void enterStepItemClose(); // 0043DBC4
    void enterStepWarpClose(); // 0043DBC8
    void executeStepTutorialKinsta(); // 0043DC8C
    void enterStepCollectOpen(); // 0043DD28
    bool isFieldMapReady(); // 0043D660
    void showKinStaButton(); // 0043D310
    void hideKinStaButton(); // 0043D634
    void startTutorialKinsta(); // 0043DBB0
    void endTutorialKinsta(); // 0043D620
    void requestCloseWarpMap(); // 0043C818
    void updateDungeonMapMask(); // 0043D874
    bool isItemSelectionDone(); // 00573A00

    StateMachine<MainSystemBase> mStateMachine; // 74
    StateMachine<MainSystemBase> mStepMachine; // 98
    LayoutAnim mBaseAnim; // BC
    LayoutAnim mRupeeAnim; // C8
    MessageInfo mRupeeMessage; // D4
    MessageWriter* mRupeeWriter; // E4
    nw::lyt::Pane* mRupeePane; // E8
    LayoutAnim mIconAnim; // EC
    LayoutAnim mBButtonAnim; // F8
    nw::lyt::Pane* mSwordPane; // 104
    nw::lyt::Pane* mSwimPane; // 108
    nw::lyt::Pane* mBButtonPane; // 10C
    BButtonIcon mBButtonIcon; // 110
    u8 unk111[0x3];
    LayoutAnim mBellAnim; // 114
    AnimTouchButton* mBellButton; // 120
    LayoutAnim mCollectAnim; // 124
    AnimTouchButton* mCollectButton; // 130
    LayoutAnim mItemAnim; // 134
    AnimTouchButton* mItemButton; // 140
    AnimTouchButton* mShortCutButton; // 144
    InOutWidget* mContents; // 148
    AnimTouchButton* mPressedButton; // 14C
    DungeonMap* mDungeonMap; // 150
    FieldMap* mFieldMap; // 154
    ItemMenu* mItemMenu; // 158
    MapSlits* mMapSlits; // 15C
    sead::Vector3f mPlayerPosition; // 160
    bool mIsRaceGoalShown; // 16C
    bool mIsButtonPressed; // 16D
    u8 unk16E[0x2];
    s32 mRupeeNum; // 170
    s16 mStepTimer; // 174
    u8 mShownFlags; // 176
    u8 unk177[0x1];
    LayoutAnim* mShowAnim; // 178
    LayoutAnim* mHideAnim; // 17C
    MainSystemBaseDelegate* mShowDelegate; // 180
    MainSystemBaseDelegate* mHideDelegate; // 184
    u8 mAnimStep; // 188
    u8 unk189[0x3];
    MainSystemBaseDelegate mAnimDelegate; // 18C
    u8 mGetItemKind; // 19C
    bool mIsIconOut; // 19D
    u8 unk19E; // 19E
    u8 unk19F[0x1];
};
