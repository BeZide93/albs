#pragma once

#include "Types.hpp"

class ContactInfo;
class MojWaterFlow;

// 0x10 bytes, as far as is known
class MojWaterFlowDelegate
{
public:
    MojWaterFlowDelegate() {}
    MojWaterFlowDelegate(MojWaterFlow* owner, bool (MojWaterFlow::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojWaterFlow::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00683B54 v00

    MojWaterFlow* mOwner; // 4
    s32 mFunction[2]; // 8
};
