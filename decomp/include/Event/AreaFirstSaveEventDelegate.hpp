#pragma once

#include "Types.hpp"

class AreaFirstSave;

// 0x10 bytes, as far as is known
class AreaFirstSaveEventDelegate
{
public:
    AreaFirstSaveEventDelegate() {}
    AreaFirstSaveEventDelegate(AreaFirstSave* owner, bool (AreaFirstSave::*function)(s32)) : mOwner(owner) { (bool (AreaFirstSave::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 event); // 00683EEC v00

    AreaFirstSave* mOwner; // 4
    s32 mFunction[2]; // 8
};
