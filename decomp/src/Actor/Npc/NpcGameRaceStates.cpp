#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameRace.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

// Ten frames after he was spoken to, the flag that he waved comes to rest, unless a race is on.
void NpcGameRace::executeNormal()
{
    u32 time = mAnimResetTimer.mTime;
    if (mAnimResetTimer.mDuration <= time) {
        if (mAnim == 4 && sMiniGameMgr->mKind != cMiniGameKind_Race) {
            playAnim(0, -1);
            mNpcFlags &= ~16;
        }
    } else {
        mAnimResetTimer.mTime = (s32)time + 1;
    }
}
