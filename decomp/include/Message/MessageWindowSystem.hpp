#pragma once

#include "Menu/LayoutAnim.hpp"
#include "Message/SaveIconState.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class MessageWindowSystem;
struct S_C_006F3090_15C;
struct S_C_006F3090_15C_C;

// 0x10 bytes, as far as is known
struct S_C_006F3090_15C
{
    u8 unk0[0x8];
    s32 unk8; // 8
    S_C_006F3090_15C_C* unkC; // C
};

// 0x38 bytes, as far as is known
struct S_C_006F3090_15C_C
{
    u8 unk0[0x14];
    f32 unk14; // 14
    u8 unk18[0x4];
    f32 unk1C; // 1C
    f32 unk20; // 20
    u8 unk24[0x4];
    u8 unk28; // 28
    u8 unk29[0xf];
};

// Message window for what the system says; it can show that the game is being saved.
// 0x164 bytes
class MessageWindowSystem : public TalkWindow
{
public:
    SEAD_RTTI_OVERRIDE(MessageWindowSystem, TalkWindow);
    MessageWindowSystem(); // 0047353C
    virtual void startIn(); // 00473468 v14
    virtual void updateWait(); // 00473148 v28
    virtual void startSaveIcon(u8 loopNum); // 004734C4 v60
    virtual void endSaveIcon(); // 00473518 v64
    virtual bool isSaveIconShown(); // 00579328 v68

    LayoutAnim mSaveIconAnim; // 154
    SaveIconState mSaveIconState; // 160
    u8 mSaveIconLoopNum; // 161
    u8 unk162[0x2];
};
