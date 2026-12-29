#pragma once

#include "System/Container.hpp"

// 0x14 bytes, as far as is known
class MapSlitMeshArray : public sead::PtrArrayImpl
{
public:
    MapSlitMeshArray(); // 00688C04

    void* mBuffer[2]; // C
};
