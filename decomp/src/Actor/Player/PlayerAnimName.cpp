#include "Actor/Player/PlayerAnimName.hpp"

#include "Actor/Player/PlayerAnimInfo.hpp"
#include "Actor/Player/PlayerModelParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::SafeString* getPlayerAnimName(s32 anim)
{
    return (u32)anim < 0xB0 ? &sPlayerAnimInfos[anim].mName : &sPlayerUnknownAnimName;
}
