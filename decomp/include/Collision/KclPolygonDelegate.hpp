#pragma once

#include "Types.hpp"

class KclShape;

// Is called for each triangle that a check has to look at; it is the shape's mPrism then.
// 0x10 bytes, as far as is known
class KclPolygonDelegate
{
public:
    virtual void invoke(KclShape* shape); // 0068BB74 v00

    void* mOwner; // 4
    s32 mFunction[2]; // 8
};
