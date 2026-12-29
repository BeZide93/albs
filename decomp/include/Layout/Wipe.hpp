#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }

// Black picture with a hole that closes and opens again; the hole can be where the player is.
// 0x98 bytes
class Wipe : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(Wipe, LayoutWindow);
    Wipe(); // 00462CB0
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 00462B00 v10
    virtual void startIn(); // 004626DC v14
    virtual bool isInDone(); // 00462590 v18
    virtual void startWait(); // 004626B4 v24
    virtual void updateWait(); // 00462548 v28
    virtual void startOut(); // 004628B0 v2C
    virtual bool isOutDone(); // 00462800 v30
    void resetCenter(); // 00462760
    void updateCenter(); // 00462924
    void open(); // 00462A34
    void close(); // 00462AA0
    void start(bool followsPlayer, bool usesPlayerPosition, f32 inFrames, f32 waitFrames, f32 outFrames); // 00462C50

    sead::Vector3f mCenter; // 74
    bool mHasCenter; // 80
    bool mFollowsPlayer; // 81
    bool mUsesPlayerPosition; // 82
    u8 unk83[0x1];
    f32 mInFrames; // 84
    f32 mWaitFrames; // 88
    f32 mOutFrames; // 8C
    s32 mFrames; // 90
    nw::lyt::Pane* mPicturePane; // 94
};
