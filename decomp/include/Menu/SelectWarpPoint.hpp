#pragma once

#include "Gfx/Viewport.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/WarpPointScroll.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class GameTextBox;
class SelectWarpPointArrow;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// The upper screen while a warp point is chosen: the name of the point, which scrolls to the next one.
// 0x284 bytes
class SelectWarpPoint : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_ScrollRight = 1,
        cState_ScrollLeft = 2,
        cState_TouchOut = 3,
        cState_TouchIn = 4,
        cState_Decide = 5,
    };

    SEAD_RTTI_OVERRIDE(SelectWarpPoint, LayoutWindow);
    SelectWarpPoint(); // 004530E4
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 00452CB4 v10
    virtual void startIn(); // 004520A8 v14
    virtual bool isInDone(); // 00452084 v18
    virtual void updateWait(); // 00451FF0 v28
    virtual void startOut(); // 00452124 v2C
    virtual void onHidden(); // 00452EEC v34
    void updateNameViewport(); // 00452194
    void enterWait(); // 00452308
    void executeWait(); // 00453098
    void enterScrollRight(); // 00452B20
    void executeScrollRight(); // 00452884
    void enterScrollLeft(); // 004529A0
    void executeScrollLeft(); // 0045235C
    void enterTouchOut(); // 00452920
    void executeTouchOut(); // 00452310
    void enterTouchIn(); // 00452744
    void executeTouchIn(); // 0045216C
    void enterDecide(); // 00452338
    void executeDecide(); // 00452120
    void showPoint(const sead::SafeString& file, const sead::SafeString& label, WarpPointScroll scroll); // 004523F8
    void clearPoint(); // 0045295C
    void decide(); // 00452CA0

    StateMachine<SelectWarpPoint> mStateMachine; // 74
    LayoutAnim mNameAnim; // 98
    LayoutAnim mDecideAnim; // A4
    GameTextBox* mLeftNameText; // B0
    GameTextBox* mRightNameText; // B4
    sead::WFixedSafeString<64> mPointName; // B8
    sead::WFixedSafeString<64> mPrevPointName; // 144
    nw::lyt::Pane* mAreaPane; // 1D0
    sead::WFixedSafeString<64> mNextPointName; // 1D4
    SelectWarpPointArrow* mLeftArrow; // 260
    SelectWarpPointArrow* mRightArrow; // 264
    sead::Viewport mNameViewport; // 268
    bool mIsClosingArrows; // 280
    u8 unk281[0x3];
};
