#include "Actor/ActorCallbacks2.hpp"

#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Actor/Object/ObjIceRodStates.hpp"
#include "Actor/S_00725B50.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 getReactionReleaseIndex(const sead::SafeString& name)
{
    s32 string[2];
    s32 v2;
    s32 i = 0;
    s32 v = i;
    for (;;) {
        getReactionReleaseName(((sead::SafeString*)string), i);
        if (((sead::SafeString*)string)->isEqual(name)) {
            v2 = 1;
        } else {
            v2 = v;
        }
        if (v2 != 0) break;
        i++;
        if (i >= 0x19) return -1;
    }
    return (s8)i;
}

void fadeOutCandle(MojJewelRockCandle* actor, u8 kind)
{
    MojJewelRockCandle* mojJewelRockCandle = sead::DynamicCast<MojJewelRockCandle>(actor);
    if (mojJewelRockCandle) {
        mojJewelRockCandle->mFadeOutKind = kind;
        mojJewelRockCandle->mStateMachine.changeTo(MojJewelRockCandle::cState_FadeOut);
    }
}

// A candle that fades out with kind 2 counts, too.
void checkCandleLit(MojJewelRockCandle* actor)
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
        if (state != 2) {
            if (state != 3) return;
            state = mojJewelRockCandle->mFadeOutKind;
            if (state != 2) return;
        }
        state = 1;
        sIsCandleLit = state;
    }
}

void hideMedium(EnemyMedium* actor)
{
    s32 sEnemyMediumTypeInfoGuard2 = sEnemyMediumTypeInfoGuard;
    EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>(actor);
    if (enemyMedium) {
        enemyMedium->mStateMachine.changeTo(0x1E);
        sEnemyMediumTypeInfoGuard2 = 1;
        sIsMediumFound = sEnemyMediumTypeInfoGuard2;
    }
}

void igniteCandle(MojJewelRockCandle* actor)
{
    s32 state = data_00726C78;
    MojJewelRockCandle* mojJewelRockCandle = sead::DynamicCast<MojJewelRockCandle>(actor);
    if (mojJewelRockCandle) {
        state = (u8)mojJewelRockCandle->mStateMachine.mState;
        if (state == 0) mojJewelRockCandle->mStateMachine.changeTo(MojJewelRockCandle::cState_Ignition);
    }
}
