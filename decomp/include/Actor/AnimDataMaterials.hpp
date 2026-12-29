#pragma once

#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/MaterialAnim.hpp"

class ActorModel;
class H3dAnimation;
class H3dMaterialStates;
class H3dModel;
class ModelData;
namespace sead { class Heap; }

// One animation of a ModelResource, bound to the model that it was used with last.
// 0x18 bytes, as far as is known
class AnimData
{
public:
    AnimData(); // 00133984
    bool bind(H3dModel* model, H3dMaterialStates* materials); // 00133510
    bool bind(ModelData* modelData); // 00133790
    bool bind(ActorModel* model); // 0013388C
    void init(sead::Heap* heap, ModelData* modelData, H3dAnimation* animation); // 00133600
    void markAnimatedMaterials(ActorModel* model); // 0051E940

    H3dAnimation* mAnimation; // 0
    ModelData* mModelData; // 4
    AnimBinding mBinding; // 8
    TextureBinding mTextures; // 10
};
