#include "Actor/ActorMgrDisposer.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorMgrDisposerTypes.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Heap/DeleteArray.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

ActorTable::~ActorTable()
{
    ActorBase** actors = mActors;
    if (actors) {
        deleteArray(actors);
        mActors = NULL;
        mCapacity = 0;
    }
}

ActorMgrDisposer::~ActorMgrDisposer()
{
    if (this == sActorMgrDisposer) {
        sActorMgrDisposer = NULL;
        sActorMgr->~ActorMgr();
        sActorMgr = NULL;
    }
}

ActorMgr::~ActorMgr()
{
    discardNewActors();
    s32 actorsOffset = mActorsOffset;
    s32 v3 = (s32)((u8*)this + -mActorsOffset + 0x3DBAC);
    s32 v4 = (s32)((u8*)mActors.mStartEnd.mNext + -actorsOffset);
    s32 v5 = field<s32>(v4, actorsOffset + 0x4);
    while (v4 != v3) {
        ((sead::ListNode*)(mActorsOffset + v4))->erase();
        mActors.mCount--;
        mDeadActors.mStartEnd.insertFront((sead::ListNode*)(mDeadActorsOffset + v4));
        v4 = v5 - actorsOffset;
        mDeadActors.mCount++;
        v5 = field<s32>(v5, 0x4);
    }
    deleteDeadActors();
}
