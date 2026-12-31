#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ArrowIcon;
class MessageText;
class MessageWriter;
class SRCRecordCompleteWindow;
struct S_001787B4_0;
struct S_001787B4_44;
struct S_001787B4_4C;
struct S_00178B54_4;
struct S_00178B54_4_0;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_001787B4_4C
{
    MessageWriter* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001787B4_44
{
    u8 unk0[0x4];
};

// 0x64 bytes, as far as is known
struct S_00178B54_4_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x24 bytes, as far as is known
struct S_001787B4_0
{
    u8 unk0[0x14];
    MessageWriter* unk14; // 14
    u8 unk18[0x8];
    u8 unk20; // 20
    u8 unk21[0x3];
};

// 0x4 bytes, as far as is known
struct S_00178B54_4
{
    S_00178B54_4_0* unk0; // 0
};

// 0x8c bytes
class SRCRecordCompleteWindow : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SRCRecordCompleteWindow, LayoutWindow);
    SRCRecordCompleteWindow(); // 0047DA54
    virtual void startIn(); // 0047D994 v14
    virtual void startWait(); // 0047D970 v24
    virtual void updateWait(); // 0047D92C v28
    virtual void onHidden(); // 0047DA3C v34

    LayoutAnim mLoopAnim; // 74
    nw::lyt::Pane* unk80; // 80
    MessageText* mText; // 84
    ArrowIcon* mArrowIcon; // 88
};

extern sead::SafeString sSRCRecordCompleteWindowLayoutName;
