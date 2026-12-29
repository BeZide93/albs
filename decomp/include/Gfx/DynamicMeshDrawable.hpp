#pragma once

#include "Gfx/MeshDrawable.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class DynamicMeshModel;
class H3dMesh;

// Draws a model whose triangles are made anew each frame.
// 0xb0 bytes, as far as is known
class DynamicMeshDrawable : public MeshDrawable
{
public:
    DynamicMeshDrawable(ActorModel* model, H3dMesh* mesh) : MeshDrawable(model, mesh) {}
    SEAD_RTTI_OVERRIDE(DynamicMeshDrawable, MeshDrawable);
    virtual bool draw(s32 pass, CommandWriter* writer); // 00171510 v08

    DynamicMeshModel* mOwner; // AC
};
