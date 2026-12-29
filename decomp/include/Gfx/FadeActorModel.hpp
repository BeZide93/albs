#pragma once

#include "Actor/ActorModel.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Drawable;
class FadeActorModel;
class H3dMaterialStates;
class H3dMesh;
class H3dSkeletonState;
class ModelCreateArg;
class ModelData;
struct S_C_006DBB44_178;
struct S_C_006DBB44_180;
struct S_C_006DBB44_184;

// 0x4 bytes, as far as is known
struct S_C_006DBB44_180
{
    Drawable* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006DBB44_178
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DBB44_184
{
    Drawable* unk0; // 0
};

// A model that can fade as a whole: while its alpha is below 1, each mesh is drawn twice, first into the depth buffer only and then blended.
// 0x190 bytes
class FadeActorModel : public ActorModel
{
public:
    SEAD_RTTI_OVERRIDE(FadeActorModel, ActorModel);
    FadeActorModel(); // 002C4098
    ~FadeActorModel(); // 002C40D4
    virtual void setPriority(u8 priority); // 002C3DA4 v10
    virtual Drawable* createDrawable(H3dMesh* mesh); // 002C3D9C v14
    virtual void setDrawAlpha(s32 priorityOffset, f32 alpha); // 002C3EB4 v18
    virtual ActorModel* initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg); // 002C3B70 v1C

    sead::PtrArrayImpl mDepthDrawables; // 178
    sead::PtrArrayImpl mBlendDrawables; // 184
};
