#pragma once

#include "Types.hpp"

enum SceneKind : s8
{
    cSceneKind_None = -2,
    cSceneKind_MainGame = 0,
    cSceneKind_FileFormatCheck = 1,
    cSceneKind_FileSelect = 2,
    cSceneKind_Staffroll = 3,
};
