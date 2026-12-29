#include "Actor/Object/MojTreasureBoxSandDiver.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjSandRod.hpp"
#include "Actor/Object/TreasureBoxState.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/CameraEvent.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

// Lets the pillars of the same rod go on during an event.
void ObjSandPillar::addActorsTo(CameraEvent* event)
{
    s32 ids[16];
    __aeabi_vec_ctor_nocookie_nodtor(ids, (void*)&constructActorHandle, 4, 16);
    Actor* actor = sActorMgr->mTable.findById(mRodId);
    ObjSandRod* objSandRod = sead::DynamicCast<ObjSandRod>(actor);
    if (objSandRod) {
        s32 pillarNum = objSandRod->getPillarIds((s32*)ids);
        s32 i = 0;
        if (pillarNum > 0) {
            do {
                event->addActiveActor(field<s32>(ids, i * 4));
                i = (s16)(i + 1);
            } while (pillarNum > i);
        }
    }
    event->addActiveActor(mRodId);
}

void MojTreasureBoxSandDiver::onSandPillarEnd()
{
    ((MojTreasureBoxBase*)mOwner)->changeState(cTreasureBoxState_Fall);
}

s32 ObjSandRod::getPillarIds(s32* ids)
{
    if (ids) {
        s32 i = 0;
        if (mPillarNum > 0) {
            do {
                s32* p = &ids[i];
                s32 pillarIds = mPillarIds[safeIndex(i, 16)];
                i++;
                *p = pillarIds;
            } while (mPillarNum > i);
        }
    }
    return mPillarNum;
}

void MojTreasureBoxSandDiver::onSandPillarStart()
{

}

void MojTreasureBoxSandDiver::onSandPillarHold()
{
    f32 x;
    EnemyBase* owner = mOwner;
    owner->setFlag(0, true);
    s32 x5 = bits(owner->mModelScale.x);
    if (x5 != 0) {
        Actor* actor = sActorMgr->mTable.findById(x5);
        if (actor) {
            ObjSandPillar* objSandPillar = sead::DynamicCast<ObjSandPillar>(actor);
            if (objSandPillar) objSandPillar->addActorsTo((CameraEvent*)bits(owner->mBody2Size.x));
        }
    }
    if (field<u8>(owner, 0x477) == 0) field<u8>(owner, 0x477) = 1;
    owner->setFlag(0, true);
}
