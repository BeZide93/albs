#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class InOutWidget;
class ItemButton;
class ItemDrag;
class ItemSlider;
struct S_C_006CEEA8_10C;
struct S_C_006CEEA8_1B4;
struct S_C_006CEEA8_1B4_0;
struct S_C_006CEEA8_1F4;
struct S_C_006CEEA8_1F8;
struct S_C_006CEEA8_1FC;
struct S_C_006CEEA8_1FC_0;
struct S_C_006CEEA8_20;
struct S_C_006CEEA8_200;
struct S_C_006CEEA8_204;
struct S_C_006CEEA8_208;
struct S_C_006CEEA8_314;
struct S_C_006CEEA8_F0;
namespace xlink { class UserInstanceELink; }

// 0x7c bytes, as far as is known
struct S_C_006CEEA8_208
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x11];
    StateMachine<ItemSlider> unk20; // 20
    u8 unk44[0x34];
    u8 unk78; // 78
    u8 unk79; // 79
    u8 unk7A[0x2];
};

// 0x4 bytes, as far as is known
struct S_C_006CEEA8_20
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CEEA8_1B4
{
    S_C_006CEEA8_1B4_0* unk0; // 0
};

// 0xf8 bytes, as far as is known
struct S_C_006CEEA8_1F4
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    s8 unkE4; // E4
    u8 unkE5[0x12];
    u8 unkF7; // F7
};

// 0xf8 bytes, as far as is known
struct S_C_006CEEA8_1F8
{
    u8 unk0[0x38];
    StateMachine<ItemButton> unk38; // 38
    u8 unk5C[0x4];
    ItemIcon unk60; // 60
    u8 unkB0[0x34];
    s8 unkE4; // E4
    u8 unkE5[0x12];
    u8 unkF7; // F7
};

// 0x24 bytes, as far as is known
struct S_C_006CEEA8_314
{
    u8 unk0[0x20];
    xlink::UserInstanceELink* unk20; // 20
};

// 0x44 bytes, as far as is known
struct S_C_006CEEA8_200
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
};

// 0x44 bytes, as far as is known
struct S_C_006CEEA8_204
{
    u8 unk0[0x20];
    StateMachine<ItemDrag> unk20; // 20
};

// 0x10 bytes, as far as is known
struct S_C_006CEEA8_1FC
{
    S_C_006CEEA8_1FC_0* unk0; // 0
    u8 unk4[0x9];
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF[0x1];
};

// 0x40 bytes, as far as is known
struct S_C_006CEEA8_1FC_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_C_006CEEA8_F0
{
    u8 unk0[0x4];
};

// 0x6d bytes, as far as is known
struct S_C_006CEEA8_1B4_0
{
    u8 unk0[0x6c];
    u8 unk6C; // 6C
};

// 0x8 bytes, as far as is known
struct S_C_006CEEA8_10C
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A widget whose layout has an animation for appearing and one for disappearing.
// 0x38 bytes
class InOutWidget : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(InOutWidget, LayoutWidget);
    InOutWidget(); // 001B6E04
    virtual void startIn(); // 001B6C04 v14
    virtual bool isInDone(); // 001B6AFC v18
    virtual void startInCancel(); // 00167244 v1C
    virtual bool isInCancelDone(); // 001B6D50 v20
    virtual void startOut(); // 001B6D40 v2C
    virtual bool isOutDone(); // 001B6CE4 v30
    virtual void onHidden(); // 001B6DE0 v34
    bool skipIn(); // 001B6A48
    void func_00477784(); // 00477784
    void func_004777AC(); // 004777AC
    void func_00477E94(); // 00477E94
    void func_00477ED0(); // 00477ED0
    void func_00477EEC(); // 00477EEC
    void func_00477EF0(); // 00477EF0
    void func_00477FAC(); // 00477FAC
    void func_0047802C(); // 0047802C
    void func_004781B0(s32 a1); // 004781B0
    void func_004781D0(); // 004781D0
    void func_004788A0(); // 004788A0
    void func_004788C8(); // 004788C8
    void func_004788CC(); // 004788CC
    void func_004788FC(); // 004788FC
    void func_004797BC(); // 004797BC
    void func_00479C40(); // 00479C40
    void func_00479C44(); // 00479C44
    void func_00479E24(); // 00479E24
    void func_00479EDC(); // 00479EDC
    void func_00479F9C(); // 00479F9C
    void func_0047A08C(); // 0047A08C
    void func_0047A090(); // 0047A090
    void func_0047A4FC(); // 0047A4FC
    void func_0047B4BC(); // 0047B4BC
    void func_0047B5B0(); // 0047B5B0
    void func_0047BDD0(); // 0047BDD0
    void func_0047BF18(); // 0047BF18
    void func_0047BF1C(); // 0047BF1C
    void func_0047BF90(); // 0047BF90
    s32 requestIn(); // 001B6C2C
    bool skipOut(); // 001B6B38
    void requestClose(); // 0012C790

    u16 mInMode; // 20
    s16 mInAnim; // 22
    f32 mInFrame; // 24
    AnimLayout* mInLayout; // 28
    u16 mOutMode; // 2C
    s16 mOutAnim; // 2E
    f32 mOutFrame; // 30
    AnimLayout* mOutLayout; // 34
};
