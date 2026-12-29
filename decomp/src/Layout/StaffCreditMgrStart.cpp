#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditFade.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Types.hpp"

void StaffCreditMgr::startStaffCredit()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (staffCredit) staffCredit->mIsStartRequested = true;
}

void StaffCreditMgr::setFadeRate(f32 rate)
{
    StaffCreditFade* fade = mFade;
    if (!fade) return;
    fade->setRate(rate);
}
