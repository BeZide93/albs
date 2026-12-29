#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageInfo;
class MessageWriter;
class ShadowLinkPanel;
namespace nw { namespace lyt { class Pane; } }

// The lower screen while the player fights a shadow Link: what the opponent has, and the player's own items and rupees.
// 0xb8 bytes
class SRCMainSystemBase : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SRCMainSystemBase, LayoutWindow);
    SRCMainSystemBase(); // 004647C8
    virtual void startIn(); // 00464398 v14
    virtual void updateWait(); // 0046420C v28
    virtual void startOut(); // 0046448C v2C
    virtual void onHidden(); // 004647B0 v34
    void showOpponent(); // 004644D4

    ShadowLinkPanel* mPanel; // 74
    MessageWriter* mMessageWriter; // 78
    MessageInfo* mRupeeMessage; // 7C
    GameTextBox* mRupeeText; // 80
    nw::lyt::Pane* mPowerUpSwordPane; // 84
    LayoutAnim mLoopAnim; // 88
    LayoutAnim mHeartOneLineAnim; // 94
    LayoutAnim mHeartTwoLinesAnim; // A0
    s32 mLevelAnimNum; // AC
    LayoutAnim* mLevelAnims; // B0
    s32 mShownRupeeNum; // B4
};
