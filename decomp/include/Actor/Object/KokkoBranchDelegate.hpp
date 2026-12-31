#pragma once

#include "Types.hpp"

class Kokko;

// 0x10 bytes, as far as is known
class KokkoBranchDelegate
{
public:
    KokkoBranchDelegate() {}
    KokkoBranchDelegate(Kokko* owner, s32 (Kokko::*function)(s32, s32)) : mOwner(owner) { (s32 (Kokko::*&)(s32, s32))mFunction = function; }
    virtual s32 invoke(s32 branchNum, s32 branch); // 00687250 v00

    Kokko* mOwner; // 4
    s32 mFunction[2]; // 8
};
