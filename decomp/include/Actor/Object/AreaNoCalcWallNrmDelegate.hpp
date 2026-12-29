#pragma once

#include "Types.hpp"

class AreaNoCalcWallNrm;
class KclShape;

// 0x10 bytes, as far as is known
class AreaNoCalcWallNrmDelegate
{
public:
    AreaNoCalcWallNrmDelegate() {}
    AreaNoCalcWallNrmDelegate(AreaNoCalcWallNrm* owner, void (AreaNoCalcWallNrm::*function)(KclShape*)) : mOwner(owner) { (void (AreaNoCalcWallNrm::*&)(KclShape*))mFunction = function; }
    virtual void invoke(KclShape* shape); // 0068B76C v00

    AreaNoCalcWallNrm* mOwner; // 4
    s32 mFunction[2]; // 8
};
