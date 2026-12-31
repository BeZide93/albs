#pragma once

#include "Types.hpp"

class ContactInfo;
class MojHeartPaint;

// 0x10 bytes, as far as is known
class MojHeartPaintDelegate
{
public:
    MojHeartPaintDelegate() {}
    MojHeartPaintDelegate(MojHeartPaint* owner, bool (MojHeartPaint::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojHeartPaint::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684678 v00

    MojHeartPaint* mOwner; // 4
    s32 mFunction[2]; // 8
};
