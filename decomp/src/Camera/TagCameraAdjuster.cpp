#include "Camera/TagCameraAdjuster.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AreaSwitchBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void TagCameraAdjuster::postCalc(s32 result)
{
    if (!mHasArea) {
        if (mIsLinkedToArea) goto L3C;
    } else {
        Actor* actor = sActorMgr->mTable.findById(mAreaId);
        AreaSwitchBase* areaSwitchBase = sead::DynamicCast<AreaSwitchBase>(actor);
        if (!areaSwitchBase) goto L3C;
        bool isPlayerInside = areaSwitchBase->mIsPlayerInside;
        mHasPlayerEntered = !isPlayerInside || mWasPlayerInside == isPlayerInside ? 0 : 1;
        mWasPlayerInside = isPlayerInside;
        if (!isPlayerInside) goto L3C;
    }
    sCameraMgr->mCamera->addFocus(&mStartPosition, 1);
L3C:;
    ActorBase::postCalc(result);
}

void TagCameraAdjuster::calc()
{
    if (mIsLinkedToArea && !mHasArea) {
        for (s32 i = 0; i < 0x60; i++) {
            s32 linkIndex = i * 3;
            if (mLinks[linkIndex] <= 0) break;
            ActorBase* area = sActorMgr->mTable.findByPlacementId(mLinks[linkIndex], 0);
            if (area) {
                mAreaId = area->mId;
                mHasArea = true;
            }
        }
    }
}

TagCameraAdjuster::~TagCameraAdjuster()
{

}
