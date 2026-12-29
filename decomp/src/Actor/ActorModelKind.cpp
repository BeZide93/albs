#include "Actor/ActorModelKind.hpp"

#include "System/SafeString.hpp"
#include "Types.hpp"

extern s8 sActorModelKinds[640];
extern sead::SafeString* sActorModelFileNames[640];

sead::SafeString* getActorModelFileNames(s32 actorId)
{
    return (u32)actorId < 0x280 ? sActorModelFileNames[actorId] : NULL;
}

s32 getActorModelKind(s32 actorId)
{
    return (u32)actorId < 0x280 ? sActorModelKinds[actorId] : 0;
}
