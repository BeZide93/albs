#include "Actor/Enemy/EnemyDevilandSandDiver.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDeviland.hpp"
#include "Raw.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void EnemyDevilandSandDiver::onSandPillarStart()
{
    EnemyBase* owner = mOwner;
    s32 effect = field<s32>(owner, 0x98C);
    if (effect != 0 && field<s32>(effect, 0x1C) == field<s32>(owner, 0x990)) {
        s32 emitterSet = field<s32>(effect, 0x20);
        if (emitterSet != 0 && field<s32>(effect, 0x24) == field<s32>(emitterSet, 0xC) && field<s32>(emitterSet, 0x4) > 0) field<u8>(emitterSet, 0x280) = 1;
        field<s32>(effect, 0x3C) = field<s32>(effect, 0x3C) & ~4 | 8;
    }
    ((StateMachine<EnemyDeviland>*)((u8*)owner + 0x8BC))->change(EnemyDeviland::cState_InSandPillar);
}

void EnemyDevilandSandDiver::onSandPillarEnd()
{
    ((StateMachine<EnemyDeviland>*)((u8*)mOwner + 0x8BC))->change(EnemyDeviland::cState_Fall);
}

void EnemyDevilandSandDiver::onSandPillarHold()
{

}
