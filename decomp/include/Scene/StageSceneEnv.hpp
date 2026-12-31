#pragma once

#include "Scene/SceneEnv.hpp"
#include "System/SafeString.hpp"

class ByamlIter;

// The environment of a whole stage, which may be dark until torches are lit.
// 0x5d4 bytes, as far as is known
class StageSceneEnv : public SceneEnv
{
public:
    virtual void reset(); // 00387E0C v00
    virtual void load(ByamlIter* iter); // 00387D10 v04

    sead::FixedSafeString<64> mDarkLight; // 588
};
