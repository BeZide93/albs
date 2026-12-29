#pragma once

#include "Types.hpp"

enum TextureFilter : u8
{
    cTextureFilter_Nearest = 0,
    cTextureFilter_NearestMipmapNearest = 1,
    cTextureFilter_NearestMipmapLinear = 2,
    cTextureFilter_Linear = 3,
    cTextureFilter_LinearMipmapNearest = 4,
    cTextureFilter_LinearMipmapLinear = 5,
};
