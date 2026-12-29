#pragma once

#include "Actor/Map/MapSlitMeshArray.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class MapSlit;
class MapSlitPosition;
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Drawer; } }

// The cracks between the two worlds that the field map shows, as two meshes that pulse in rainbow colors: a small and a large picture, and while the map zooms one fades into the other.
// 0x2a28 bytes
class MapSlits : public Widget
{
public:
    MapSlits(); // 002C0FA4
    virtual void updateLayout(); // 002C0938 v08
    virtual void update(); // 002C0FA0 v0C
    virtual void draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo); // 002C0E38 v10
    void writeCommands(u32** writer); // 0054391C
    void clear(); // 002C0AEC
    void setSmallAlpha(f32 alpha); // 002C0AB4
    void add(MapSlitPosition* position, s32 isLarge); // 002C0CF4
    void updateMeshes(); // 002C0B34
    void initialize(); // 002C02C4

    MapSlitMeshArray mMeshes[2]; // 1C
    sead::ListNode mSlits; // 44
    s32 mSlitNum; // 4C
    MapSlit* mFreeSlits; // 50
    MapSlit* mSlitBufferStart; // 54
    s32 mSlitMax; // 58
    u8 mSlitBuffer[9744]; // 5C
    nn::gr::BindSymbol* mWorldMatrixSymbol; // 266C
    nn::gr::RenderState mRenderState; // 2670
    nn::gr::Combiner mCombiner; // 26F0
    nn::gr::BindSymbol mColorSymbol; // 2784
    nn::gr::TextureUnit mTextureUnits[2]; // 278C
    sead::Color4f mColors[2]; // 28DC
    sead::LookAtCamera mCamera; // 28FC
    sead::OrthoProjection mProjection; // 2954
    f32 mPhase; // 2A00
    f32 mSmallAlpha; // 2A04
    s32 mBufferIndex; // 2A08
    u8 unk2A0C[0x1c];
};
