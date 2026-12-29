#include "Actor/AreaBellReject.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern u8 data_006CE0C0[];

bool AreaBellReject::preCalc()
{
    return false;
}

bool isPlayerInBellReject(s32 a1, s32 a2, s32 a3, s32 a4)
{
    s32 profile[1];
    s32 result;
    field<s32>(profile, 0x0) = a4;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        field<s32>(profile, 0x0) = (s32)data_006CE0C0;
        ActorBase** area = sActorMgr2->mTable.findNextIf(profile, sActorMgr2->mTable.mActors);
        if (area != sActorMgr2->mTable.mEnd) {
            result = 1;
            return result;
        }
    }
    result = 0;
    return result;
}

AreaBellReject::~AreaBellReject()
{

}
