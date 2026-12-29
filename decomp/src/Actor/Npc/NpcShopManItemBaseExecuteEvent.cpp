#include "Actor/Npc/NpcShopManItemBaseExecuteEvent.hpp"

#include "Actor/Npc/NpcMoveState.hpp"
#include "Actor/Npc/NpcShopManItemBase.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void NpcShopManItemBase::executeEvent()
{
    u8 talkPhase = mTalkPhase;
    if (talkPhase == 0) {
        if ((mNpcFlags & 16) == 0 && mMoveState != cNpcMoveState_OnRail && mAnim != mNextAnim) {
            bool isTurned = chaseRate(&mAngle, mTargetAngle, mTalkTurnSpeedMin, mTalkTurnSpeedMax, 0.1f);
            if (isTurned) {
                mTalkPhase++;
                playAnim(mTalkAnim, -1);
            }
        } else {
            if (mAnim == mTurnAnim) playAnim(mTalkAnim, -1);
            mTalkPhase++;
        }
    } else if (talkPhase == 1 || talkPhase == 2) {
        updateMove(talkPhase == 1 ? 1 : 0);
        playNextAnim();
        updateTalkTarget();
    }
}
