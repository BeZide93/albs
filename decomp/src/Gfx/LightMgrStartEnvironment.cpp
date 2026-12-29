#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

bool LightMgr::startEnvironment(s32 room, s32 envIndex)
{
    mLitNum = 0;
    mRoom = room;
    mTransition = NULL;
    s32 i = 0;
    if (mTransitions.mPtrNum > 0) {
        s32 ptrNum = mTransitions.mPtrNum;
        for (;;) {
            void* transition = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
            if (field<s16>(transition, 0x6) == envIndex) break;
            i++;
            if (ptrNum <= i) goto L1C;
        }
        mTransition = (u32)ptrNum > (u32)i ? (LightTransition*)mTransitions.mPtrs[i] : NULL;
    }
L1C:;
    s32 isDarkPlace = 0;
    if (mTransition->mDarkLights) {
        StageMgr* sStageMgr2 = sStageMgr;
        isDarkPlace = sStageMgr2 && (u32)(sStageMgr2->mLocation.mCourse - 0x18) <= 2 ? 1 : 0;
    }
    u8* rendererFlags = &sWorldRenderer->mFlags;
    u8 oldFlags = *rendererFlags;
    *rendererFlags = isDarkPlace != 0 ? oldFlags | 8 : oldFlags & ~8;
    for (s32 j = 0; j < 2; j++) {
        ((EffectLight*)field<s32>(this, safeIndex(j, 2) * 4 + 0xF9C))->stop();
    }
    return true;
}
