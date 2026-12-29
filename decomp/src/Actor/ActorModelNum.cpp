#include "Actor/ActorModelNum.hpp"

#include "Types.hpp"

extern u8 sActorModelNums[640];

s32 getActorModelNum(s32 actorId)
{
    return (u32)actorId < 0x280 ? sActorModelNums[actorId] : 0;
}
