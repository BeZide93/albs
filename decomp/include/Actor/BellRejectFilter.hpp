#pragma once


class Actor;

// Finds the areas in which the bell can't be used and in which the player is.
// 0x4 bytes, as far as is known
class BellRejectFilter
{
public:
    virtual bool isMatch(Actor* actor); // 0019B5FC v00

};
