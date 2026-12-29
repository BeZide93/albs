#pragma once

#include "Actor/Item/ItemId.hpp"
#include "Gfx/Viewport.hpp"
#include "Layout/ItemIconKind.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/SelectPowerUpDelegate.hpp"
#include "Menu/SelectPowerUpEntry.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ArrowButton;
class ItemIcon;
class ItemIconInfo;
class MessageWriter;
struct S_C_006F2854_110;
struct S_C_006F2854_74;
class ScrollSelector;
class SelectPowerUp;
class TouchArea;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_C_006F2854_74
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006F2854_110
{
    u8 unk0[0x4];
};

// The menu that asks which item should be made stronger; it lists the items of level 2.
// 0x160 bytes
class SelectPowerUp : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_Anim = 1,
    };

    SEAD_RTTI_OVERRIDE(SelectPowerUp, LayoutWindow);
    SelectPowerUp(); // 0046E07C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0046DC8C v10
    virtual void startIn(); // 0046D808 v14
    virtual void startWait(); // 0046D7EC v24
    virtual void updateWait(); // 0046D76C v28
    virtual void startOut(); // 0046D918 v2C
    void showEntry(nw::lyt::Pane* pane, s32 index, s32 showsIcon); // 0046D984
    void updateNameArea(); // 0046DAD0
    void executeWait(); // 0046DEE4
    void enterWait(); // 004B961C
    void executeAnim(); // 0046DEC0
    void onScrollEnd(); // 0046D930
    void onScrollNext(); // 0046DBE4
    void onScrollPrev(); // 0046DC38

    StateMachine<SelectPowerUp> mStateMachine; // 74
    const char16* mCancelText; // 98
    ArrowButton* mArrowL; // 9C
    ArrowButton* mArrowR; // A0
    ItemIcon* mItemIcon; // A4
    ScrollSelector* mSelector; // A8
    nw::lyt::Pane* mItemNamePane; // AC
    nw::lyt::Pane* mAreaPane; // B0
    nw::lyt::Pane* mClippedOutPane; // B4
    MessageWriter* mMessageWriter; // B8
    nw::lyt::Pane* mNameTextR; // BC
    nw::lyt::Pane* mNameTextL; // C0
    TouchArea* mDecideArea; // C4
    SelectPowerUpEntry mEntries[9]; // C8
    s32 mEntryNum; // 110
    SelectPowerUpDelegate mNextDelegate; // 114
    SelectPowerUpDelegate mPrevDelegate; // 124
    SelectPowerUpDelegate mScrollEndDelegate; // 134
    sead::Viewport mNameArea; // 144
    ItemId mSelectedItem; // 15C
};

ItemIconKind getItemIconKind(ItemId item); // 0031B7D0
const char* getItemNameLabel(s32 index); // 00426294
s32 getItemNameIndex(s32 item); // 00426D60

extern sead::SafeString sSelectPowerUpLayoutName;
extern sead::SafeString sSelectPowerUpItemNamePaneName;
extern sead::SafeString sSelectPowerUpAreaPaneName;
extern sead::SafeString sSelectPowerUpClippedOutPaneName;
extern sead::SafeString sSelectPowerUpMessageFileName;
extern sead::SafeString sSelectPowerUpCancelLabel;
extern ItemIconInfo sItemIconInfos[32];
