#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Gfx/LightFollower.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

class ModelResource;
namespace sead { class Heap; }

// The light of a dark room: how bright and how wide it is depends on the lantern and on how many torches are lit.
// 0x168 bytes
class DarkLightFollower : public LightFollower
{
public:
    DarkLightFollower(); // 0039AE10
    virtual void calcParams(); // 0039ADF0 v14
    virtual void preCalc(); // 0039A96C v18
    void blendParams(f32 rate); // 0039A8C8
    LightSet* load(ModelResource* resource, sead::Heap* heap, s32 a3); // 0039ABB8

    LightSet mLevelLights; // A4
    LightSet mLights; // F8
    s8 mLightIndices[5]; // 14C
    u8 unk151[0x3];
    s32 mLevel; // 154
    Timer mTimer; // 158
    s32 mLitNum; // 164
};
