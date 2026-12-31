#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/NumberWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/KimoSelector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KimoSelector::executeCount()
{
    if (mNumberWidget->updateCount() && isReady()) {
        u8 padIndex = mWindow->mPadIndex;
        u32 padHold = sPadMgr->mPads[padIndex].mBase.mPadHold;
        if (mIsCountingUp == 1) {
            if ((s32)(padHold & 0x110000) == 0) {
                mButtonAnim.mLayout = mLayout;
                mButtonAnim.mIndex = 5;
                mButtonAnim.mMode = 0;
                mButtonAnim.play(1.0f);
                mStateMachine.change(cState_ToSelect);
                return;
            }
            if ((s32)mStateMachine.mTimer >= 0x14) {
                s8 num = mNum;
                s32 v6 = (s8)(num + 1);
                mNum = v6;
                s8 maxNum = mMaxNum;
                if (v6 < 0) {
                    v6 = 0;
                } else if (maxNum < v6) {
                    v6 = maxNum;
                }
                mNum = v6;
                mNumberWidget->startCount(num, (s8)v6, 5);
                if ((u8)mMaxNum != 0) {
                    if (mNum != num) {
                        playSE(sead::SafeString("SE_S_LIVER_BTN_UP"), NULL);
                        return;
                    }
                    if (!mIsLimitReached) {
                        playSE(sead::SafeString("SE_S_LIVER_BTN_UP_FIN"), NULL);
                        mIsLimitReached = true;
                    }
                }
            }
        } else {
            if ((s32)(padHold & 0x220000) == 0) {
                mButtonAnim.mLayout = mLayout;
                mButtonAnim.mIndex = 6;
                mButtonAnim.mMode = 0;
                mButtonAnim.play(1.0f);
                mStateMachine.change(cState_ToSelect);
                return;
            }
            if ((s32)mStateMachine.mTimer >= 0x14) {
                s8 num2 = mNum;
                s32 v16 = (s8)(num2 - 1);
                mNum = v16;
                s8 maxNum2 = mMaxNum;
                if (v16 < 0) {
                    v16 = 0;
                } else if (maxNum2 < v16) {
                    v16 = maxNum2;
                }
                mNum = v16;
                mNumberWidget->startCount(num2, (s8)v16, 5);
                if ((u8)mMaxNum != 0) {
                    if (mNum == num2) {
                        if (!mIsLimitReached) {
                            playSE(sead::SafeString("SE_S_LIVER_BTN_DOWN_FIN"), NULL);
                            mIsLimitReached = true;
                        }
                    } else {
                        playSE(sead::SafeString("SE_S_LIVER_BTN_DOWN"), NULL);
                    }
                }
            }
        }
    }
}

void KimoSelector::executeFixed()
{
    if (mNumberWidget->updateCount() && isReady()) mStateMachine.change(cState_Idle);
}
