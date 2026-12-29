#pragma once

#include "Layout/WidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCRecordPanel.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
class MessageInfo;
class MessageWriter;
namespace nw { namespace lyt { class Pane; } }

// The list of the 50 StreetPass medals (SRC, surechigai): six panels that scroll, and how many there are.
// 0x3a4 bytes
class SRCRecordList : public Widget
{
public:
    SEAD_RTTI_OVERRIDE(SRCRecordList, Widget);
    SRCRecordList(AnimLayout* countLayout, AnimLayout* listLayout, LayoutWindow* window); // 003A0D7C
    virtual void startIn(); // 003A0908 v14
    virtual void startWait(); // 003A08BC v24
    virtual void updateWait(); // 003A0718 v28
    virtual void onHidden(); // 003A0D60 v34
    void updatePanels(); // 003A0C04
    void scrollTo(s32 medal); // 003A06F0
    void countUp(); // 003A0960
    void finishScroll(); // 003A09BC
    void turnMedal(s32 medal); // 003A0B1C
    void setMedals(u32* medals); // 003A0BBC
    void showMedalNum(s32 num); // 003A0C98
    bool isTurnDone(); // 0055D680
    void scrollUp(); // 003A0A00
    void scrollDown(); // 003A0A94
    void reset(); // 003A0D68

    AnimLayout* mCountLayout; // 1C
    AnimLayout* mListLayout; // 20
    LayoutAnim mCompleteAnim; // 24
    LayoutAnim mScrollAnim; // 30
    LayoutAnim mCountAnim; // 3C
    MessageWriter* mMessageWriter; // 48
    nw::lyt::Pane* mCountText; // 4C
    MessageInfo* mCountMessage; // 50
    SRCRecordPanel mPanels[6]; // 54
    SRCRecordPanel* mTurnedPanel; // 384
    u32 mMedals[2]; // 388
    s32 mMedalNum; // 390
    s32 mFirstMedal; // 394
    s32 mTargetFirstMedal; // 398
    s32 mFrame; // 39C
    f32 mScrollRate; // 3A0
};
