#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class MessageWriter;
class PauseButton;
class PauseWindow;
struct S_0058D8F0;
struct S_0058D8F0_0;
struct S_0058D9E0_F4;
struct S_C_006F1858_98;
struct S_C_006F1858_BC;
struct S_C_006F1858_C0;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_C_006F1858_98
{
    u8 unk0[0x4];
};

// 0xb0 bytes, as far as is known
struct S_C_006F1858_C0
{
    u8 unk0[0x20];
    LayoutAnim unk20; // 20
    u8 unk2C[0x84];
};

// 0xb0 bytes, as far as is known
struct S_C_006F1858_BC
{
    u8 unk0[0x20];
    LayoutAnim unk20; // 20
    u8 unk2C[0x84];
};

// 0x6c bytes, as far as is known
struct S_0058D8F0_0
{
    u8 unk0[0x68];
    s32 unk68; // 68
};

// 0x4 bytes, as far as is known
struct S_0058D8F0
{
    S_0058D8F0_0* unk0; // 0
};

// 0xf bytes, as far as is known
struct S_0058D9E0_F4
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};

// The pause screen: go on, or go back to the file select after a warning.
// 0xcc bytes
class PauseWindow : public LayoutWindow
{
public:
    enum State {
        cState_BtnIn = 0,
        cState_SelectCnt = 1,
        cState_SelectEnd = 2,
        cState_BtnOutEnd = 3,
        cState_BtnInEnd = 4,
        cState_SelectCancel = 5,
        cState_SelectOK = 6,
        cState_BtnOutCancel = 7,
        cState_End = 8,
    };

    SEAD_RTTI_OVERRIDE(PauseWindow, LayoutWindow);
    PauseWindow(); // 00442EAC
    virtual void update(); // 00442C8C v0C
    virtual void startIn(); // 00441BA8 v14
    virtual void updateWait(); // 00441B30 v28
    virtual void startOut(); // 00441CC8 v2C
    virtual void onHidden(); // 00442DCC v34
    void executeBtnIn(); // 00441B08
    void enterBtnIn(); // 00442154
    void enterSelectCnt(); // 00442A5C
    void executeSelectCnt(); // 004422E4
    void enterSelectEnd(); // 00442AE8
    void executeSelectEnd(); // 00442420
    void enterBtnOutEnd(); // 00442948
    void executeBtnOutEnd(); // 0044212C
    void enterBtnInEnd(); // 004425FC
    void executeBtnInEnd(); // 00441DFC
    void enterSelectCancel(); // 00442BFC
    void executeSelectCancel(); // 00442818
    void enterSelectOK(); // 0044278C
    void executeSelectOK(); // 00441E44
    void enterBtnOutCancel(); // 00442B74
    void executeBtnOutCancel(); // 004425B4
    void enterEnd(); // 00441DF8
    void executeEnd(); // 00442C88
    static bool canPause(); // 005740D8

    LayoutAnim mPauseAnim; // 74
    LayoutAnim mCautionAnim; // 80
    LayoutAnim mButtonAnim; // 8C
    StateMachine<PauseWindow> mStateMachine; // 98
    PauseButton* mButtons[2]; // BC
    nw::lyt::Pane* mCautionPane; // C4
    MessageWriter* mMessageWriter; // C8
};

extern sead::SafeString sPauseWindowFileName;
