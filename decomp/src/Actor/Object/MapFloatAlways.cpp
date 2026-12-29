#include "Actor/Object/MapFloatAlways.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Types.hpp"

void MapFloatAlways::postCalc(s32 result)
{
    if (mIsAppeared) updateAlpha();
    MapPartsMoveBase::postCalc(result);
}

// Fades from 5 to 10 units above the player; one that rests in the player's room stays opaque.
void MapFloatAlways::updateAlpha()
{
    f32 y;
    if (unk476 != 0) return;
    mModel->mAlpha = 1.0f;
    RailMover* railMover = mRailMover;
    if (railMover) {
        s8 state = railMover->mStateMachine.mState;
        if (state != 1 && state != 2 && !railMover->mIsTriggerMoving) {
            MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
            if (currentMapRoom) {
                f32 positionX = mPosition.x;
                if (currentMapRoom->mMinX <= positionX && currentMapRoom->mMax.x >= positionX) {
                    y = mPosition.y;
                    if (currentMapRoom->mFloorHeight <= y && currentMapRoom->mMax.y >= y) {
                        f32 z = mPosition.z;
                        if (currentMapRoom->mMinZ <= z && currentMapRoom->mMax.z >= z) {
                            ActorModel* model = mModel;
                            model->setDrawAlpha(0, 1.0f);
                            return;
                        }
                    }
                }
            }
        }
    }
    f32 alpha = 1.0f;
    f32 height = mPosition.y - sPlayerMgr->mPlayerPosition->y;
    if (height > 5.0f) {
        f32 fade = (height - 5.0f) * 0.2f;
        if (fade < 0.0f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        alpha = 1.0f - fade;
    }
    ActorModel* model2 = mModel;
    model2->setDrawAlpha(0, alpha);
}

MapFloatAlways::~MapFloatAlways()
{

}
