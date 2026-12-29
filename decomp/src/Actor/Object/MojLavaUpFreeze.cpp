#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojLavaUp::executeFreeze()
{
    if ((s32)mStateMachine.mTimer <= 0x168) return;
    if (sPlayerMgr->mWallInfo->mActorId != mId) mStateMachine.change(cState_Melt);
}

void MojLavaUp::enterUp()
{
    AnimRequest request(0, 0xA, false);
    mAnimator->play(&request);
    mUpTimer.mDuration = 0xB4;
    mUpTimer.mRate = 0.0055555557f;
    mUpTimer.mTime = 0;
    mCollider->mIsEnabled = true;
    playSE(sead::SafeString("SE_LavaUp_UP_START"), NULL);
}

void MojLavaUp::melt()
{
    if ((u8)mStateMachine.mState != cState_Freeze) return;
    mStateMachine.change(cState_Melt);
}
