#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void ObjSandRod::executePillar()
{
    if (mIsDestroyRequested) {
        s32 lastIndex = mPillarNum - 1;
        Actor* lastPillarBase = sActorMgr->mTable.findById(mPillarIds[safeIndex(lastIndex, 16)]);
        ObjSandPillar* lastPillar = sead::DynamicCast<ObjSandPillar>(lastPillarBase);
        if (lastPillar && lastPillar->isStanding()) {
            destroy(0);
            mIsDestroyRequested = false;
            return;
        }
    }
    if (!mIsLong) {
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
        } else if ((u8)mStateMachine.mState != cState_Wait) {
            mStateMachine.change(cState_Destroy);
        }
    }
}
