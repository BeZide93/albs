#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"
#include "Types.hpp"

void ShadowLinkWeapon::onPutAway()
{

}

void ShadowLinkWeapon::updateModel()
{

}

// Gives the model the same material colors as its owner has.
void ShadowLinkWeapon::copyColors(ActorModel* model)
{
    s32 b18[1];
    model->setGroundMaterial(mOwner->getModelGroundMaterial());
    model->setGroundKind(mOwner->getModelGroundKind());
    if (mOwner->isFrozen()) {
        setModelFrozen(model);
        return;
    }
    resetModelFrozen(model);
    s32 num = model->mMaterialStates->mNum;
    for (s32 i = 0; i < num; i++) {
        u8 sShadowLinkWeaponColor2 = sShadowLinkWeaponColor[2];
        u8 sShadowLinkWeaponColor3 = sShadowLinkWeaponColor[1];
        u8 sShadowLinkWeaponColor4 = sShadowLinkWeaponColor[0];
        field<u8>(b18, 0x0) = sShadowLinkWeaponColor[3];
        field<u8>(b18, 0x1) = sShadowLinkWeaponColor2;
        field<u8>(b18, 0x2) = sShadowLinkWeaponColor3;
        field<u8>(b18, 0x3) = sShadowLinkWeaponColor4;
        model->setConstantColor(i, 2, (u32*)b18);
    }
}

void ShadowLinkWeapon::copyVisibility(ActorModel* model)
{
    if (!mIsVisible) return;
    if (!mOwner->mLinkModel.mModel->mIsVisible) {
        model->setVisible(false);
        return;
    }
    model->setVisible(true);
}

void ShadowLinkWeapon::setModelLighting(ActorModel* model, s32 isOn)
{
    H3dMaterialStates* materialStates = model->mMaterialStates;
    s32 num = materialStates->mNum;
    for (s32 i = 0; i < num; i++) {
        s32 v = i * 0x11;
        s32 v2 = v * 5;
        H3dMaterialState* states = model->mMaterialStates->mStates;
        materialStates = (H3dMaterialStates*)((u8*)states + v2 * 4);
        if ((s32)((u8*)states + v2 * 4) != 0) {
            u16 v3 = field<u16>(materialStates, 0x0);
            field<u16>(materialStates, 0x0) = isOn == 0 ? v3 & ~0x400 : v3 | 0x400;
        }
    }
}

void ShadowLinkWeapon::update()
{

}

void ShadowLinkWeapon::onTakeOut()
{

}

void ShadowLinkWeapon::use(s16 action)
{

}

ShadowLinkWeapon::ShadowLinkWeapon(EnemyShadowLink* a1)
{
    mOwner = a1;
    unk8.mHeap = NULL;
    mLevel = 0;
    mIsVisible = true;
    unk8.create(false);
}

bool ShadowLinkWeapon::canUse()
{
    return true;
}
