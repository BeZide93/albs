#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjArrow::executeStick()
{
    sead::Vector3f moved;
    if ((s32)mStateMachine.mTimer == 1 && mCollider.mIsEnabled) mCollider.mIsEnabled = false;
    updateStickVibration();
    if (mStateMachine.mTimer >= 0xF0) {
        mIsDead = true;
    } else if (!mIsDead) {
        Actor* hitActor = sActorMgr->mTable.findById(mHitActorId);
        if (hitActor) {
            moved.setSub(hitActor->mPosition, mHitActorPosition);
            mPosition.setAdd(mStickPosition, moved);
        }
        updateModel();
    }
}
