#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumAnim.hpp"
#include "Actor/Boss/EnemyMediumState.hpp"
#include "Actor/Boss/EnemyMediumStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/Enemy/EnemyMediumStick.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

extern u8 data_00697E34[];

void EnemyMedium::summonSoldier(sead::Vector3f* position, s32 angle)
{
    s32 b24;
    s32 b20[3];
    s32 b14;
    b20[1] = (s32)this;
    b20[2] = (s32)position;
    b14 = angle;
    s32 v = 0;
    if ((u8)(u16)mArgs[1] != 0 && isMainAngry()) v = 1;
    b20[0] = 0;
    b24 = mId;
    requestMediumSummons(position, &b14, &b24, v, false, (s32*)b20, false);
}

void EnemyMedium::exitChantFireMagic(s32 next)
{
    enableContact();
}

void EnemyMedium::enterChantFireMagic()
{
    playAnimAt(cEnemyMediumAnim_Magic, -1, 0.0f);
    enableContact();
}

void EnemyMedium::executeWallWaitForWallOut()
{
    s32 v = (u8)(u16)mArgs[1];
    if (((u32)v < 4 && (u32)v >= 2 && v - 2 >= 0) || !areClonesInState(cEnemyMediumState_WallWaitForWallOut)) return;
    mStateMachine.change(0xB);
    changeCloneStates(cEnemyMediumState_WallOut);
}

bool EnemyMedium::areClonesInState(EnemyMediumState state)
{
    for (s32 i = 0; (u32)i < 2; i++) {
        EnemyMedium* clone = getClone(i);
        if (clone) {
            s8 cloneState = clone->mStateMachine.mState;
            if (cloneState != state && cloneState != 0x16) return false;
        }
    }
    return true;
}

void EnemyMedium::exitEndEventEndWait(s32 next)
{
    mAttacksNext = false;
    enableContact();
    sSoundMgr->playLocationBgm_004EB908(0xB4, true);
}

void EnemyMedium::enterEndEventEndWait()
{
    changeAnim(9, -1, 0);
    EnemyMediumStick* stick = mStick;
    if (stick) stick->changeAnim(9, -1);
    if ((u8)(u16)mArgs[1] == 0) setFlag(1, true);
    sActorMgr->mTable.forEach((void*)&removeMediumMagic, NULL);
    disableContact();
}

// Sends the main one and both clones to three walls that are two apart, each the shorter way.
void EnemyMedium::executeWallWaitForWallMove()
{
    s32 filter[2];
    s32 stops[3];
    s32 sMediumWallStops4;
    s32 v = (u8)(u16)mArgs[1];
    if ((u32)v >= 4 || (u32)v < 2 || v - 2 < 0) {
        field<s32>(filter, 0x0) = (s32)data_00697E34;
        if (sActorMgr->mTable.countIf(filter) == 0 && !isMagicActive() && areClonesInState(cEnemyMediumState_WallWaitForWallMove)) {
            u32 firstStop = getRandom()->getU32(6);
            s32 sMediumWallStops2 = 0;
            s32 firstWall = sMediumWallStops[firstStop];
            s32 stop = 0;
            stops[0] = firstWall;
            while (sMediumWallStops[stop] != firstWall) {
                stop++;
                if (stop < 6) continue;
            L3F:;
                sMediumWallStops4 = sMediumWallStops2;
            L40:;
                stops[1] = sMediumWallStops4;
                for (s32 i = 0; i < 6; i++) {
                    if (sMediumWallStops[i] == firstWall) {
                        if (i < 0) break;
                        s32 v8 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)(i + 4))) >> 32) >> 2;
                        sMediumWallStops2 = sMediumWallStops[i + v8 * -6 + 4];
                        break;
                    }
                }
                stops[2] = sMediumWallStops2;
                u32 choice = getRandom()->getU32(3);
                for (;;) {
                    s32 exitWall = mExitWall;
                    if (exitWall < 0 || stops[choice] != exitWall) break;
                    choice = getRandom()->getU32(3);
                }
                s32 mainTarget = stops[choice];
                s32 mainWall = mWallRing.findNearest(&mWallTarget, NULL);
                s32 backwardNum = mWallRing.countBackward(mainWall, mainTarget);
                if ((u32)backwardNum < (u32)mWallRing.countForward(mainWall, mainTarget)) {
                    mWallSpeed = -0.175f;
                } else {
                    mWallSpeed = 0.175f;
                }
                mMoveTargetWall = mainTarget;
                mStateMachine.change(0xA);
                s32 j = 0;
                for (;;) {
                    EnemyMedium* clone = getClone(j);
                    if (clone) {
                        s32 cloneChoice = (s32)(choice + j) + 1;
                        s32 v17 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)cloneChoice)) >> 32) >> 1;
                        s32 cloneTarget = stops[cloneChoice + v17 * -3];
                        field<s32>(filter, 0x4) = (s32)&clone->mWallRing;
                        s32 cloneWall = clone->mWallRing.findNearest(&clone->mWallTarget, NULL);
                        field<s32>(filter, 0x0) = cloneWall;
                        s32 cloneBackwardNum = ((WallRing*)field<s32>(filter, 0x4))->countBackward(cloneWall, cloneTarget);
                        if ((u32)cloneBackwardNum < (u32)((WallRing*)field<s32>(filter, 0x4))->countForward(field<s32>(filter, 0x0), cloneTarget)) {
                            clone->mWallSpeed = -0.175f;
                        } else {
                            clone->mWallSpeed = 0.175f;
                        }
                        clone->mMoveTargetWall = cloneTarget;
                        clone->mStateMachine.change(0xA);
                    }
                    j++;
                    if ((u32)j >= 2) return;
                }
            }
            if (stop < 0) goto L3F;
            s32 v7 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)(stop + 2))) >> 32) >> 2;
            sMediumWallStops4 = sMediumWallStops[stop + v7 * -6 + 2];
            goto L40;
        }
    }
}

