#pragma once

#include "Actor/Enemy/EnemySubModel.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyBase;

// A further model of an enemy that follows one of its joints.
// 0x34 bytes
class EnemyJointModel : public EnemySubModel
{
public:
    EnemyJointModel(EnemyBase* owner, const sead::SafeString& jointName, s32 resourceIndex, const sead::SafeString& modelName, sead::SafeString* animNames, s32 animNum, sead::SafeString* materialAnimNames, s32 materialAnimNum, u8 partFlags); // 0026186C
    EnemyJointModel(EnemyBase* owner, const sead::SafeString& jointName, s32 resourceIndex, s32 modelIndex, sead::SafeString* animNames, s32 animNum, sead::SafeString* materialAnimNames, s32 materialAnimNum, u8 partFlags); // 00261A8C
    ~EnemyJointModel(); // 00261C80
    void update(sead::Vector3f* position, s32* angleY, s32* angleX); // 0026171C

    sead::ListNode mNode; // 28
    s32 mJoint; // 30
};
