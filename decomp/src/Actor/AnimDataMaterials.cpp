#include "Actor/AnimDataMaterials.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Gfx/H3dCurve.hpp"

void AnimData::markAnimatedMaterials(ActorModel* model)
{
    H3dAnimation* animation = mAnimation;
    if (animation->mType != cH3dAnimType_Material) return;
    ::markAnimatedMaterials(animation, model->mMaterialStates, &mBinding);
}
