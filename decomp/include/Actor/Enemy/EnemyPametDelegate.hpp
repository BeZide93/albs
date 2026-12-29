#pragma once

#include "Types.hpp"

class ContactInfo;
class EnemyPamet;

// 0x10 bytes, as far as is known
class EnemyPametDelegate
{
public:
    EnemyPametDelegate() {}
    EnemyPametDelegate(EnemyPamet* owner, bool (EnemyPamet::*function)(ContactInfo*)) : mOwner(owner) { (bool (EnemyPamet::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006828A4 v00

    EnemyPamet* mOwner; // 4
    s32 mFunction[2]; // 8
};
