#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class LayoutWindow;
struct S_C_006C62EC_0;
class TouchArea;
class Widget;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// 0xa4 bytes, as far as is known
struct S_C_006C62EC_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x4];
    s32 unk34; // 34
    s32 unk38; // 38
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    u8 unk68[0x4];
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    s32 unk7C; // 7C
    s32 unk80; // 80
    s32 unk84; // 84
    s32 unk88; // 88
    s32 unk8C; // 8C
    u8 unk90[0x8];
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
};

// A part of a menu on the screen that appears, waits and disappears.
// 0x1c bytes, as far as is known
class Widget
{
public:
    SEAD_RTTI_BASE(Widget);
    Widget(); // 0012C9C4
    virtual void updateLayout(); // 0012C6A0 v08
    virtual void update(); // 0012C85C v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 0012C7F4 v10
    virtual void startIn(); // 0012C6B4 v14
    virtual bool isInDone(); // 0012C6A8 v18
    virtual void startInCancel(); // 0012C7F0 v1C
    virtual bool isInCancelDone(); // 0012C7E8 v20
    virtual void startWait(); // 0012C6B0 v24
    virtual void updateWait(); // 0012C6A4 v28
    virtual void startOut(); // 0012C6C0 v2C
    virtual bool isOutDone(); // 0012C6B8 v30
    virtual void onHidden(); // 0012C9C0 v34
    bool isActive(); // 0051E300
    void setTouchButtons(s32 buttons); // 00254ECC

    s32 unk4; // 4
    s32 unk8; // 8
    s8 mPrevState; // C
    s8 mState; // D
    s8 mNextState; // E
    u8 mPriority; // F
    LayoutWindow* mWindow; // 10
    TouchArea* mTouchArea; // 14
    s32 mFlags; // 18
};
