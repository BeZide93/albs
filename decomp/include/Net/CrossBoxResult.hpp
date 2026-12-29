#pragma once

#include "Types.hpp"

enum CrossBoxResult : u8
{
    cCrossBoxResult_Ok = 0,
    cCrossBoxResult_Busy = 1,
    cCrossBoxResult_NoBox = 2,
    cCrossBoxResult_NotAuthorized = 3,
    cCrossBoxResult_OpenFailed = 4,
    cCrossBoxResult_BoxExists = 5,
    cCrossBoxResult_TooManyBoxes = 6,
    cCrossBoxResult_CreateFailed = 7,
    cCrossBoxResult_ReadFailed = 8,
    cCrossBoxResult_EulaNotAccepted = 9,
    cCrossBoxResult_BoxFull = 11,
    cCrossBoxResult_WriteFailed = 12,
};
