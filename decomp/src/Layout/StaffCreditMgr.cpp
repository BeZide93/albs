#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditFade.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"

void StaffCreditMgr::fadeIn()
{
    StaffCreditFade* fade = mFade;
    if (!fade) return;
    fade->requestIn();
}

void StaffCreditMgr::closeFade()
{
    StaffCreditFade* fade = mFade;
    if (!fade) return;
    fade->requestClose();
}

void StaffCreditMgr::showStaffCredit()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (!staffCredit) return;
    staffCredit->requestIn();
}
