#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class EnemyBase;
class LineHit;

bool castLine(EnemyBase* enemy, sead::Vector3f* start, sead::Vector3f* end, LineHit* hit, u8 a4, s32 a5, s32 a6); // 0058A4BC
