#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ByamlIter;

bool loadRails(sead::PtrArrayImpl* rails, void* byaml, sead::Vector3f* offset); // 00279BDC
void placeActor(ByamlIter* iter, s32 actorId, s32 actorIndex, bool hasRooms, sead::Vector3f* offset); // 00279C14
void spawnRoomActors(s32 room); // 0027A3A8
