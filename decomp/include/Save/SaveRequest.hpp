#pragma once

#include "Types.hpp"

enum SaveRequest
{
    cSaveRequest_None = 0,
    cSaveRequest_Format = 1,
    cSaveRequest_Mount = 2,
    cSaveRequest_Load = 3,
    cSaveRequest_Create = 4,
    cSaveRequest_Save = 5,
    cSaveRequest_SaveCommon = 6,
};
