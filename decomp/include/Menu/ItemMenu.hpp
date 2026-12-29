#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Math/Vector.hpp"
#include "Menu/C_006F8080.hpp"
#include "Menu/ItemSelectFrame.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ItemButton;
class ItemDrag;
class ItemGuide;
class ItemGuideMask;
class ItemMenu;
class ItemPanel;
class ItemSlider;
class LayoutWindow;
class MenuMgr;
struct S_005228DC;
struct S_005229AC;
struct S_005229AC_0;
struct S_005229AC_0_10;
struct S_005229AC_0_10_0;
struct S_00573720;
struct S_00573720_;
struct S_00573720_10C;
struct S_0066E870;
class SoundMgr;

// 0x6b8 bytes, as far as is known
struct S_005228DC
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x64];
    u8 unk70; // 70
    u8 unk71[0x25b];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x13c];
    MapEffects unk40C; // 40C
    u8 unk530[0x68];
    u8 unk598; // 598
    u8 unk599; // 599
    u8 unk59A; // 59A
    u8 unk59B[0xfe];
    s8 unk699; // 699
    u8 unk69A[0x6];
    PlayerItemSlot unk6A0; // 6A0
    PlayerItemSlot unk6AC; // 6AC
};

// 0x4 bytes, as far as is known
struct S_005229AC
{
    S_005229AC_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_005229AC_0
{
    u8 unk0[0x10];
    S_005229AC_0_10* unk10; // 10
};

// 0x30 bytes, as far as is known
struct S_005229AC_0_10_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x20 bytes, as far as is known
struct S_0066E870
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x4 bytes, as far as is known
struct S_005229AC_0_10
{
    S_005229AC_0_10_0* unk0; // 0
};

// 0x68 bytes, as far as is known
struct S_00573720_10C
{
    u8 unk0[0x54];
    s32 unk54; // 54
    u8 unk58[0xc];
    s32 unk64; // 64
};

// 0x110 bytes, as far as is known
struct S_00573720
{
    u8 unk0[0x10c];
    S_00573720_10C* unk10C; // 10C
};

// 0x8 bytes, as far as is known
struct S_00573720_
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// The items on the lower screen: the panels, the X and Y buttons that they are dragged to, and the slider for the shortcut list.
// 0x324 bytes
class ItemMenu : public WidgetGroup, public C_006F8080
{
public:
    SEAD_RTTI_OVERRIDE(ItemMenu, WidgetGroup);
    ItemMenu(s32 a1, s32 a2); // 0047C084
    virtual void startIn(); // 00476FA0 v14
    virtual void updateWait(); // 00476D3C v28
    virtual void onHidden(); // 0047B4C0 v34
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    void func_0047AF5C(); // 0047AF5C
    s32 swapPanels(s32 a, s32 b); // 00478A6C
    void select(s32 index, u8 a2); // 00478CB8
    void updatePanels(bool a1); // 00479214
    void updateButtonItems(); // 00479404
    void setCursorPane(s32 index); // 00479548
    s32 placeCursor(s32 index); // 0047A260
    void showPanels(s32 a1); // 0047A9DC
    void hidePanels(); // 0047AE74
    void updateShortCut(); // 0047B5E4
    void markShortCutPanels(); // 00231598
    s32 selectByButtons(); // 004778C8
    void showNewItem(s32 item); // 00478EB0
    void exitCourse(); // 00476C08
    void prepareCourse(); // 00478068
    void cancelSelection(); // 00476BA8
    void openShortCutY(); // 0047A614
    void openShortCutX(); // 0047A69C
    void guideToButtons(); // 0047A72C
    void guideToSlider(); // 0047A84C
    void guideToItem(sead::Vector2f* position, bool hasBell); // 0047A5B4
    void hideGuides(); // 00478A00
    void enableButtons(); // 00478930
    void enableSlider(); // 004789B0
    void startSliderDemo(); // 0047A4DC
    void endSliderDemo(); // 0047A490
    bool isReady(); // 00579F5C
    void hide(bool isInstant); // 00476CA0
    bool startOpen(); // 00477024
    void show(); // 00478DEC
    void hideForMap(); // 0047AF3C
    void showAfterMap(); // 0047AE54
    void openForGetItem(s32 kind); // 00478E08
    bool isSelectionDone(); // 00479E9C
    bool isGuideOnButton(); // 00579CEC
    bool isClosed(); // 00579EF8
    void executeStepConfig(); // 00477554
    void executeStepDropXY(); // 00477584

    StateMachine<ItemMenu> mStateMachine; // CC
    StateMachine<ItemMenu> mStepMachine; // F0
    u8 mMessageRequest; // 114
    s8 mMessageItem; // 115
    u8 unk116; // 116
    u8 unk117[0x1];
    ItemPanel* mPanelsByItem[20]; // 118
    ItemPanel* mPanels[20]; // 168
    LayoutAnim unk1B8; // 1B8
    u8 unk1C4[0x30];
    ItemButton* mButtonX; // 1F4
    ItemButton* mButtonY; // 1F8
    u8 unk1FC[0x4];
    ItemDrag* mDrag; // 200
    ItemDrag* mSwapDrag; // 204
    ItemSlider* mSlider; // 208
    u8 unk20C[0x4];
    ItemGuide* mGuideX; // 210
    ItemGuide* mGuideY; // 214
    ItemGuideMask* mGuideMask; // 218
    ItemSelectFrame mSelectFrame; // 21C
    s32 mWaitTimer; // 298
    f32 unk29C; // 29C
    SoundHandle unk2A0; // 2A0
    s32 unk300; // 300
    s32 unk304; // 304
    s8 mSelected; // 308
    s8 mLastSelected; // 309
    s8 mGrabbed; // 30A
    s8 mNewPanel; // 30B
    bool mIsOpening; // 30C
    u8 unk30D; // 30D
    bool mIsShown; // 30E
    u8 unk30F; // 30F
    u8 unk310; // 310
    u8 unk311; // 311
    u8 unk312[0x2];
    EventPlayer* mEventPlayer; // 314
    sead::Vector3f mEffectPosition; // 318
};

void func_00477088(ItemMenu* a0); // 00477088
bool isWindowTouched(void* windowFocusMgr, LayoutWindow* window); // 005228DC
void func_00573720(S_00573720* a0, S_00573720_* a1); // 00573720
s32 func_005880A8(SoundMgr* a0, const sead::SafeString& a1, s32 a2, f32 f0); // 005880A8
void func_0058D7B8(MenuMgr* a0, S_00573720_* a1); // 0058D7B8
S_0066E870* func_0066E870(StateMachine<ItemMenu>* a0, ItemMenu* a1, u8* a2); // 0066E870
