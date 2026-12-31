#pragma once

#include "Layout/WidgetTypes.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutAnim;
class MessageInfo;
class MessageWriter;
class SRCResultGauge;
struct S_00392850;
struct S_00392850_24;
struct S_C_006E7160_24;
struct S_C_006E7160_34;
struct S_C_006E7160_34_0;
namespace nw { namespace lyt { class Pane; } }

// 0x8 bytes, as far as is known
struct S_C_006E7160_24
{
    s32 unk0; // 0
    LayoutAnim* unk4; // 4
};

// 0x64 bytes, as far as is known
struct S_C_006E7160_34_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x8 bytes, as far as is known
struct S_00392850_24
{
    u8 unk0[0x4];
    LayoutAnim* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_C_006E7160_34
{
    S_C_006E7160_34_0* unk0; // 0
};

// 0x44 bytes, as far as is known
struct S_00392850
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    u8 unk20[0x4];
    S_00392850_24* unk24; // 24
    u8 unk28[0x18];
    s32 unk40; // 40
};

// A gauge on SRCResultTimeUp that counts up to the damage somebody has taken.
// 0x44 bytes
class SRCResultGauge : public Widget
{
public:
    SEAD_RTTI_OVERRIDE(SRCResultGauge, Widget);
    SRCResultGauge(); // 00392940
    virtual void startIn(); // 00392778 v14
    virtual void updateWait(); // 00392578 v28
    void setUp(AnimLayout* layout, sead::PtrArrayImpl* anims, nw::lyt::Pane* textPane, MessageWriter* writer); // 00392480
    void start(u32 value); // 00392850
    bool isDone(); // 0055BF20

    sead::PtrArrayImpl mAnims; // 1C
    LayoutAnim* mAnimBuffer[2]; // 28
    MessageWriter* mMessageWriter; // 30
    nw::lyt::Pane* mTextPane; // 34
    MessageInfo* mMessageInfo; // 38
    f32 mValue; // 3C
    u32 mTargetValue; // 40
};

extern f32 sSRCResultGaugeSpeed;
