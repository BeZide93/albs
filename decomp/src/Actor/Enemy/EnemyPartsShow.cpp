#include "Actor/Enemy/EnemyPartsShow.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyFunguin.hpp"
#include "Actor/Enemy/EnemyPart.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Gfx/Shadow.hpp"
#include "Types.hpp"

void EnemyParts::showModels(bool isShown)
{
    for (s32 i = 0; mModelNum > (u32)i; i++) {
        EnemyPart* enemyPart = &mModels[i];
        if ((enemyPart->mFlags & 1) != 0) enemyPart->mModel->setVisible(isShown);
    }
}

void EnemyFunguin::exitHide(s32 next)
{
    mEnemyFlags |= 1;
    mParts.showModels(true);
    mEnemyFlags |= 2;
    mParts.showShadows(true);
}

void EnemyParts::showShadows(bool isShown)
{
    for (s32 i = 0; mShadowNum > (u32)i; i++) {
        mShadows[i]->setVisible(isShown);
    }
}
