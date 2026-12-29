#include "Actor/ActorCallbacks1.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks2.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/MediumGanonBallRally.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/S_00725B50.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Math/Interpolation.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006A2018[];
extern s32 data_006A201C;
extern s32 data_006A2020;
extern s32 data_006A2024;
extern s32 data_006A2028;
extern s32 data_006A202C;
extern s32 data_006A2030;
extern s32 data_006A2034;
extern u8 data_006A2078[];
extern s32 data_006A2088;
extern s32 data_006A208C;
extern s32 data_006A2090;
extern s32 data_006A2094;
extern u8 data_006A2098[];
extern s32 data_00726364;

// This and most of what follows are handed to ActorTable::forEach: they get every actor and look for their own kind.
void killMediumFire(ObjMediumFire* actor)
{
    s32 v = data_00726364;
    ObjMediumFire* objMediumFire = sead::DynamicCast<ObjMediumFire>(actor);
    if (objMediumFire) {
        v = 1;
        objMediumFire->mIsDead = v;
    }
}

void checkCandleBurning(MojJewelRockCandle* actor)
{
    MojJewelRockCandle* mojJewelRockCandle = actor;
    s32 state = data_00726C78;
    if ((state & 1) == 0) {
        state = __cxa_guard_acquire((s32*)&data_00726C78);
        if (state != 0) {
            data_00726C7C = (S_00725B50*)data_006F5D5C;
            state = (s32)&data_00726C78;
        }
    }
    if (mojJewelRockCandle) {
        state = mojJewelRockCandle->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00726C7C);
        if (state != 0) goto L19;
    }
    mojJewelRockCandle = NULL;
L19:;
    if (mojJewelRockCandle) {
        state = mojJewelRockCandle->mStateMachine.mState;
        if (state == 2 || state == 1) {
            state = 1;
            sIsCandleBurning = state;
        }
    }
}

// For the heap sort of a MassBase's units, by the x of their position.
s32 compareUnitX(S_0011F444* a, S_0011F444_* b)
{
    f32 x = a->unk4;
    f32 x2 = b->unk4;
    return x < x2 ? -1 : (x > x2 ? 1 : 0);
}

// Faster with every rally, with a random part; one table entry for each of the four levels.
f32 calcGanonBallSpeed(s32 rallyNum, s32 level)
{
    s32 b38[4];
    f32 x = (f32)rallyNum / (f32)getGanonBallRallyMax(level);
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    f32 rate2 = x;
    copy<4>(b38, (void*)data_006A2078);
    f32 x3 = (f32)level;
    s32 v = data_006A2088;
    s32 v3 = data_006A208C;
    s32 v4 = data_006A2090;
    s32 v2 = data_006A2094;
    if (x3 > 3.0f) x3 = 3.0f;
    f32 minCurve = flt(b38[toInt(x3)]);
    f32 x5 = (f32)level;
    b38[0] = v;
    b38[1] = v3;
    b38[2] = v4;
    b38[3] = v2;
    if (x5 > 3.0f) x5 = 3.0f;
    f32 x6 = flt(b38[toInt(x5)]);
    f32 maxCurve = hermite(0.0f, minCurve, 1.0f, x6, rate2);
    f32 x8 = (f32)level;
    copy<4>(b38, (void*)data_006A2098);
    if (x8 > 3.0f) x8 = 3.0f;
    f32 x9 = flt(b38[toInt(x8)]);
    f32 x10 = hermite(0.0f, minCurve * x9, x9, x6 * x9, rate2) * maxCurve;
    f32 x11 = (f32)level;
    copy<4>(b38, (void*)data_006A2018);
    s32 v5 = data_006A2028;
    s32 v7 = data_006A202C;
    s32 v8 = data_006A2030;
    s32 v6 = data_006A2034;
    if (x11 > 3.0f) x11 = 3.0f;
    f32 x12 = flt(b38[toInt(x11)]);
    f32 x13 = (f32)level;
    b38[0] = v5;
    b38[1] = v7;
    b38[2] = v8;
    b38[3] = v6;
    s32 v9 = (s32&)data_006A2018;
    s32 v11 = data_006A201C;
    s32 v12 = data_006A2020;
    s32 v10 = data_006A2024;
    if (x13 > 3.0f) x13 = 3.0f;
    f32 x14 = flt(b38[toInt(x13)]);
    b38[0] = v9;
    b38[1] = v11;
    b38[2] = v12;
    b38[3] = v10;
    s32 v13 = data_006A2028;
    s32 v15 = data_006A202C;
    s32 v16 = data_006A2030;
    s32 v14 = data_006A2034;
    f32 x15 = x12 + (x14 - x12) * x10;
    f32 x16 = (f32)level;
    if (x16 > 3.0f) x16 = 3.0f;
    f32 x17 = flt(b38[toInt(x16)]);
    f32 x18 = (f32)level;
    b38[0] = v13;
    b38[1] = v15;
    b38[2] = v16;
    b38[3] = v14;
    if (x18 > 3.0f) x18 = 3.0f;
    f32 x19 = x17 + (flt(b38[toInt(x18)]) - x17) * maxCurve - x15;
    return sPadMgr->mRandom.getF32() * x19 + x15;
}

bool JointParents::isBelow(s32 joint, s32 ancestor)
{
    s32 v;
    for (;;) {
        if (joint != ancestor) {
            joint = mParents[joint];
            if (mJointNum <= (u32)joint) break;
            continue;
        }
        v = 1;
        return v;
    }
    v = 0;
    return v;
}

// For all actors of the given kind: flag 2 keeps them running while an event does.
void setActiveInEvents(Actor* actor, s32 actorId)
{
    if (!actor) return;
    if (actor->getActorId() == actorId) actor->mFlags |= 2;
}
