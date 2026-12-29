#pragma once

#include "Scene/StageSceneEnv.hpp"
#include "Types.hpp"

class ByamlIter;

// The environment of the places with certain ids. A flag can switch it on.
// 0x620 bytes, as far as is known
class AreaSceneEnv : public StageSceneEnv
{
public:
    AreaSceneEnv(); // 00300BE4
    virtual void reset(); // 00300780 v00
    virtual void load(ByamlIter* iter); // 0030059C v04

    s32 mAreaIdNum; // 5D4
    s32 mAreaIdNumMax; // 5D8
    s16* mAreaIds; // 5DC
    s16 mAreaIdBuffer[32]; // 5E0
};
