#pragma once

#include "Actor/Item/ItemId.hpp"
#include "Layout/SharedMessageSlot.hpp"
#include "Layout/SharedWindowSlot.hpp"
#include "Math/Vector.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "Message/SpeakerKind.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnalogTimer;
class AreaMapArrow;
class BottomScreen;
class CounterDisplay;
class DemoAButton;
class DemoSkipButton;
class DestinationIcon;
class DigitalTimer;
class DungeonName;
class Epilogue;
class FloorNumber;
class GameOver;
class GiriGiriResult;
class GuideWindow;
class ItemSelectBalloon;
class ItemShortCut;
class LinkChecker;
class MainGameScene;
class MainSystemBase;
class MaskKinstaButton;
class MessageInfo;
class MiniGameText;
class PauseWindow;
class Pin;
class PinMenuWindow;
class PinRecord;
class RaceGoalIcon;
class ScreenB;
class SelectFrame;
class SelectPowerUp;
class SellKimo;
class ShadowLinkMenu;
class Stadium;
class StadiumBottom;
class Widget;
class Wipe;
namespace nw { namespace lyt { class Pane; } }
namespace sead { class Heap; }

// Holds the menus and the parts of the lower screen, and shows and hides them.
// 0x344 bytes
class MenuMgr
{
public:
    MenuMgr(); // 0051CC00
    virtual void vf00(); // 0051CD80 v00
    void showItemMessage(s8 item, bool isRestarted); // 0051BF44
    void hideMessage(); // 0051B670
    bool isItemMessageShown(); // 0058E15C
    s32 getMessageChoice(); // 0058D8B4
    void clearMessageChoice(); // 0051ACB0
    bool isMessageClosed(); // 0058DA24
    void closeMessage(); // 0051AA44
    void showMessage(MessageInfo* message); // 00519E70
    void openItemTutorial(s32 kind); // 0051C63C
    void closeItemTutorial(); // 0051C8D0
    void onMapDestinationSet(); // 00519580
    void exitStage(); // 0051C900
    void prepareStage(); // 00519594
    void exitCourse(); // 00518D08
    void prepareCourse(); // 0051A350
    void update(); // 0051C3C8
    void showNewItem(s32 item); // 0051B874
    void showGetItemMessage(const sead::SafeString& label, bool opensItemScreen, s32 demoKind); // 0051BB74
    bool isGetItemMessageClosed(); // 0058DFB0
    void setMessagePosition(u8 kind); // 0051AE88
    void openItemScreenForGetItem(u8 kind); // 0051AC2C
    void onItemShortCutOpen(); // 005190AC
    void onItemShortCutClose(); // 005194D8
    void startItemShortCut(); // 0051C22C
    void endItemShortCut(); // 0051C2F0
    void hideSelectFrame(); // 00518F7C
    void showSelectFrame(); // 00519098
    void setSelectFrame(nw::lyt::Pane* pane); // 0051A960
    void showCollectTutorial(s32 item, bool isTouched); // 0051ABE4
    void hideCollectTutorial(); // 0051AD10
    bool isSelectFrameShown(); // 0058D768
    void startSaveIcon(u8 loopNum); // 0051ABC8
    void endSaveIcon(); // 0051AE40
    bool isSaveIconShown(); // 0058D8F0
    void initialize(); // 005191F4
    static void createInstance(sead::Heap* heap); // 0051AA64
    void closeSharedWindows(); // 0051B2D8
    void leavePause(); // 0051C54C
    static void unloadLayouts(); // 0051C60C
    void loadSaveData(void* data); // 0051C84C
    void showMiniGameText(s32 kind); // 0051B888
    bool isMessageDone(); // 0058D840
    bool isDemoAButtonHidden(); // 0058E0A8
    void closeForGetItem(); // 0051AD24
    bool isItemMenuOpen(); // 0058DB74
    bool isRaceGoalShown(); // 0058DEA4
    void hideRaceGoal(); // 0051BAEC
    bool isStadiumClosed(); // 0058D9B4
    void openStadium(); // 0051A324
    void showStadiumResult(); // 0051BE80
    void updateDigitalTimer(); // 0051C32C
    void showAnalogTimerTimeUp(); // 0051C2C4
    void closeAnalogTimer(); // 0051C048
    void openAnalogTimer(); // 0051BE54
    bool hidesMainGameScene(); // 0058DDB0
    void requestWarpToSelectedPoint(); // 0051C52C
    bool isWarpMapCanceled(); // 0058D954
    bool isWarpPointDecided(); // 0058DB14
    void closeWarpMap(); // 00519B8C
    void openWarpMap(); // 0051AF38
    void closeTopWindow(); // 0051BD54
    void skipWipe(); // 00519B4C
    Wipe* startWipeOut(bool followsPlayer, bool usesPlayerPosition, f32 inFrames, f32 waitFrames, f32 outFrames); // 00462C48
    void openGiriGiriResult(bool hasBonus); // 0051BD68
    void playGiriGiriResultPosAnim(); // 0051C304
    void startGiriGiriBonus(f32 rate); // 0051C378
    void countGiriGiriBonus(); // 0051C3A0
    void startGiriGiriCount(); // 0051C3B4
    bool isGiriGiriResultClosed(); // 0058E108
    bool isGiriGiriBonusShown(); // 0058E1FC
    bool isGiriGiriReadyToCount(); // 0058E214
    bool isGiriGiriCountEnd(); // 0058E22C
    bool isMiniGameTextClosed(); // 0058DCB8
    void setMessageNumber(s16 value, s32 index); // 0051C090
    void showRaceGoalIcon(); // 0051B70C
    bool isStadiumClosed_0058DA50(); // 0058DA50
    void playGameOverEndAnim(); // 0046B554
    void openGameOver(); // 0051BB50
    void endRentItemBack(); // 0051C080
    bool isGameOverContinueChosen(); // 0058E148
    bool isGameOverQuitChosen(); // 0058DD9C
    bool isGameOverDungeonChosen(); // 0058E258
    bool isGameOverHouseChosen(); // 0058E244
    bool isGameOverHouseBlackSmith(); // 0058E134
    bool isGameOverInDungeonSand(); // 0058E194
    bool isGameOverOpen(); // 0058DFF0
    void setMessageString(sead::WSafeString* text); // 0051C15C
    void setMessageLabel(sead::SafeString* file, sead::SafeString* label); // 0051C0C4
    void closeMainGameScene(); // 0051B6E4
    void showLinkCheckerMapState(); // 0051C38C
    void cancelItemSelection(); // 0051AA0C
    void guideToButtons(); // 0051B770
    void guideToSlider(); // 0051B784
    void guideToItem(); // 0051B3B0
    void hideGuides(); // 0051ABB4
    void enableButtons(); // 0051AAD0
    void enableSlider(); // 0051AAE4
    void startSliderDemo(); // 0051BFB8
    void endSliderDemo(); // 0051B3F0
    void openForGetItem(); // 0051C01C
    void hidePins(); // 0051AAF8
    void openSelectPowerUp(); // 0051B3C4
    void startDigitalTimer(bool frames); // 0051B798
    bool isItemTutorialClosed(); // 0058D6D0
    bool isItemMenuReady(); // 0058D874
    void setSellKimoPrices(s16 blue, s16 yellow, s16 purple); // 0051A974
    void openSellKimo(); // 0051AE5C
    bool getSellKimoNums(u8* outBlue, u8* outYellow, u8* outPurple); // 0058D794
    bool isSellKimoClosed(); // 0058DCE4
    void resetLifeGauge(); // 0051B7C4
    void startGaugeFailure(); // 00519D38
    void openWarpMapForNewPoint(s32 flagNum); // 0051B494
    bool isPinMenuClosed(); // 0058D888
    bool isWarpChoicesClosed(); // 0058DC54
    bool isCollectMenuShown(); // 0058D7CC
    bool isCollectMenuActive(); // 0058D724
    bool isCollectMenuClosed(); // 0058D808
    void destroyCollectMenu(); // 0051ACC4
    bool openCollectMenu(); // 005190C8
    void closeCollectMenu(); // 00519464
    void disableMapTouch(); // 0051B1E4
    void enableMapTouch(); // 0051C034
    void disableMapTouchForKinsta(); // 0051BC50
    void enableMapTouchForKinsta(); // 0051C318
    bool isTutorialKinsta(); // 0058DC10
    bool areButtonsShown(); // 0058D860
    void storeSaveData(void* data); // 0058E26C
    void showEpilogue(); // 00518F90
    bool isEpilogueOver(); // 0058DB88
    void takePin(); // 0044D0EC
    void pickUpPin(PinColor color, f32 x, f32 y); // 0051A988
    bool isPinHeld(); // 0058DD10
    void openPinMenu(sead::Vector2f* position, PinColor color); // 005191CC
    PinColor getPinMenuColor(); // 0058D6C0
    bool isPinColorChosen(); // 0058DAF8
    bool isPinDeleteChosen(); // 0058DC24
    void closeRaceGoalIcon(); // 005194F4
    void closeLinkChecker(); // 00519544
    void requestCloseLinkChecker(); // 0051B8B0
    void closeDestinationIcons(); // 0051AD38
    s32 getTakenPinNum(); // 0051ADD4
    void showDestinationIcons(sead::PtrArrayImpl* mapIcons, bool isAnimated); // 0051B8C4
    void hideOldDestinationIcons(sead::PtrArrayImpl* mapIcons, bool isAnimated); // 0051BC64
    void closeKinStaWindow(); // 0051BAA0
    void setFieldMap(Widget* fieldMap); // 0051C274
    void setAreaMapPane(nw::lyt::Pane* pane); // 0051C340
    bool isLinkCheckerReady(); // 0058D8C8
    bool isPinOutsideMap(); // 0058E048
    void reopenRaceGoalIcon(); // 0051B524
    void showLinkChecker(); // 0051B5C4
    void showPins(); // 0051BC08
    void reopenDestinationIcons(); // 0051BE94
    bool isAnyPinTaken(); // 0058E1A8
    bool isKinStaWindowClosed(); // 0058DABC
    bool isKinStaWindowReady(); // 0058DA7C
    void openKinStaWindow(); // 00519D74
    void requestCloseKinStaWindow(); // 0051AA20
    bool isFieldMapReady(); // 0051B0B4
    void setLinkCheckerPlace(sead::Vector3f* position); // 0051AC40
    void updateLinkCheckerPlace(); // 0051B5F0
    void setRaceGoalIconShown(bool isShown); // 0051B7D8
    PinRecord* getPinRecord(s32 isLightWorld, s32 index); // 0051AB94
    sead::Vector3f* getLinkCheckerPlace(); // 0051AB7C
    PinRecord* setPinRecord(s32 isLightWorld, s32 index, PinRecord* record); // 0058FB88
    void showMainSystemBase(); // 00519D4C
    void showKinStaButton(); // 0051AC54
    void hideKinStaButton(); // 0051B06C
    void startTutorialKinsta(); // 0051BFCC
    void endTutorialKinsta(); // 0051BA4C
    bool isSelectPowerUpClosed(); // 0058DC8C
    ItemId getSelectedPowerUp(); // 0058DFDC
    void setSpeakerKind(SpeakerKind kind); // 0051B1D0
    void setSpeakerName(MessageInfo* name); // 0051B0C8
    void enterPause(); // 00518FA4
    bool isCollectMenuPreparing(); // 0058D90C
    bool isWipeShown(); // 0058D9E0
    bool isWipeClosed(); // 0058DA04
    void decideItemSelectBalloon(); // 0051B220
    void closeItemSelectBalloon(); // 0051B6D0
    bool isItemSelectBalloonTouched(); // 0058DC40
    void destroyTopWindow(); // 0051B240
    void updateDungeonMapMask(); // 0051B20C
    bool isItemSelectionDone(); // 0058DE90
    void showWarpPoint(const sead::SafeString& file, const sead::SafeString& label, WarpPointScroll scroll); // 0051AEA4
    void decideWarpPoint(); // 0051B698
    void hideLinkCheckerMapState(); // 0051C218
    void showItemSelectBalloon(sead::Vector2f* position, bool isButtonY); // 0051B2AC
    void showDemoAButton(); // 0051BB3C
    void closeWarpPointArrows(); // 0051C240
    bool isWarpPointReady(); // 0058DBA4
    bool isItemSlideTutorialOpen(); // 0058E0D4

