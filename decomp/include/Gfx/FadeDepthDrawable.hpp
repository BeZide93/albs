#pragma once

#include "Gfx/MeshDrawable.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class FadeBlendDrawable;
class H3dMesh;

// Draws a mesh as usual while the model is opaque, and only its depth while it fades.
// 0xb8 bytes
class FadeDepthDrawable : public MeshDrawable
{
public:
    SEAD_RTTI_OVERRIDE(FadeDepthDrawable, MeshDrawable);
    FadeDepthDrawable(ActorModel* model, H3dMesh* mesh); // 00330D98
    virtual bool draw(s32 pass, CommandWriter* writer); // 00330B40 v08
    virtual bool isDrawnIn(s32 pass); // 00550954 v10
    virtual void postUpdate(); // 00330D80 v14

    FadeBlendDrawable* mBlendDrawable; // AC
    bool mIsDepthWriteOff; // B0
    bool mIsAlphaTestOn; // B1
    u8 unkB2[0x6];
};
