#pragma once

#include "Actor/AreaLoad.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class WarpBalloon;
namespace nw { namespace lyt { class Pane; } }

// A bird statue on the map of the lower screen that the player can warp to.
// 0x140 bytes
class WarpButton : public InOutWidget
{
public:
    enum State {
        cState_Wait = 0,
        cState_KeyOn = 1,
        cState_Decide = 2,
        cState_Selected = 3,
        cState_WarpDecide = 4,
        cState_Cancel = 5,
    };

    SEAD_RTTI_OVERRIDE(WarpButton, InOutWidget);
    WarpButton(); // 00461E18
    virtual void update(); // 00461C1C v0C
    virtual void startIn(); // 00461738 v14
    virtual void startWait(); // 004616E0 v24
    virtual void updateWait(); // 00461668 v28
    virtual void onHidden(); // 00461C84 v34
    void enterWait(); // 0046185C
    void executeWait(); // 00461CD8
    void enterKeyOn(); // 00461A0C
    void executeKeyOn(); // 00461640
    void enterDecide(); // 00461AFC
    void executeDecide(); // 00461834
    void enterSelected(); // 00461B6C
    void executeSelected(); // 004618B0
    void enterWarpDecide(); // 00461BB8
    void executeWarpDecide(); // 00461B40
    void enterCancel(); // 00461AA4
    void executeCancel(); // 0046175C

    LayoutAnim mAnim; // 38
    LayoutAnim mShineAnim; // 44
    StateMachine<WarpButton> mStateMachine; // 50
    sead::Vector2f mMapPosition; // 74
    sead::Vector2f mPosition; // 7C
    s32 mIndex; // 84
    StageLocation mLocation; // 88
    nw::lyt::Pane* mTouchPane; // 94
    bool mIsSelected; // 98
    bool mIsTouched; // 99
    bool mIsTouchCanceled; // 9A
    u8 unk9B[0x1];
    s32 mFrames; // 9C
    sead::FixedSafeString<64> mMessageFile; // A0
    sead::FixedSafeString<64> mMessageLabel; // EC
    WarpBalloon* mBalloon; // 138
    u8 mScroll; // 13C
    u8 unk13D[0x3];
};
