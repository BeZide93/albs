#include "Layout/StaffCreditMgrDisposer.hpp"

#include "Layout/StaffCreditMgrDestructor.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStaffrollStates.hpp"
#include "Types.hpp"

StaffCreditMgrDisposer::~StaffCreditMgrDisposer()
{
    if (this == sStaffCreditMgrDisposer) {
        sStaffCreditMgrDisposer = NULL;
        StaffCreditMgr* sStaffCreditMgr2 = sStaffCreditMgr;
        sStaffCreditMgr2->~StaffCreditMgr();
        sStaffCreditMgr = NULL;
    }
}
