#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimTouchButton;
class LayoutWidget;
class WarpBalloon;
class WarpButton;
class WarpIcon;

// The map with the weather vanes that Irene's broom can fly to; also shown when a new one is found.
// 0x1bc bytes
class WarpChoices : public LayoutWindow
{
public:
    enum State {
        cState_Invalid = 0,
        cState_Wait = 1,
        cState_Selected = 2,
        cState_Pushed = 3,
        cState_FadeOutIcon = 4,
        cState_Decided = 5,
        cState_AddPoint = 6,
    };

    SEAD_RTTI_OVERRIDE(WarpChoices, LayoutWindow);
    WarpChoices(); // 0043A908
    virtual void startIn(); // 00438C78 v14
    virtual void startWait(); // 00438C0C v24
    virtual void updateWait(); // 00438B94 v28
    virtual void startOut(); // 00438F04 v2C
    virtual bool isOutDone(); // 00438E0C v30
    virtual void onHidden(); // 0043A24C v34
    void enterInvalid(); // 00439C8C
    void executeInvalid(); // 00439004
    void enterWait(); // 0043928C
    void executeWait(); // 0043A4C4
    void enterSelected(); // 00439CA4
    void executeSelected(); // 0043939C
    void enterPushed(); // 00439A70
    void executePushed(); // 00438D98
    void enterFadeOutIcon(); // 00439D84
    void executeFadeOutIcon(); // 00439AA8
    void enterDecided(); // 00439C64
    void executeDecided(); // 00439000
    void enterAddPoint(); // 00439C90
    void executeAddPoint(); // 00439288
    void requestWarp(); // 0043A1F8
    void openForNewPoint(s32 flagNum); // 00439A60
    s32 findNextIcon(); // 00439040
    void playSelectSE(LayoutWidget* widget); // 00439178
    void showIcons(); // 00439E74

    LayoutAnim mBackInAnim; // 74
    LayoutAnim mOKInAnim; // 80
    LayoutAnim mCancelInAnim; // 8C
    LayoutAnim mBackOutAnim; // 98
    LayoutAnim mOKOutAnim; // A4
    LayoutAnim mCancelOutAnim; // B0
    LayoutAnim mInformationAnim; // BC
    StateMachine<WarpChoices> mStateMachine; // C8
    WarpButton* mButtons[13]; // EC
    WarpIcon* mNewPointIcons[13]; // 120
    sead::PtrArrayImpl mMapIcons; // 154
    s32 mIconNum; // 160
    s32 mSortedIcons[13]; // 164
    WarpBalloon* mBalloons[2]; // 198
    u8 mBalloonIndex; // 1A0
    u8 unk1A1[0x3];
    AnimTouchButton* mBackButton; // 1A4
    AnimTouchButton* mOKButton; // 1A8
    AnimTouchButton* mCancelButton; // 1AC
    s16 mSelectedIcon; // 1B0
    bool mIsDecidedWithoutButton; // 1B2
    u8 unk1B3[0x1];
    s32 mNewPointFlag; // 1B4
    s32 mRepeatTimer; // 1B8
};
