#include "Field/MapEntrance.hpp"

#include "Field/MapRooms.hpp"
#include "Types.hpp"

void MapRooms::setEntrance(s32 index, StageEntrance* entrance)
{
    StageEntrance* stageEntrance = &mEntrances[index];
    stageEntrance->mPosition = entrance->mPosition;
    stageEntrance->mStartPosition = entrance->mStartPosition;
    stageEntrance->mAngle = entrance->mAngle;
    stageEntrance->mIsRestart = (u16)entrance->mIsRestart;
    stageEntrance->mRoom = (u16)entrance->mRoom;
    stageEntrance->mPlacementId = (u16)entrance->mPlacementId;
    stageEntrance->mLinkId = (u16)entrance->mLinkId;
    stageEntrance->mName = entrance->mName;
    stageEntrance->mStartPosition = entrance->mPosition;
}
