#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;
class ShadowLinkPanel;
class ShadowLinkSettingModel;
namespace nw { namespace lyt { class Pane; } }

// The lower window for setting up the own Shadow Link for StreetPass: what other players get to see of it.
// 0xb0 bytes
class SRCSettingBottom : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SRCSettingBottom, LayoutWindow);
    SRCSettingBottom(); // 0046F3BC
    virtual void update(); // 0046F310 v0C
    virtual void startIn(); // 0046EC74 v14
    virtual void startWait(); // 0046EBD0 v24
    virtual void startOut(); // 0046ECA4 v2C
    virtual void onHidden(); // 0046F3A4 v34
    virtual void leave(); // 004277AC v44
    void updateInfoVisible(); // 0046EEE0
    void showSetting(); // 0046F0D0
    static void setUpCamera(); // 0046ED18

    ShadowLinkSettingModel* mModel; // 74
    LayoutAnim mLoopAnim; // 78
    LayoutAnim mHeartOneLineAnim; // 84
    LayoutAnim mHeartTwoLinesAnim; // 90
    s32 mRankAnimNum; // 9C
    LayoutAnim* mRankAnims; // A0
    ShadowLinkPanel* mPanel; // A4
    nw::lyt::Pane* mPowerUpSwordPane; // A8
    GameTextBox* mNoInfoText; // AC
};
