#include "Actor/Npc/NpcSoldier.hpp"
#include "Types.hpp"

void NpcSoldier::executeClean()
{

}

void NpcSoldier::executeCutTurn()
{
    if (!isAnimEnd()) return;
    if (!isPlayerInRange(2.5f, 0.0f)) {
        changeState(7, 0);
        return;
    }
    mNpcFlags |= 1;
    mFirstState = 0;
    changeState(0, 0);
}

void NpcSoldier::executeCutWait()
{
    u32 time = mCutWaitTimer.mTime;
    u32 duration = mCutWaitTimer.mDuration;
    if (time < duration) {
        time = (s32)time + 1;
        mCutWaitTimer.mTime = time;
    }
    if (time < duration) return;
    s32 kind = mKind;
    if (kind != 0) kind = kind == 1 ? 5 : (kind == 2 ? 6 : (kind != 3 ? mFirstState : 8));
    changeState(kind, 0);
}

void NpcSoldier::enterCut()
{
    mNpcFlags &= ~9;
    playAnim(4, -1);
}
