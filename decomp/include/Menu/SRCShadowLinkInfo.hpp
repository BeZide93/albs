#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ShadowLinkPanel;

// The lower screen in front of a shadow Link: name, medals and reward.
// 0x8c bytes
class SRCShadowLinkInfo : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SRCShadowLinkInfo, LayoutWindow);
    SRCShadowLinkInfo(); // 0047ECD8
    virtual void startIn(); // 0047EC1C v14
    virtual void startWait(); // 0047EBFC v24
    virtual void onHidden(); // 0047ECC0 v34

    ShadowLinkPanel* mPanel; // 74
    LayoutAnim mLoopAnim; // 78
    s32 mLevelAnimNum; // 84
    LayoutAnim* mLevelAnims; // 88
};
