#pragma once

#include "Gfx/H3dCurveEvaluate.hpp"
#include "Raw.hpp"
#include "Scene/CaptureFader.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
class CapFaderUraOmote;
class FaderDrawInfo;
struct S_003BC0AC;
struct S_003BC0AC_;
struct S_C_006E9E38_0;
struct S_C_006E9E38_1EC;
struct S_C_006E9E38_1F4;
struct S_C_006E9E38_1F4_50;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// 0x168 bytes, as far as is known
struct S_C_006E9E38_1F4
{
    u8 unk0[0x50];
    S_C_006E9E38_1F4_50* unk50; // 50
    u8 unk54[0x20];
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    u8 unk80[0xc];
    s32 unk8C; // 8C
    u8 unk90[0xc];
    s32 unk9C; // 9C
    u8 unkA0[0xc];
    s32 unkAC; // AC
    u8 unkB0[0xb4];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_C_006E9E38_1F4_50
{
    s32 unk0; // 0
};

// 0x68 bytes, as far as is known
struct S_C_006E9E38_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x14 bytes, as far as is known
struct S_003BC0AC
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_003BC0AC_
{
    s32 unk0; // 0
};

// 0x51 bytes, as far as is known
struct S_C_006E9E38_1EC
{
    u8 unk0[0x50];
    u8 unk50; // 50
};

// The change between the two worlds through a crack: the captured picture slides away and the new one slides in.
// 0x210 bytes, as far as is known
class CapFaderUraOmote : public CaptureFader
{
public:
    CapFaderUraOmote(sead::TaskConstructArg* arg, const sead::SafeString& name); // 003BC2F0
    ~CapFaderUraOmote(); // 003BC3C8
    virtual void updateFade(); // 003BC2A8 v58
    virtual void onFadeChange(s32* change); // 003BBBD4 v5C
    virtual void startFade(); // 003BC09C v68
    virtual void drawFade(FaderDrawInfo* info); // 003BC218 v6C
    virtual void loadResources(sead::Heap* heap); // 003BB774 v74
    virtual void convertCapture(); // 003BB770 v78
    virtual void updateCapture(); // 003BBADC v7C
    virtual void onCaptureFadeChange(s32* change); // 003BC0AC v80
    void loadModel(const sead::SafeString& name, sead::Heap* heap); // 003BBC74
    void drawModel(s32 eye); // 003BB8EC

    ActorModel* mModel; // 1F4
    Animator* mAnimator; // 1F8
    s32 unk1FC; // 1FC
    CommandBlock mTextureCommands[2]; // 200
};
