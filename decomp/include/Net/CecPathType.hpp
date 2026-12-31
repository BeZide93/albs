#pragma once

#include "Types.hpp"

enum CecPathType
{
    cCecPathType_BoxList = 1,
    cCecPathType_BoxInfo = 2,
    cCecPathType_InboxInfo = 3,
    cCecPathType_OutboxInfo = 4,
    cCecPathType_OutboxIndex = 5,
    cCecPathType_InboxMessage = 6,
    cCecPathType_OutboxMessage = 7,
    cCecPathType_RootDirectory = 10,
    cCecPathType_BoxDirectory = 11,
    cCecPathType_InboxDirectory = 12,
    cCecPathType_OutboxDirectory = 13,
    cCecPathType_BoxData = 100,
    cCecPathType_BoxIcon = 101,
    cCecPathType_BoxTitle = 110,
    cCecPathType_BoxProgramId = 150,
};
