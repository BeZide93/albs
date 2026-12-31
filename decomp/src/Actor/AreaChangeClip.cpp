#include "Actor/AreaChangeClip.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapRooms.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaChangeClip::onPlayerTouch()
{
    sead::Vector3f direction2;
    RoomExit entrance;
    sead::Vector3f direction;
    f32 x;
    f32 y;
    f32 z;
    if (!isBlocked()) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        entrance.mPosition.x = 0.0f;
        entrance.mPosition.y = 0.0f;
        entrance.mPosition.z = 0.0f;
        field<f32>(&entrance, 0xC) = 0.0f;
        field<f32>(&entrance, 0x10) = 0.0f;
        field<f32>(&entrance, 0x14) = 0.0f;
        entrance.unk1C = 0;
        entrance.unk20 = -1;
        entrance.mAngle = 0;
        entrance.mRoom = -1;
        entrance.unk22 = -1;
        entrance.unk24 = 0;
        direction.setSub(mPosition, *sPlayerMgr2->mPlayerPosition);
        s32 i = 0;
        f32 x9 = direction.x;
        y = direction.y;
        z = direction.z;
        for (;;) {
            s16 links = mLinks[i * 3];
            if (links > 0 && sMapMgr->getEntrance((StageEntrance*)&entrance, links)) {
                direction2.setSub(*(sead::Vector3f*)&entrance, mPosition);
                if (0.0f <= x9 * direction2.x + y * direction2.y + z * direction2.z) break;
            }
            i++;
            if (i >= 0x60) return;
        }
        sPlayerMgr2->setNextRoom(&entrance, &mPosition);
    }
}

AreaChangeClip::~AreaChangeClip()
{

}

void PlayerMgr::setNextRoom(RoomExit* exit, sead::Vector3f* position)
{
    mStateMgr->setNextRoom(exit, position);
}

sead::SafeString* AreaChangeClip::getEventPlayerName()
{
    return &sEmptyString;
}

bool MapRooms::getEntrance(StageEntrance* outEntrance, s32 placementId)
{
    if (outEntrance) {
        s32 i = 0;
        while (mEntrances[i].mPlacementId != placementId) {
            i++;
            if (i == 64) return false;
        }
        StageEntrance* stageEntrance = &mEntrances[i];
        outEntrance->mPosition = stageEntrance->mPosition;
        outEntrance->mStartPosition = stageEntrance->mStartPosition;
        outEntrance->mAngle = stageEntrance->mAngle;
        outEntrance->mIsRestart = (u16)stageEntrance->mIsRestart;
        outEntrance->mRoom = (u16)stageEntrance->mRoom;
        outEntrance->mPlacementId = (u16)stageEntrance->mPlacementId;
        outEntrance->mLinkId = (u16)stageEntrance->mLinkId;
        outEntrance->mName = stageEntrance->mName;
        return true;
    }
    return false;
}

bool MapMgr::getEntrance(StageEntrance* outEntrance, s32 placementId)
{
    MapRooms* rooms = mRooms;
    if (!rooms) return (s32)rooms;
    return rooms->getEntrance(outEntrance, placementId);
}
