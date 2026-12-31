#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class LayoutWidget;
class LayoutWindow;
struct S_004B96F0;
class TouchArea;
class Widget;
class WindowCursor;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// 0x11c bytes, as far as is known
struct S_004B96F0
{
    u8 unk0[0x48];
    sead::ListImpl unk48; // 48
    u8 unk54[0xc8];
};

// Widget that stands for itself on the screen: holds other widgets and touch areas, takes the input, is in the list of what is drawn.
// 0x74 bytes
class LayoutWindow : public InOutWidget, public sead::IDisposer
{
public:
    SEAD_RTTI_OVERRIDE(LayoutWindow, InOutWidget);
    LayoutWindow(u8 padIndex); // 004B9A10
    virtual void updateLayout(); // 004B9288 v08
    virtual void update(); // 004B99AC v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 004B98C8 v10
    virtual ~LayoutWindow(); // 004B9AA0 v3C
    virtual void leave(); // 004B98B0 v44
    virtual void resetTouchAreas(); // 004B9704 v48
    void addWidget(Widget* widget); // 004B948C
    void removeWidget(LayoutWidget* widget); // 004B9528
    void takeInput(); // 004B9620
    void giveUpInput(); // 004B964C
    void addTouchArea(TouchArea* area); // 004B9660
    void removeTouchArea(TouchArea* area); // 004B96A0
    void addToDrawList(s32 layer); // 004B9958
    void removeFromDrawList(); // 004B9998
    void sortTouchAreas(); // 004B96F0
    void sortWidgets(); // 004B989C
    void createCursor(u8 columnNum, u8 rowNum, u16 column, u16 row); // 004B95B8

    sead::ListImpl mWidgets; // 48
    s32 mWidgetsOffset; // 54
    sead::ListImpl mTouchAreas; // 58
    s32 mTouchAreasOffset; // 64
    s32 mDrawLayer; // 68
    WindowCursor* mCursor; // 6C
    u8 mPadIndex; // 70
    bool mTakesFocus; // 71
    u8 unk72[0x2];
};
