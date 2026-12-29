#include "Actor/Player/PlayerApple.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void PlayerApple::loadModel()
{
    ModelCreateArg arg((ModelData*)sPlayerObjectMgr->mModelResources->mModels[(mIsRed ? 0x1C : 0x1D)]);
    arg.mModelKind = 1;
    arg.mFlags |= 1;
    mModel = createActorModel(&arg);
    saveColors();
}

void PlayerApple::calc(PlayerObject* player)
{
    f32 scale = 0.8f;
    if (!mModel->mIsVisible) {
        mFrames = 0;
        mScale.mValue = scale;
        mScale.mVelocity = 0.0f;
    } else {
        s32 frames = mFrames;
        f32 targetScale = scale;
        if (frames >= 0x32) {
            targetScale = 0.0f;
        } else if (frames >= 0x14) {
            targetScale = 0.56f;
        }
        mFrames = frames + 1;
        mScale.update(targetScale, 0.1f, scale);
        scale = mScale.mValue;
        if (scale < 0.01f) scale = 0.01f;
    }
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    sead::Matrix34f* handMatrix = player->mModel->getLeftHandMatrix();
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    copyMatrix(&model2->mMatrix, handMatrix);
    mModel->updateMatrix();
}
