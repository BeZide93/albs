#pragma once

#include "Types.hpp"

class CollisionShape;
struct S_004F9434;

// 0x2a bytes, as far as is known
struct S_004F9434
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

s32 getShapeMaterial(CollisionShape* shape); // 004F9434
f32 getGroundVelocityY(); // 004F944C
