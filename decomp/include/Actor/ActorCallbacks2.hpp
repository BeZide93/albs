#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyMedium;
class MojJewelRockCandle;
struct S_00725B50;

s32 getReactionReleaseIndex(const sead::SafeString& name); // 0011F890
void fadeOutCandle(MojJewelRockCandle* actor, u8 kind); // 0011F95C
void checkCandleLit(MojJewelRockCandle* actor); // 0011F9F0
void hideMedium(EnemyMedium* actor); // 0011FAA0
void igniteCandle(MojJewelRockCandle* actor); // 0011FB3C

extern bool sIsCandleLit;
extern s32 sEnemyMediumTypeInfoGuard;
extern s32 data_00726C78;
extern S_00725B50* data_00726C7C;
