#include "Actor/Player/PlayerObject.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/LightMgr.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Dark rooms get brighter with the number of torches that burn.
void LightMgr::addLitNum(s32 num, s32 room)
{
    MapMgr* sMapMgr2 = sMapMgr;
    if (!sMapMgr2) return;
    MapRooms* rooms = sMapMgr2->mRooms;
    if (room < 0) return;
    if (rooms->mRoomNum > room) {
        MapRoom* litRoom = &rooms->mRooms[room];
        if (litRoom) {
            s32 i = 0;
            if (mTransitions.mPtrNum > 0) {
                s32 ptrNum = mTransitions.mPtrNum;
                s8 sceneEnvIndex = litRoom->mSceneEnvIndex;
                for (;;) {
                    void* transition = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
                    if (field<s16>(transition, 0x6) == sceneEnvIndex) {
                        void* transition2 = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
                        if (field<s32>(transition2, 0x20) != 0) break;
                    }
                    i++;
                    if (ptrNum <= i) goto L42;
                }
                void* transition3 = (u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL;
                if ((s32)mTransition != (s32)transition3 || mRoom == room) {
                    s32 darkLights = field<s32>((u32)ptrNum > (u32)i ? mTransitions.mPtrs[i] : NULL, 0x20);
                    field<s32>(darkLights, 0x164) += num;
                }
            }
        L42:;
            if (mAppliedRoom == room) mLitNum += num;
        }
    }
}
