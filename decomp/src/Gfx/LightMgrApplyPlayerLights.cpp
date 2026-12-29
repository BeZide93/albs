#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void LightMgr::applyPlayerLights()
{
    s32 isDarkPlace;
    LightTransition* transition = mTransition;
    if (transition) {
        LightTransition* transition2 = sLightMgr->mTransition;
        if (transition2) {
            DarkLightFollower* darkLights = transition2->mDarkLights;
            if (darkLights && darkLights->mEntryNum != 0 && field<u8>(transition2, 0x35) != 0) goto L28;
        }
        if (sStageMgr->mLocation.mCourse != cCourse_DungeonIce) {
            isDarkPlace = 0;
            goto L17;
        }
    L28:;
        isDarkPlace = 1;
    L17:;
        LightSlot* actorSlot = transition->mSlots[3];
        LightSlot* playerSlot = transition->mSlots[0];
        s32 actorSlotIndex = actorSlot ? actorSlot->mIndex : 3;
        if (playerSlot) playerSlot = (LightSlot*)playerSlot->mIndex;
        sPlayerMgr->setLightSets((u16)(s32)playerSlot, (u16)actorSlotIndex, isDarkPlace);
        mAppliedRoom = (u8)mRoom;
        mAppliedTransition = mTransition;
    }
}
