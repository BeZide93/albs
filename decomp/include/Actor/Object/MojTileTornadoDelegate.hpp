#pragma once

#include "Types.hpp"

class ContactInfo;
class MojTileTornado;

// 0x10 bytes, as far as is known
class MojTileTornadoDelegate
{
public:
    MojTileTornadoDelegate() {}
    MojTileTornadoDelegate(MojTileTornado* owner, bool (MojTileTornado::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojTileTornado::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684C38 v00

    MojTileTornado* mOwner; // 4
    s32 mFunction[2]; // 8
};
