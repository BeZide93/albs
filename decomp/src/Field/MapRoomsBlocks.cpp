#include "Field/MapRoomsBlocks.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/StageLoad.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

MassBlock* findMassBlock(MapRooms* room, s32 id)
{
    MassBlock** p = room->mMassBlocks.ptrs();
    MassBlock** end = &p[room->mMassBlocks.mPtrNum];
    if (p != end) {
        while (field<s32>(*p, 0x0) != id) {
            p = &p[1];
            if (p == end) return NULL;
        }
        return *p;
    }
    return NULL;
}

void MapRooms::addMassBlock(MassBlock* block)
{
    mMassBlocks.pushBack(block);
}

// Lets the rooms go that are not seen from the new one: they fade out or are gone at once.
void MapRooms::hideOldRooms(bool fadesOut)
{
    s32 shownRooms = (s32)((u8*)this + (s16)(u16)mCurrentRoom * (s16)0x143 * 4 + 0x1B40);
    for (s32 i = 0; mRoomNum > i; i++) {
        if (mCurrentRoom != i) {
            s32 shownRoomNum = field<s32>(shownRooms, 0x0);
            for (s32 j = 0; shownRoomNum > j; j++) {
                s32 shownRoom = (u32)shownRoomNum > (u32)j ? field<s32>(field<s32>(shownRooms, 0x8), j * 4) : 0;
                if (field<s32>(shownRoom, 0x3C0) == i) goto L7C;
            }
            MapRoom* mapRoom = &mRooms[i];
            if (mapRoom->mHasActors) {
                s8 state = mapRoom->mStateMachine.mState;
                s32 newState = fadesOut ? 3 : 4;
                if (state != -1) {
                    StateMachine<MapRoom>::Exit* exit = mapRoom->mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v5 = field<s32>(exit, state * 8 + 0x4);
                        if ((v5 & 1) == 0 || v5 == 0) goto L49;
                    }
                    (mapRoom->mStateMachine.mOwner->*exit[state])(newState);
                }
            L49:;
                EventPlayer* events = mapRoom->mStateMachine.mEvents;
                s32 prevState = (u8)mapRoom->mStateMachine.mState;
                mapRoom->mStateMachine.mState = newState;
                mapRoom->mStateMachine.mTimer = 0;
                mapRoom->mStateMachine.mPrevState = prevState;
                if (events) {
                    s8 state3 = mapRoom->mStateMachine.mState;
                    const char* stateName = ((u32)field<s32>(mapRoom, 0x2E8) <= (u32)state3 ? (sead::SafeString*)field<s32>(mapRoom, 0x2EC) : (sead::SafeString*)(field<s32>(mapRoom, 0x2EC) + state3 * 0x24))->cstr();
                    mapRoom->mStateMachine.mEvents->start(stateName);
                }
                s8 state4 = mapRoom->mStateMachine.mState;
                StateMachine<MapRoom>::Enter* enter = mapRoom->mStateMachine.mEnter;
                if (field<s32>(enter, state4 * 8) == 0) {
                    s32 v10 = field<s32>(enter, state4 * 8 + 0x4);
                    if ((v10 & 1) == 0 || v10 == 0) goto L7C;
                }
                (mapRoom->mStateMachine.mOwner->*enter[state4])();
            }
        }
    L7C:;
    }
    s16 currentRoom = mCurrentRoom;
    if (currentRoom >= 0) {
        StageMgr* sStageMgr2 = sStageMgr;
        Course course = sStageMgr2->mLocation.mCourse;
        s32 prevRoom = (s32)((u8*)this + (s16)(u16)mPrevRoom * (s16)0x143 * 4 + 0x183C);
        MapRoom* mapRoom2 = &mRooms[currentRoom];
        if ((u32)(course - 9) <= 0xC && course != cCourse_DungeonHera && course != cCourse_DungeonIce && course != cCourse_DungeonGanon) sMapMgr->updateRecentStages(mapRoom2->mParam.mArgs[2], false);
        s16 floor = mapRoom2->mParam.mArgs[1];
        if (field<s16>(prevRoom, 0x46) != floor) {
            Course course2 = sStageMgr2->mLocation.mCourse;
            if (course2 == cCourse_DungeonHera || course2 == cCourse_DungeonIce || course2 == cCourse_DungeonGanon) destroyActorsOnFarFloors(floor);
        }
    }
    MenuMgr* sMenuMgr2 = sMenuMgr;
    if (!sMenuMgr2) return;
    sMenuMgr2->updateDungeonMapMask();
}
