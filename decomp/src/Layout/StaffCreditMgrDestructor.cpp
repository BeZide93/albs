#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/PlayRecord.hpp"
#include "Layout/StaffCredit.hpp"
#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Types.hpp"

StaffCreditMgr::~StaffCreditMgr()
{
    StaffCredit* staffCredit = mStaffCredit;
    if (staffCredit) {
        PlayRecord* recordCount = mRecordCount;
        if (recordCount) recordCount->leave();
        mStaffCredit = NULL;
        mRecordWindow = NULL;
        mRecordCount = NULL;
        sLayoutArchiveMgr->unload(6);
    }
}