// Goes along the wall to the neighbor that is farther from the player.
bool EnemyMedium::startWallMove(bool isForced)
{
    f32 x;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 wall = mWallRing.findNearest(&mWallTarget, NULL);
    sead::Vector3f* wallCenter = mWallRing.getWallCenter(wall);
    f32 diffX = wallCenter->x - playerPosition->x;
    f32 diffZ = wallCenter->z - playerPosition->z;
    if (isForced || __builtin_sqrtf(diffX * diffX + diffZ * diffZ) < 7.5f) {
        sead::Vector3f* wallCenter3 = mWallRing.getWallCenter(mWallRing.getNext(wall));
        f32 nextDiffX = wallCenter3->x - playerPosition->x;
        f32 nextDiffZ = wallCenter3->z - playerPosition->z;
        f32 nextDistance = __builtin_sqrtf(nextDiffX * nextDiffX + nextDiffZ * nextDiffZ);
        sead::Vector3f* wallCenter5 = mWallRing.getWallCenter(mWallRing.getPrev(wall));
        f32 prevDiffX = wallCenter5->x - playerPosition->x;
        f32 prevDiffZ = wallCenter5->z - playerPosition->z;
        f32 prevDistance = __builtin_sqrtf(prevDiffX * prevDiffX + prevDiffZ * prevDiffZ);
        if (!isForced) {
            f32 difference = nextDistance - prevDistance;
            if (!(difference > 0.0f)) difference = -difference;
            if (difference < 1.2f) return false;
        }
        if (!(nextDistance < prevDistance)) {
            mWallSpeed = 0.175f;
            mMoveTargetWall = mWallRing.getNext(wall);
            while (mWallRing.isGap(mMoveTargetWall)) {
                mMoveTargetWall = mWallRing.getNext(mMoveTargetWall);
            }
        } else {
            mWallSpeed = -0.175f;
            mMoveTargetWall = mWallRing.getPrev(wall);
            while (mWallRing.isGap(mMoveTargetWall)) {
                mMoveTargetWall = mWallRing.getPrev(mMoveTargetWall);
            }
        }
        mAttacksNext = false;
        mStateMachine.change(0xA);
        return true;
    }
    return false;
}

void EnemyMedium::exitChantSoldierMagic(s32 next)
{
    enableContact();
}

void EnemyMedium::exitChantThunderMagic(s32 next)
{
    enableContact();
}

void EnemyMedium::exitStartEventEndWait(s32 next)
{
    mAttacksNext = false;
}

void EnemyMedium::enterChantSoldierMagic()
{
    playAnimAt(cEnemyMediumAnim_Magic, -1, 0.0f);
    enableContact();
}

void EnemyMedium::enterChantThunderMagic()
{
    playAnimAt(cEnemyMediumAnim_Magic, -1, 0.0f);
    enableContact();
}
