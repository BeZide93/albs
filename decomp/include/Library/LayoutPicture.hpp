#pragma once

#include "Gfx/Color4u8.hpp"
#include "Layout/Material.hpp"
#include "Library/LayoutPane.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class ResPicture; } }

// A pane that shows one picture.
// 0xc0 bytes, as far as is known
class nw::lyt::Picture : public nw::lyt::Pane
{
public:
    Picture(nw::lyt::ResPicture* block, nw::lyt::ResPicture* overrideBlock, nw::lyt::BuildArgSet* args); // 004054E4
    virtual s32 getRuntimeTypeInfo(); // 00569248 v08
    virtual void setVtxColorElement(s32 index, u8 value); // 004054CC v20
    virtual u8 getMaterialNum(); // 00569238 v24
    virtual nw::lyt::Material* getMaterial(s32 index); // 00569228 v28
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 004054B4 v44

    nw::lyt::Material* mMaterial; // A4
    sead::Color4u8 mVtxColors[4]; // A8
    nw::lyt::TexCoordAry mTexCoords; // B8
};
