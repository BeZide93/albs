#include "Actor/Player/PlayerPart.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void func_003E6760();

void PlayerPart::setColor(s32 kind, void* color)
{
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; num > i; i++) {
        mModel->setConstantColor(i, kind, (u32*)color);
    }
}

void PlayerPart::saveColors()
{
    u32* constantColor = mModel->getConstantColor(0, 0);
    mSavedColors[0] = *constantColor;
    u32* constantColor3 = mModel->getConstantColor(0, 1);
    mSavedColors[1] = *constantColor3;
    u32* constantColor5 = mModel->getConstantColor(0, 2);
    mSavedColors[2] = *constantColor5;
}

void PlayerPart::restoreColor(s32 kind)
{
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; i < num; i++) {
        mModel->setConstantColor(i, kind, &mSavedColors[kind]);
    }
}

void PlayerPart::loadModel()
{

}

void PlayerPart::calc(PlayerObject* player)
{

}

void PlayerPart::clearModel()
{
    mModel = NULL;
}

void PlayerPart::setModelScale(sead::Vector3f* scale)
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale.x = scale->x;
    model->mScale.y = scale->y;
    model->mScale.z = scale->z;
}

PlayerPart::PlayerPart(PlayerItems* items)
{
    mItems = items;
    mModel = NULL;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mSavedColors, (void*)&func_003E6760, 4, 3);
    mIsShown = false;
}
