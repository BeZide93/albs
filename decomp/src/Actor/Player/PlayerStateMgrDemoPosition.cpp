#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerStateMgr::setDemoPosition(sead::Vector3f* position, s32 angle)
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Demo) {
        PlayerState* currentState = mCurrentState;
        if (currentState) {
            field<u8>(currentState, 0x76) = 1;
            field<f32>(currentState, 0x94) = position->x;
            field<f32>(currentState, 0x98) = position->y;
            field<s32>(currentState, 0x9C) = bits(position->z);
            currentState->mTargetAngle = angle;
            return true;
        }
    }
    return false;
}
