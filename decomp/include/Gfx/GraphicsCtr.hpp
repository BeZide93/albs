#pragma once

#include "Gfx/Graphics.hpp"
#include "Gfx/LightMgr.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Library/Gfx/Scissor.hpp"
#include "Library/Gfx/Viewport.hpp"
#include "Library/GxDisplay.hpp"
#include "Types.hpp"

struct S_0048AD94;
namespace sead { class GraphicsCtr; }

// 0xfd4 bytes, as far as is known
struct S_0048AD94
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    LightMgr unk28; // 28
};

// Nintendo's sead::GraphicsCtr: writes the settings for drawing into the command list.
// 0x100 bytes
class sead::GraphicsCtr : public sead::Graphics
{
public:
    GraphicsCtr(); // 0048B040
    ~GraphicsCtr(); // 0049F410
    virtual void initializeImpl(); // 0048AD04 v08
    virtual void setViewportImpl(f32 x, f32 y, f32 width, f32 height); // 0048AD94 v0C
    virtual void setScissorImpl(f32 x, f32 y, f32 width, f32 height); // 0048AD08 v10
    virtual void setDepthTestEnableImpl(bool isEnabled); // 0048AF10 v14
    virtual void setDepthWriteEnableImpl(bool isEnabled); // 0048AFA8 v18
    virtual void setBlendEnableImpl(bool isEnabled); // 0048AE70 v28
    virtual void vf44(); // 0048AEB4 v44
    virtual void vf48(); // 0048AF0C v48
    virtual void waitForVBlankImpl(); // 0048AE64 v4C
    virtual void setColorMaskImpl(bool r, bool g, bool b, bool a); // 0048ADE4 v50
    virtual void setStencilTestEnableImpl(bool isEnabled); // 0048AFEC v60
    virtual void setStencilTestFuncImpl(u8 function, s32 reference, u32 mask); // 0048AF54 v64
    virtual void setStencilTestOpImpl(u8 failOperation, u8 depthFailOperation, u8 passOperation); // 0048AEB8 v68
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C

    u8 unk38[0x1c];
    nn::gr::RenderState mRenderState; // 54
    nn::gr::Viewport mViewport; // D4
    nn::gr::Scissor mScissor; // E4
};

void waitForVBlank(GxDisplay display); // 0060188C
