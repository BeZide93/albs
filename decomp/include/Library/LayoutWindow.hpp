#pragma once

#include "Gfx/Color4u8.hpp"
#include "Layout/Material.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WindowKind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class ResWindow; } }
namespace nw { namespace lyt { class Window; } }
namespace nw { namespace lyt { class WindowFrame; } }

// A pane with a frame around its content, made from one, four or eight frame textures.
// 0xd8 bytes, as far as is known
class nw::lyt::Window : public nw::lyt::Pane
{
public:
    Window(nw::lyt::ResWindow* block, nw::lyt::ResWindow* overrideBlock, nw::lyt::BuildArgSet* args); // 00405138
    virtual s32 getRuntimeTypeInfo(); // 0056921C v08
    virtual void setVtxColorElement(s32 index, u8 value); // 00405120 v20
    virtual u8 getMaterialNum(); // 0056920C v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 005691D4 v28
    virtual nw::lyt::Material* findMaterialByName(const char* name, bool isRecursive); // 00405024 v30
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 0040500C v44

    s16 mInflation[4]; // A4
    u16 mFrameSize[4]; // AC
    sead::Color4u8 mVtxColors[4]; // B4
    nw::lyt::TexCoordAry mTexCoords; // C4
    WindowKind mKind; // CC
    u8 mFrameNum; // CD
    u8 mWindowFlags; // CE
    u8 unkCF[0x1];
    nw::lyt::WindowFrame* mFrames; // D0
    nw::lyt::Material* mContentMaterial; // D4
};
