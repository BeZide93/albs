#pragma once

#include "Types.hpp"

enum ItemGuideMode : u8
{
    cItemGuideMode_DragLeftTop = 0,
    cItemGuideMode_DragRightTop = 1,
    cItemGuideMode_DragLeftBottom = 2,
    cItemGuideMode_DragRightBottom = 3,
    cItemGuideMode_HeldItem = 4,
    cItemGuideMode_Drop = 5,
    cItemGuideMode_Button = 6,
    cItemGuideMode_Slider = 7,
    cItemGuideMode_Item = 8,
    cItemGuideMode_None = 9,
};
