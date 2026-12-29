#pragma once

#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyBase;

// One of the two masks of EnemyJewelRock: an EnemyJointModel on the nose joint.
// 0x34 bytes, as far as is known
class EnemyJewelRockMask : public EnemyJointModel
{
public:
    EnemyJewelRockMask(EnemyBase* owner, const sead::SafeString& modelName, sead::SafeString* materialAnimNames, s32 materialAnimNum) : EnemyJointModel(owner, "nose", 0, modelName, NULL, 0, materialAnimNames, materialAnimNum, 2) { if (mMaterialAnimator != NULL) mMaterialAnimator->mTracks->mSpeed = 0.0f; }
    ~EnemyJewelRockMask(); // 003AB15C

};
