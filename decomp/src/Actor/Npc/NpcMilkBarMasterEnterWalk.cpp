#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcMilkBarMasterBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void NpcMilkBarMasterBase::enterWalk()
{
    s32 blendFrames;
    s32 anim;
    if (mMoveKind == cNpcMoveKind_Run) {
        anim = mRunAnim;
        if (anim >= 4) {
            blendFrames = -1;
            goto L11;
        }
    }
    blendFrames = -1;
    anim = 3;
L11:;
    playAnim(anim, blendFrames);
    mWalkWaitTimer = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    initRailWalker(false, false, mMoveKind == cNpcMoveKind_WalkRandomly ? 1 : 0, mAnim == mRunAnim ? mRunSpeed : mWalkSpeed, false, mAngle, &mPosition);
    onEnterWait();
}
