#pragma once

#include "Actor/Actor.hpp"
#include "Types.hpp"

// A place with an effect of its own; the effect has a variation for the player's small size.
// 0x40c bytes
class TagEnvEffect : public Actor
{
public:
    TagEnvEffect();
    ~TagEnvEffect(); // 001E2800
    virtual void postCalc(s32 result); // 001E2778 v20

};
