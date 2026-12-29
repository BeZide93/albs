#pragma once

#include "Types.hpp"

enum TexEnvKind : u8
{
    cTexEnvKind_NoTexture = 0,
    cTexEnvKind_OneTexture = 1,
    cTexEnvKind_OneAlphaTexture = 2,
    cTexEnvKind_TwoTextures = 3,
    cTexEnvKind_ThreeTextures = 4,
    cTexEnvKind_Text = 5,
    cTexEnvKind_Unknown = 7,
};
