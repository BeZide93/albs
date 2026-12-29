#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Lights 1 or 2 alone, or with any other number all three.
void DemoMgr::setLightPosition(sead::Vector3f* position, s32 lights)
{
    sead::Vector3f* vector3f;
    LightMgr* sLightMgr2 = sLightMgr;
    if (sLightMgr2) {
        if (lights == 1) {
            DarkLightFollower* darkLights = sLightMgr2->mTransition->mDarkLights;
            if (darkLights) darkLights->mFlags |= 16;
            LightFollower* playerLights = sLightMgr2->mTransition->mPlayerLights;
            if (playerLights) playerLights->mFlags |= 16;
            LightMgr* sLightMgr3 = sLightMgr;
            DarkLightFollower* darkLights2 = sLightMgr3->mTransition->mDarkLights;
            if (darkLights2) {
                darkLights2->mPositions[1].x = position->x;
                darkLights2->mPositions[1].y = position->y;
                darkLights2->mPositions[1].z = position->z;
            }
            LightFollower* playerLights2 = sLightMgr3->mTransition->mPlayerLights;
            if (!playerLights2) return;
            vector3f = &playerLights2->mPositions[1];
        } else {
            DarkLightFollower* darkLights3 = sLightMgr2->mTransition->mDarkLights;
            if (lights != 2) {
                if (darkLights3) darkLights3->mFlags |= 0x30;
                LightFollower* playerLights5 = sLightMgr2->mTransition->mPlayerLights;
                if (playerLights5) playerLights5->mFlags |= 0x30;
                LightMgr* sLightMgr5 = sLightMgr;
                DarkLightFollower* darkLights5 = sLightMgr5->mTransition->mDarkLights;
                if (darkLights5) {
                    darkLights5->mPositions[2].x = position->x;
                    darkLights5->mPositions[2].y = position->y;
                    darkLights5->mPositions[2].z = position->z;
                    darkLights5->mPositions[1] = darkLights5->mPositions[2];
                    darkLights5->mPositions[0] = darkLights5->mPositions[1];
                }
                LightFollower* playerLights6 = sLightMgr5->mTransition->mPlayerLights;
                if (!playerLights6) return;
                playerLights6->mPositions[2].x = position->x;
                playerLights6->mPositions[2].y = position->y;
                playerLights6->mPositions[2].z = position->z;
                playerLights6->mPositions[1] = playerLights6->mPositions[2];
                playerLights6->mPositions[0] = playerLights6->mPositions[1];
                return;
            }
            if (darkLights3) darkLights3->mFlags |= 32;
            LightFollower* playerLights3 = sLightMgr2->mTransition->mPlayerLights;
            if (playerLights3) playerLights3->mFlags |= 32;
            LightMgr* sLightMgr4 = sLightMgr;
            DarkLightFollower* darkLights4 = sLightMgr4->mTransition->mDarkLights;
            if (darkLights4) {
                darkLights4->mPositions[2].x = position->x;
                darkLights4->mPositions[2].y = position->y;
                darkLights4->mPositions[2].z = position->z;
            }
            LightFollower* playerLights4 = sLightMgr4->mTransition->mPlayerLights;
            if (!playerLights4) return;
            vector3f = &playerLights4->mPositions[2];
        }
        vector3f->x = position->x;
        vector3f->y = position->y;
        vector3f->z = position->z;
    }
}

f32 DemoMgr::getActorFade(s32 index)
{
    DemoActor* actor = mActors[safeIndex(index, 16)];
    return actor ? actor->mFade : 1.0f;
}
