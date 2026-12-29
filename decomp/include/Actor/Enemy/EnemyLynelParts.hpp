#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;

extern s32 sEnemyLynelSightAngle;
extern s32 sEnemyLynelTurnMin;
extern s32 sEnemyLynelTurnMax;
extern s32 sEnemyLynelFastTurnMin;
extern s32 sEnemyLynelFastTurnMax;
extern s32 sEnemyLynelMouthAngleMax;
extern sead::SafeString sEnemyLynelAnimNames[14];
extern sead::Vector3f sEnemyLynelFireOffset;
extern EnemyParam sEnemyLynelParam;
