#include "Actor/Object/MapFloatRoom.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

void MapFloatRoom::postCalc(s32 result)
{
    if (mIsAppeared) {
        bool v = isRoomShown();
        mCollisionBody->mIsEnabled = v;
        mModel->setVisible(v);
        if (mKind == 0 && isFlagOn(1)) mIsDead = true;
    }
    MapPartsMoveBase::postCalc(result);
}

MapFloatRoom::~MapFloatRoom()
{

}

bool MapFloatRoom::isRoomShown()
{
    return sMapMgr->isRoomShown(mRoom);
}

bool MapMgr::isRoomShown(s32 room)
{
    if (room >= 0) {
        MapRooms* rooms = mRooms;
        if (rooms) {
            if (rooms->mRoomNum == 0) return true;
            s16 currentRoom = rooms->mCurrentRoom;
            MapRoom* currentMapRoom = currentRoom < 0 ? NULL : &rooms->mRooms[currentRoom];
            MapRoom* otherMapRoom = &rooms->mRooms[room];
            if (currentMapRoom->mIndex == otherMapRoom->mIndex || otherMapRoom->mStateMachine.mState >= 1) return true;
        }
        return false;
    }
    return true;
}
