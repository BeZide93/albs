#pragma once

#include "Types.hpp"

class ActorModel;
class ModelCreateArg;
struct S_002C2F88_18;

// 0x4 bytes, as far as is known
struct S_002C2F88_18
{
    u8 unk0[0x4];
};

ActorModel* createActorModel(ModelCreateArg* arg); // 002C2D00
