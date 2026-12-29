#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyMedium::exitPrepareAngry(s32 next)
{
    enableContact();
    mIsAngry = true;
}

void EnemyMedium::exitSoldierMagic(s32 next)
{

}

void EnemyMedium::exitThunderMagic(s32 next)
{

}

void EnemyMedium::enterPrepareAngry()
{
    f32 x;
    disableContact();
    mAngryCameraStartAngle = 0;
    mAngryCameraAngleOffset = 0;
    mAngryEvent.mCameraMode = cBossCameraMode_Delegate;
    mAngryEvent.mCameraDelegate = (BossCameraDelegate*)&mAngryCameraDelegate;
    mAngryEvent.start(0x1E, 0x14, false);
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x2 = at->x;
    f32 y = at->y;
    mAngryCameraStartAt.z = at->z;
    mAngryCameraStartAt.x = x2;
    mAngryCameraStartAt.y = y;
    mAngryCameraAt.x = x2;
    mAngryCameraAt.y = mAngryCameraStartAt.y;
    mAngryCameraAt.z = mAngryCameraStartAt.z;
    changeCloneStates(cEnemyMediumState_Hide);
    sActorMgr->mTable.forEach((void*)&removeMediumMagic, NULL);
}

void EnemyMedium::enterSoldierMagic()
{
    sead::Vector3f from3;
    sead::Vector3f firstPosition2;
    sead::Vector3f from2;
    sead::Vector3f secondPosition;
    sead::Vector3f firstPosition;
    sead::Vector3f sideOffset;
    s32 hitWall;
    sead::Vector3f from;
    bool v;
    f32 x;
    f32 y;
    f32 z;
    s32 secondAngle;
    F3 q1;
    F3 q2;
    F3 q3;
    changeAnim(1, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(1, -1);
    if ((u8)(u16)mArgs[1] == 0) {
        s32 wall = mWallRing.findNearest(&mPosition, NULL);
        s32 next = mWallRing.getNext(wall);
        s32 v6 = mWallRing.getAngle(next);
        summonSoldier(mWallRing.getWallCenter(next), v6);
        s32 prev = mWallRing.getPrev(wall);
        s32 v9 = mWallRing.getAngle(prev);
        summonSoldier(mWallRing.getWallCenter(prev), v9);
        bool v12 = isMainAngry();
        if (v12) {
            sead::Vector3f* normal = mWallRing.getNormal(wall);
            f32 x25 = normal->x;
            y = normal->y;
            firstPosition.z = normal->z;
            secondPosition.x = 0.0f;
            firstPosition.x = x25;
            firstPosition.y = y;
            s32 v15 = angleOf(firstPosition);
            mWallRing.castRay(mWallRing.getWallCenter(wall), v15, (s32*)&secondPosition);
            s32 v18 = mWallRing.getAngle(bits(secondPosition.x));
            summonSoldier(mWallRing.getWallCenter(bits(secondPosition.x)), v18);
        }
    } else {
        sideOffset.x = 2.5f;
        sideOffset.y = 0.0f;
        sideOffset.z = 0.0f;
        if (mPosition.x > mWallRing.mCenter.x) sideOffset.x = -2.5f;
        secondPosition = *&sead::Vector3f::zero;
        f32 x37 = sead::Vector3f::zero.x;
        f32 y2 = sead::Vector3f::zero.y;
        firstPosition2.z = sead::Vector3f::zero.z;
        firstPosition2.x = x37;
        firstPosition2.y = y2;
        from = mPosition;
        s32 angle16 = mAngle;
        hitWall = 0;
        q1 = mWallRing.castRay(&from, angle16 + (s32)(s32)0x80000000, &hitWall);
        f32 x38 = q1.v[0];
        f32 x39 = q1.v[1];
        f32 x40 = q1.v[2];
        firstPosition2.x = x38;
        firstPosition2.y = x39;
        firstPosition2.z = x40;
        s32 firstAngle = mWallRing.getAngle(hitWall);
        firstPosition2.setAdd(firstPosition2, sideOffset);
        f32 centerDistance = mPosition.x - mWallRing.mCenter.x;
        if (!(centerDistance > 0.0f)) centerDistance = -centerDistance;
        sideOffset.x = -sideOffset.x;
        if (centerDistance >= 2.0f) {
            f32 y3 = mWallRing.mCenter.y;
            z = mWallRing.mCenter.z;
            from2.x = mWallRing.mCenter.x;
            from2.y = y3;
            from2.z = z;
            from2.z = mWallRing.mCenter.z < mPosition.z ? z + 2.5f : z - 2.5f;
            s32 v25 = angleOf(sideOffset);
            hitWall = 0;
            q2 = mWallRing.castRay(&from2, v25, &hitWall);
            f32 x50 = q2.v[0];
            f32 x51 = q2.v[1];
            f32 x52 = q2.v[2];
            secondPosition.x = x50;
            secondPosition.y = x51;
            secondPosition.z = x52;
            secondAngle = mWallRing.getAngle(hitWall);
        } else {
            from3 = mPosition;
            s32 angle27 = mAngle;
            hitWall = 0;
            q3 = mWallRing.castRay(&from3, angle27 + (s32)(s32)0x80000000, &hitWall);
            f32 x54 = q3.v[0];
            f32 x55 = q3.v[1];
            f32 x56 = q3.v[2];
            secondPosition.x = x54;
            secondPosition.y = x55;
            secondPosition.z = x56;
            secondAngle = mWallRing.getAngle(hitWall);
            secondPosition.setAdd(secondPosition, sideOffset);
        }
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 firstDiffX = firstPosition2.x - playerPosition->x;
        f32 firstDiffZ = firstPosition2.z - playerPosition->z;
        sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
        f32 secondDiffX = secondPosition.x - playerPosition2->x;
        f32 secondDiffZ = secondPosition.z - playerPosition2->z;
        if (!(__builtin_sqrtf(secondDiffX * secondDiffX + secondDiffZ * secondDiffZ) > __builtin_sqrtf(firstDiffX * firstDiffX + firstDiffZ * firstDiffZ))) {
            summonSoldier(&secondPosition, secondAngle);
            bool v33 = isMainAngry();
            if (v33) {
                f32 x74 = mPosition.x - mWallRing.mCenter.x;
                if (!(x74 > 0.0f)) x74 = -x74;
                if (x74 < 2.0f) summonSoldier(&firstPosition2, firstAngle);
            }
        } else {
            summonSoldier(&firstPosition2, firstAngle);
            bool v39 = isMainAngry();
            if (v39) {
                f32 x87 = mPosition.x - mWallRing.mCenter.x;
                if (!(x87 > 0.0f)) x87 = -x87;
                if (x87 < 2.0f) summonSoldier(&secondPosition, secondAngle);
            }
        }
    }
    mStateTimer.mDuration = 0x5A;
    mStateTimer.mRate = 0.011111111f;
    mStateTimer.mTime = 0;
    mSummonTimer.mDuration = 0x14;
    mSummonTimer.mRate = 0.05f;
    mSummonTimer.mTime = 0;
}

void EnemyMedium::enterThunderMagic()
{
    s32 b4050;
    s32 b3050;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b2038;
    s32 b105c;
    s32 b1050;
    sead::Vector3f vector;
    s32 b1038;
    s32 b5c;
    s32 b58;
    s32 b50;
    s32 b44;
    s32 b38;
    s32 b34;
    s32 frames;
    f32 rate;
    EnemyMediumStick* stick;
    s32 v12;
    sead::Vector3f* vector3f4;
    s32 v21;
    f32 y;
    f32 z;
    mStateTimer.mDuration = 0xB4;
    mStateTimer.mRate = 0.0055555557f;
    mStateTimer.mTime = 0;
    if ((u8)(u16)mArgs[1] != 0) {
        frames = 0x5A;
        rate = 0.011111111f;
    } else {
        frames = 0x14;
        rate = 0.05f;
    }
    mThunderTimer.mDuration = frames;
    mThunderTimer.mRate = rate;
    mThunderTimer.mTime = 0;
    s32 wall = mWallRing.findNearest(&mPosition, NULL);
    bool isStrong = isMainAngry();
    if (isStrong) {
        if ((u8)(u16)mArgs[1] == 0) {
            s32 prev = mWallRing.getPrev(wall);
            s32 next = mWallRing.getNext(wall);
            sead::Vector3f* vector3f = mWallRing.getWallCenter(next);
            b50 = mWallRing.getAngle(next);
            s32 v6 = (u8)(u16)mArgs[1] != 0 ? 1 : 0;
            b44 = mId;
            requestMediumThunder(vector3f, &b50, &b44, v6, false);
            sead::Vector3f* vector3f2 = mWallRing.getWallCenter(prev);
            b1050 = mWallRing.getAngle(prev);
            s32 v9 = (u8)(u16)mArgs[1] != 0 ? 1 : 0;
            b5c = mId;
            requestMediumThunder(vector3f2, &b1050, &b5c, v9, false);
            v12 = 1;
            changeAnim(v12, -1, 0);
            stick = mStick;
            if (stick) goto LA7;
        } else {
            f32 x22 = mPosition.x - mWallRing.mCenter.x;
            if (!(x22 > 0.0f)) x22 = -x22;
            if (x22 >= 2.0f) {
                vector.x = 1.0f;
                vector.y = 0.0f;
                vector.z = 0.0f;
                if (mPosition.x < mWallRing.mCenter.x) vector.x = -1.0f;
                vector3.x = 0.0f;
                mWallRing.castRay(&mPosition, angleOf(vector), (s32*)&vector3);
                sead::Vector3f* vector3f3 = mWallRing.getWallCenter(bits(vector3.x));
                b38 = mWallRing.getAngle(bits(vector3.x));
                s32 v18 = (u8)(u16)mArgs[1] != 0 ? 1 : 0;
                b3050 = mId;
                requestMediumThunder(vector3f3, &b38, &b3050, v18, false);
                goto LD1;
            }
            sead::Vector3f* wallCenter6 = mWallRing.getWallCenter(wall);
            f32 x46 = wallCenter6->x;
            y = wallCenter6->y;
            z = wallCenter6->z;
            s32 v28 = mWallRing.getAngle(wall);
            vector2.y = y;
            vector2.z = z;
            vector3.x = x46;
            vector3.y = y;
            vector3.z = z;
            vector2.x = x46 + 1.5f;
            vector3.x = x46 - 1.5f;
            b1038 = v28;
            s32 v29 = (u8)(u16)mArgs[1] != 0 ? 1 : 0;
            b34 = mId;
            requestMediumThunder(&vector2, &b1038, &b34, v29, false);
            b58 = v28;
            s32 v32 = (u8)(u16)mArgs[1] != 0 ? 1 : 0;
            b2038 = mId;
            requestMediumThunder(&vector3, &b58, &b2038, v32, false);
            changeAnim(1, -1, 0);
            EnemyMediumStick* stick2 = mStick;
            if (stick2) stick2->changeAnim(1, -1);
        }
        return;
    }
LD1:;
    if ((u8)(u16)mArgs[1] == 0) {
        vector3f4 = mWallRing.getWallCenter(wall);
        b4050 = mWallRing.getAngle(wall);
        if ((u8)(u16)mArgs[1] != 0) goto LF1;
    } else {
        vector3f4 = mWallRing.getWallCenter(wall);
        b4050 = mWallRing.getAngle(wall);
        if ((u8)(u16)mArgs[1] != 0) goto LF1;
    }
    v21 = 0;
    goto LF4;
LF1:;
    v21 = 1;
LF4:;
    b105c = mId;
    requestMediumThunder(vector3f4, &b4050, &b105c, v21, false);
    v12 = 1;
    changeAnim(v12, -1, 0);
    stick = mStick;
    if (!stick) return;
LA7:;
    stick->changeAnim(v12, -1);
}

void EnemyMedium::executeChantSoldierMagic()
{
    if (!isAnimEnd()) {
        applyGravity(&mVelocity.y, true, getGravity());
        return;
    }
    mStateMachine.change(0x11);
}

void EnemyMedium::executeChantThunderMagic()
{
    if (!isAnimEnd()) {
        applyGravity(&mVelocity.y, true, getGravity());
        return;
    }
    mStateMachine.change(0xF);
}

void EnemyMedium::executeStartEventEndWait()
{
    if (isFlagOn(0)) mStateMachine.change(2);
}
