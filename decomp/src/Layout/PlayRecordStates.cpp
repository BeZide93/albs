#include "Hud/NumberWidget.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/PlayRecord.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayRecord::executeKeyWait()
{
    s32 arrowIcon = (s32)mArrowIcon;
    if (field<u8>(arrowIcon, 0xD) == 0) {
        arrowIcon = field<u8>(arrowIcon, 0xE);
        if (arrowIcon == 0) {
            giveUpInput();
            if (mIsHardMode != 1) {
                requestOut();
                return;
            }
            arrowIcon = 1;
            mIsDone = arrowIcon;
        }
    }
}

void PlayRecord::executeDieCount()
{
    if (mGameOverNumber->updateCount()) mStateMachine.change(cState_DieFinish);
}

void PlayRecord::executeDieFinish()
{
    if ((s32)mStateMachine.mTimer <= 0x1E) return;
    mStateMachine.change(cState_KeyWait);
}

void PlayRecord::executeRupeeCount()
{
    if (mRupeeNumber->updateCount()) mStateMachine.change(cState_RupeeFinish);
}

void PlayRecord::enterKeyWait()
{
    takeInput();
    mArrowIcon->mNextState = 1;
}

void PlayRecord::executeRupeeFinish()
{
    if ((s32)mStateMachine.mTimer <= 0x2D) return;
    mStateMachine.change(cState_DieCount);
}

void PlayRecord::enterDieCount()
{
    mGameOverNumber->startCount(0, sSaveMgr->mEndingPlayer.mGameOverNum, 0x12C);
}

void PlayRecord::enterRupeeCount()
{
    mRupeeNumber->startCount(0, sSaveMgr->mEndingPlayer.mRupeeTotal, 0x12C);
}
