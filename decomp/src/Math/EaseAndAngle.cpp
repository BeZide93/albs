#include "Math/EaseAndAngle.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcTurtleMother.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

// Only if it isn't known yet; says whether it was found just now.
bool findTurtleMother(NpcTurtleMother** mother)
{
    ActorBase* actor;
    s32 isFound;
    if (!*mother) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        if (actors != end) {
            for (;;) {
                actor = *actors;
                actor = sead::DynamicCast<NpcTurtleMother>(actor);
                if (actor) break;
                actors = &actors[1];
                if (actors == end) goto L31;
            }
            isFound = 1;
            *mother = (NpcTurtleMother*)actor;
            return isFound;
        }
    L31:;
        *mother = NULL;
        return false;
    }
    isFound = 0;
    return isFound;
}

// Moves the progress on and follows a quarter of a sine: fast at first, slow at the end.
f32 stepEaseOut(f32* progress, f32 from, f32 to, f32 step)
{
    f32 rate = *progress + step;
    *progress = rate;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    *progress = rate;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    s32 angle = toInt(-1073741824.0f + rate * 1073741824.0f);
    f32* sinCosEntry = &sSinCosTable[((u32)angle >> 0x18) * 4];
    return from + (to - from) * (sinCosEntry[2] + sinCosEntry[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f));
}

void copyXZ(sead::Vector3f* out, sead::Vector3f* in)
{
    f32 x = in->x;
    out->z = in->z;
    out->x = x;
}

// The average of several random numbers up to range, so values near its middle come up more often.
f32 getRandomAverage(sead::Random* random, f32 range)
{
    s32 i = 0;
    f32 sum = 0.0f;
    do {
        i++;
        sum = sum + random->getF32() * range;
    } while (i < 3);
    f32 average = sum * 0.33333334f;
    if (average < 0.0f) {
        average = 0.0f;
    } else if (average > range) {
        average = range;
    }
    return average;
}

void lerpAngle(s32* out, s32 from, s32 to, f32 rate)
{
    f32 fromDegrees = (f32)(u32)from * 8.381903e-8f;
    f32 toDegrees = (f32)(u32)to * 8.381903e-8f;
    f32 diff = toDegrees - fromDegrees;
    if (diff > 180.0f) {
        fromDegrees += 360.0f;
    } else if (diff < -180.0f) {
        toDegrees += 360.0f;
    }
    *out = degToAngle(fromDegrees + (toDegrees - fromDegrees) * rate);
}

// Turns the angle to the nearest of so many directions.
void snapAngle(s32* angle, s32 stepNum)
{
    s32 stepAngle = degToAngle(360.0f / (f32)stepNum);
    if (stepAngle != 0) *angle = (*angle + ((u32)stepAngle >> 1)) / (u32)stepAngle * stepAngle;
}
