#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjSandNeedle.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjSandNeedle::executeExist()
{
    updateShape();
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Destroy);
    }
}

void ObjSandNeedle::executeDestroy()
{
    updateShape();
    mIsDead = true;
}

void ObjSandNeedle::enterWait()
{

}

void ObjSandNeedle::enterExist()
{
    playSE(sead::SafeString("SE_SandPillar_SMOKE"), NULL);
    sCollisionMgr->addCollider(&mCollider, mLayer);
    mIsColliderAdded = true;
    mTimer.mDuration = 0x19;
    mTimer.mRate = 0.04f;
    mTimer.mTime = 0;
}
