#include "Actor/Object/ObjSandRodDestroy.hpp"

#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Types.hpp"

void ObjSandRod::executeDestroy()
{
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    s16 destroyIndex = mDestroyIndex;
    s32 isTimeUp = time < duration ? 0 : 1;
    if ((isTimeUp - 1 & destroyIndex) == 0) {
        mTimer.mDuration = 0x1E;
        mTimer.mRate = 0.033333335f;
        mTimer.mTime = 0;
        ObjSandPillar* pillar = getPillar(mDestroyIndex);
        if (pillar) pillar->destroy();
        s32 nextIndex = (s16)((u16)mDestroyIndex + 1);
        s16 pillarNum = mPillarNum;
        mDestroyIndex = nextIndex;
        if (pillarNum <= nextIndex) mIsDead = true;
    }
}

void ObjSandRod::enterWait()
{

}
