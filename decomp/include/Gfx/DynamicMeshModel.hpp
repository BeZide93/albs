#pragma once

#include "Actor/ActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Drawable;
class DynamicMesh;
class H3dMaterialStates;
class H3dMesh;
class H3dSkeletonState;
class ModelCreateArg;
class ModelData;

// A model whose triangles, at most 90, are made anew each frame, such as a painting on a wall; what it is drawn with comes from the model file.
// 0x220 bytes
class DynamicMeshModel : public ActorModel
{
public:
    SEAD_RTTI_OVERRIDE(DynamicMeshModel, ActorModel);
    DynamicMeshModel(); // 002C1754
    ~DynamicMeshModel(); // 004D0A5C
    virtual Drawable* createDrawable(H3dMesh* mesh); // 002C1490 v14
    virtual ActorModel* initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg); // 002C1294 v1C
    DynamicMesh* swapBuffers(); // 002C1658

    DynamicMesh* mMesh; // 178
    DynamicMeshBuffer mBuffers[2]; // 17C
    s32 mCurrentBuffer; // 1CC
    s32 mIndexNum; // 1D0
    u16* mIndices; // 1D4
    nn::gr::IndexStream mIndexStream; // 1D8
    u32* mBoolUniforms; // 1E4
    u32* mTextureAddress; // 1E8
    u32* mTextureSize; // 1EC
    sead::Matrix34f mMeshMatrix; // 1F0
};
