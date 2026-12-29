#pragma once

#include "Gfx/MeshDrawable.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class FadeDepthDrawable;
class H3dMesh;

// A mesh of a model that fades: this part draws the colors, FadeDepthDrawable the depth before it.
// 0xb8 bytes, as far as is known
class FadeBlendDrawable : public MeshDrawable
{
public:
    FadeBlendDrawable(ActorModel* model, H3dMesh* mesh) : MeshDrawable(model, mesh) {}
    SEAD_RTTI_OVERRIDE(FadeBlendDrawable, MeshDrawable);
    virtual bool draw(s32 pass, CommandWriter* writer); // 003308E0 v08
    virtual bool isDrawnIn(s32 pass); // 005507F0 v10

    FadeDepthDrawable* mDepthDrawable; // AC
    bool mIsDepthWriteOff; // B0
    bool mIsAlphaTestOn; // B1
    u8 unkB2[0x6];
};
