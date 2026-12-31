#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/CurveFunctions.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class KimoSelector;
class MessageWriter;
class SelectButtonBase;
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class TextBox; } }

// The menu where the player chooses how many monster parts to sell to the witch.
// 0x158 bytes
class SellKimo : public LayoutWindow
{
public:
    enum State {
        cState_SelectWait = 0,
        cState_SelectChange = 1,
        cState_DecideAnim = 2,
        cState_DecideWait = 3,
        cState_BtnIn = 4,
    };

    SEAD_RTTI_OVERRIDE(SellKimo, LayoutWindow);
    SellKimo(); // 004512A8
    virtual void startIn(); // 004503C8 v14
    virtual void startWait(); // 0045036C v24
    virtual void updateWait(); // 00450EB8 v28
    virtual void startOut(); // 004B9634 v2C
    virtual void onHidden(); // 00451218 v34
    void showMessage(s32 kind); // 0045072C
    void updatePrice(); // 00450F34
    void setPrices(s16 blue, s16 yellow, s16 purple); // 00450998
    bool getSoldNums(u8* outBlue, u8* outYellow, u8* outPurple); // 0057559C
    SelectButtonBase* getButtonAtCursor(); // 00451050
    void restoreNums(); // 004511E0
    void enterSelectWait(); // 00451158
    void executeSelectWait(); // 00450C60
    void enterSelectChange(); // 004511A8
    void executeSelectChange(); // 00450E3C
    void enterDecideAnim(); // 0045109C
    void executeDecideAnim(); // 00450A00
    void enterDecideWait(); // 0045111C
    void executeDecideWait(); // 00450AC4
    void enterBtnIn(); // 004509AC
    void executeBtnIn(); // 00450344

    StateMachine<SellKimo> mStateMachine; // 74
    KimoPositions mKimoPositions[3]; // 98
    sead::PtrArray<nw::lyt::Pane> mKimoPanes; // B0
    nw::lyt::Pane* mKimoPaneBuffer[3]; // BC
    sead::PtrArrayImpl mButtons; // C8
    SelectButtonBase* mButtonBuffer[5]; // D4
    sead::PtrArrayImpl mShownButtons; // E8
    SelectButtonBase* mShownButtonBuffer[5]; // F4
    sead::PtrArrayImpl mKimoButtons; // 108
    KimoSelector* mKimoButtonBuffer[3]; // 114
    LayoutAnim mButtonsOutAnim; // 120
    LayoutAnim mMessageAnim; // 12C
    SelectButtonBase* mSelected; // 138
    SelectButtonBase* mPrevSelected; // 13C
    MessageWriter* mPriceWriter; // 140
    nw::lyt::TextBox* mPriceText; // 144
    nw::lyt::TextBox* mMessageText; // 148
    s16 mPriceBlue; // 14C
    s16 mPriceYellow; // 14E
    s16 mPricePurple; // 150
    s16 mShownPrice; // 152
    u8 mKindNum; // 154
    u8 mCursorPlaces; // 155
    bool mIsCanceled; // 156
    u8 unk157[0x1];
};
