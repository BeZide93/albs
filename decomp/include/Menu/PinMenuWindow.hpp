#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class TouchArea;
namespace nw { namespace lyt { class Pane; } }

// The balloon at a pin on the map: take the pin away or give it another color.
// 0x108 bytes
class PinMenuWindow : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(PinMenuWindow, LayoutWindow);
    PinMenuWindow(); // 00472090
    virtual void startIn(); // 00471F24 v14
    virtual void startWait(); // 00471EFC v24
    virtual void updateWait(); // 00471948 v28
    virtual void startOut(); // 00471FE0 v2C
    virtual bool isOutDone(); // 00471FB8 v30
    virtual void onHidden(); // 0047202C v34
    void setPin(sead::Vector2f* position, PinColor color); // 00471760

    LayoutAnim mDeleteAnim; // 74
    LayoutAnim mRedAnim; // 80
    LayoutAnim mBlueAnim; // 8C
    LayoutAnim mYellowAnim; // 98
    LayoutAnim mRedCheckOutAnim; // A4
    LayoutAnim mBlueCheckOutAnim; // B0
    LayoutAnim mYellowCheckOutAnim; // BC
    LayoutAnim mDecideAnim; // C8
    LayoutAnim mBalloonAnim; // D4
    sead::Vector2f mPosition; // E0
    PinColor mColor; // E8
    bool mIsPinLow; // E9
    u8 mChoices; // EA
    u8 unkEB[0x1];
    nw::lyt::Pane* mDeletePane; // EC
    nw::lyt::Pane* mRedPane; // F0
    nw::lyt::Pane* mBluePane; // F4
    nw::lyt::Pane* mYellowPane; // F8
    TouchArea* mRedTouchArea; // FC
    TouchArea* mBlueTouchArea; // 100
    TouchArea* mYellowTouchArea; // 104
};
