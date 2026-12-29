#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

// Lets the item rise out of a treasure box.
void PickupItem::startRise()
{
    f32 height = 1.0f;
    f32 y = mPosition.y;
    if ((sMiniGameMgr->mFlags & 8) == 0) height = 4.0f;
    mRiseTargetY = y + height;
    mRiseTimer.mDuration = 0x1E;
    mRiseTimer.mRate = 0.033333335f;
    mRiseTimer.mTime = 0;
    mRiseState = 0;
}
