#include "Actor/Object/ObjTurtleBulliedStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTurtleBullied.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjTurtleBullied::enterEventWait()
{

}

void ObjTurtleBullied::enterFallWater()
{
    mModelScale = 1.0f;
    playSE(sead::SafeString("SE_TurtleBullied_WATER"), NULL);
}

void ObjTurtleBullied::enterGoUpWater()
{
    sead::Vector3f toPlayer;
    f32 x;
    s32 angle;
    AnimRequest request(4, 0, false);
    mAnimator->play(&request);
    mPosition = mLakePosition;
    mModelScale = 1.0f;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    f32 toPlayerZ = toPlayer.z;
    f32 toPlayerX = toPlayer.x;
    if (toPlayerZ == 0.0f && toPlayerX == 0.0f) {
        angle = 0;
    } else if (!(toPlayerZ >= 0.0f)) {
        if (!(toPlayerX >= 0.0f)) {
            if (!(toPlayerZ <= toPlayerX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(toPlayerZ / toPlayerX);
            } else {
                angle = atanTable(toPlayerX / toPlayerZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-toPlayerZ >= toPlayerX)) {
            angle = atanTable(-toPlayerZ / toPlayerX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(toPlayerX / -toPlayerZ);
        }
    } else if (!(toPlayerX >= 0.0f)) {
        if (!(toPlayerZ >= -toPlayerX)) {
            angle = atanTable(toPlayerZ / -toPlayerX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-toPlayerX / toPlayerZ);
        }
    } else if (!(toPlayerZ >= toPlayerX)) {
        angle = 0x40000000 - atanTable(toPlayerZ / toPlayerX);
    } else {
        angle = atanTable(toPlayerX / toPlayerZ);
    }
    mAngle = angle;
}

void ObjTurtleBullied::enterStartEvent()
{

}

void ObjTurtleBullied::executeJumpReturnLake()
{
    f32 x = mPosition.x;
    mPosition.x = x + (mLakePosition.x - x) * 0.05f;
    f32 z = mPosition.z;
    mPosition.z = z + (mLakePosition.z - z) * 0.05f;
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_FallWater);
}

void ObjTurtleBullied::enterGoDownWater()
{
    AnimRequest request(6, 6, false);
    mAnimator->play(&request);
}

void ObjTurtleBullied::enterParentChase()
{
    mBody.mIsEnabled = true;
    ActorModel* model = mModel;
    model->setPriority(0x24);
}

void ObjTurtleBullied::enterJumpReturnLake()
{
    AnimRequest request(2, 0xA, false);
    mAnimator->play(&request);
    playSE(sead::SafeString("SE_TurtleBullied_JUMP"), NULL);
}
