#pragma once

#include "Types.hpp"

enum TagCameraTrailStep : u8
{
    cTagCameraTrailStep_Wait = 0,
    cTagCameraTrailStep_Move = 1,
    cTagCameraTrailStep_End = 2,
    cTagCameraTrailStep_RiddleWait = 3,
};
