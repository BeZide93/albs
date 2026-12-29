#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjJavelin;

// 0x10 bytes, as far as is known
class ObjJavelinDelegate
{
public:
    ObjJavelinDelegate() {}
    ObjJavelinDelegate(ObjJavelin* owner, bool (ObjJavelin::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjJavelin::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682B84 v00

    ObjJavelin* mOwner; // 4
    s32 mFunction[2]; // 8
};
