#include "Layout/StaffCreditMgrLoad.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/PlayRecord.hpp"
#include "Layout/PlayRecordWindow.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditFade.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void StaffCreditMgr::unload()
{
    PlayRecord* recordCount = mRecordCount;
    if (recordCount) recordCount->leave();
    mStaffCredit = NULL;
    mRecordWindow = NULL;
    mRecordCount = NULL;
    sLayoutArchiveMgr->unload(6);
}

void StaffCreditMgr::load(s32 kind)
{
    sLayoutArchiveMgr->load(6, NULL);
    if (kind == 0) {
        StaffCredit* p = new StaffCredit();
        mStaffCredit = p;
        ((LayoutWindow*)p)->addToDrawList(2);
        StaffCreditFade* p2 = new StaffCreditFade();
        mFade = p2;
        ((LayoutWindow*)p2)->addToDrawList(2);
        StaffCreditFade* fade = mFade;
        if (fade) {
            fade->requestIn();
            mFade->skipIn();
        }
    } else if (kind == 1) {
        PlayRecordWindow* p3 = new PlayRecordWindow();
        mRecordWindow = p3;
        ((LayoutWindow*)p3)->addToDrawList(2);
        mRecordCount = new PlayRecord();
    }
}

bool StaffCreditMgr::isFadeShown()
{
    StaffCreditFade* fade = mFade;
    if (fade) fade = (u8)fade->mState != 3 || (u8)fade->mNextState != 3 ? NULL : (StaffCreditFade*)1;
    return (s32)fade;
}

bool StaffCreditMgr::isFadeHidden()
{
    StaffCreditFade* fade = mFade;
    return fade && ((u8)fade->mState != 0 || (u8)fade->mNextState != 0) ? 0 : 1;
}
