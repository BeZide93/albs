#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

// Only in the attraction whose water rises: a player below the surface is put on it and swims.
bool PlayerStateMgr::swimAtHeight(f32 height)
{
    sead::Vector3f position;
    StageMgr* stageMgr = sStageMgr;
    if (stageMgr->mLocation.mCourse == cCourse_AttractionLight && stageMgr->mLocation.mStage == 1) {
        PlayerObject* player = mPlayer;
        if (bits(player->mWallInfo.mScale) == 0x3F800000 && (u16)mState != 0x3F) {
            f32 x = player->mPosition.x;
            f32 y = player->mPosition.y;
            position.z = player->mPosition.z;
            position.x = x;
            position.y = y;
            position.y = height;
            PlayerObject* swimmer = mPlayer;
            swimmer->setPosition(&position, swimmer->mAngle);
            mCurrentState->changeState(cPlayerState_SwimWait);
            return false;
        }
    }
    return false;
}