    u8 unk4[0x10];
    SharedMessageSlot mMessageSlot; // 14
    SharedWindowSlot mBottomSlot; // 48
    SharedWindowSlot mTopSlot; // 64
    MainSystemBase* mMainSystemBase; // 80
    ScreenB* mScreenB; // 84
    BottomScreen* mBottomScreen; // 88
    DemoSkipButton* mDemoSkipButton; // 8C
    AreaMapArrow* mAreaMapArrows[4]; // 90
    PinMenuWindow* mPinMenuWindow; // A0
    Pin* mPins[3]; // A4
    LinkChecker* mLinkChecker; // B0
    DestinationIcon* mDestinationIcons[8]; // B4
    RaceGoalIcon* mRaceGoalIcon; // D4
    SelectFrame* mSelectFrame; // D8
    ItemSelectBalloon* mItemSelectBalloon; // DC
    MaskKinstaButton* mMaskKinstaButton; // E0
    MainGameScene* mMainGameScene; // E4
    ItemShortCut* mItemShortCut; // E8
    PauseWindow* mPauseWindow; // EC
    GameOver* mGameOver; // F0
    Wipe* mWipe; // F4
    GuideWindow* mGuideWindow; // F8
    FloorNumber* mFloorNumber; // FC
    DungeonName* mDungeonName; // 100
    DemoAButton* mDemoAButton; // 104
    SelectPowerUp* mSelectPowerUp; // 108
    AnalogTimer* mAnalogTimer; // 10C
    MiniGameText* mMiniGameText; // 110
    Stadium* mStadium; // 114
    StadiumBottom* mStadiumBottom; // 118
    GiriGiriResult* mGiriGiriResult; // 11C
    DigitalTimer* mDigitalTimer; // 120
    SellKimo* mSellKimo; // 124
    Epilogue* mEpilogue; // 128
    ShadowLinkMenu* mShadowLinkMenu; // 12C
    CounterDisplay* mCounterDisplay; // 130
    SpeakerKind mSpeakerKind; // 134
    u8 unk135[0x1];
    MenuSaveData mSaveData; // 136
    u8 unk336[0x2];
    s32 mShownRupeeNum; // 338
    u8 unk33C; // 33C
    bool mHasMessageLostFocus; // 33D
    u16 mFlags; // 33E
    u8 mCreateFlags; // 340
    u8 unk341[0x3];
};
