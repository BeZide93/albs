#include "Hud/CounterDisplayStates.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void CounterDisplay::executeItemIn()
{
    if (!((LayoutAnim*)this)->isPlaying()) mStateMachine.change(0);
}

void CounterDisplay::prepareStage()
{
    mFlags = 0;
    Course course = sStageMgr->mLocation.mCourse;
    s32 isCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    if (isCrossBattle != 0) mFlags = 1;
    void** ptrs = mIdleCounters.mPtrs;
    void** end = &ptrs[mIdleCounters.mPtrNum];
    while (ptrs != end) {
        void* ptrs2 = *ptrs;
        vcall<void>(ptrs2, 0x40);
        ptrs = &ptrs[1];
    }
}

void CounterDisplay::executeItemOut()
{
    if (!((LayoutAnim*)this)->isPlaying()) mStateMachine.change(0);
}

void CounterDisplay::endHold()
{
    mFlags &= ~4;
}

void CounterDisplay::enterItemIn()
{
    mItemAnim.mLayout = mWindow->mLayout;
    mItemAnim.mIndex = 2;
    mItemAnim.mMode = 0;
    ((LayoutAnim*)this)->play(1.0f);
    mFlags |= 2;
}
