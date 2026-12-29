#pragma once

#include "Types.hpp"

class MaterialHook;
class MaterialHookArg;

// Calls a MaterialHook when a mesh with it is drawn.
// 0x10 bytes, as far as is known
class MaterialHookDelegate
{
public:
    MaterialHookDelegate() {}
    MaterialHookDelegate(MaterialHook* owner, void (MaterialHook::*function)(MaterialHookArg*)) : mOwner(owner) { (void (MaterialHook::*&)(MaterialHookArg*))mFunction = function; }
    virtual void invoke(MaterialHookArg* arg); // 0068B874 v00

    MaterialHook* mOwner; // 4
    s32 mFunction[2]; // 8
};
