#pragma once

#include "Types.hpp"

class ContactInfo;
class SandDiver;

// 0x10 bytes, as far as is known
class SandDiverDelegate
{
public:
    SandDiverDelegate() {}
    SandDiverDelegate(SandDiver* owner, bool (SandDiver::*function)(ContactInfo*)) : mOwner(owner) { (bool (SandDiver::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00686504 v00

    SandDiver* mOwner; // 4
    s32 mFunction[2]; // 8
};
