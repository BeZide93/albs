#include "Actor/Boss/ObjMediumFire.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyMedium.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumFireKind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/WallRingRay.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/HitAttr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

extern u8 data_006A1F60[];

void ObjMediumFire::executeAppear()
{
    s32 b208c[3];
    sead::Matrix34f matrix2;
    sead::Vector3f vector2;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    s32 effect[2];
    s32 b70[3];
    f32 z;
    f32 x;
    f32 y;
    s32 burntNum = 0;
    u32 timer = mStateMachine.mTimer;
    s16 args = mArgs[0];
    s32 burnFrames = args == 0 ? 0x64 : (args == 2 ? 0x46 : 0x3C);
    for (s32 j = 0; j < mFireNum; j++) {
        s32* p = &mShowFrames[safeIndex(j, 32)];
        s32 v2 = j;
        if (*p + burnFrames >= (s32)timer) {
            s32* p2 = &mShowFrames[((u32)v2 < 32 ? j : 0)];
            if (*p2 < (s32)timer) {
                s32* p3 = &mIgniteFrames[safeIndex(j, 32)];
                if (*p3 >= (s32)timer) {
                    bool* p4 = &mIsShown[safeIndex(j, 32)];
                    if (!*p4) {
                        sead::Vector3f* vector3f = &mPositions[safeIndex(j, 32)];
                        x = vector3f->x;
                        y = vector3f->y;
                        xlink::HandleELink* handleELink = &mEffects[0];
                        matrix.m[1][0] = vector3f->z;
                        matrix.m[0][2] = x;
                        matrix.m[0][3] = y;
                        s32* p5 = &mAngles[0];
                        if ((u32)j < 32) {
                            handleELink = &handleELink[j];
                            p5 = &p5[j];
                        }
                        matrix.m[0][3] = y + 1.0f;
                        matrix.m[1][1] = flt((s32)&matrix.m[0][2]);
                        s32* p6 = p5;
                        xlink::HandleELink* handleELink2 = handleELink;
                        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                        xlink::HandleELink* handleELink3 = handleELink;
                        ((xlink::HandleELink*)effect)->mEvent = (xlink::EventELink*)"FireSt";
                        if (!effects) {
                            handleELink->mEvent = NULL;
                            handleELink3->mId = 0;
                        } else {
                            xlink::EventELink* event = handleELink->mEvent;
                            if (event && event->mId == handleELink->mId) event->fade();
                            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&vector2, mEventPlayer.mEffects, (const char*)((xlink::HandleELink*)effect)->mEvent);
                            s32 y2 = bits(vector2.y);
                            handleELink3->mEvent = (xlink::EventELink*)bits(vector2.x);
                            handleELink3->mId = y2;
                        }
                        makeVector(&vector, *p6, 0.1f);
                        vector.y = 0.0f;
                        vector.setAdd(vector, *(sead::Vector3f*)bits(matrix.m[1][1]));
                        s32 p62 = *p6;
                        b70[2] = 0;
                        b70[0] = 0;
                        b70[1] = p62;
                        makeMatrixXYZ(&matrix2, (s32*)b70, &vector);
                        xlink::EventELink* event2 = handleELink2->mEvent;
                        if (event2 && event2->mId == handleELink2->mId) event2->setMatrix(&matrix2);
                        playSEAt("SE_Medium_MAGIC_FIRE_PRE", &vector, NULL);
                        mIsShown[safeIndex(j, 32)] = true;
                    }
                } else {
                    s32 v14 = j;
                    bool* p7 = &mIsLit[safeIndex(j, 32)];
                    if (!*p7) {
                        xlink::HandleELink* handleELink4 = &mEffects[((u32)v14 < 32 ? j : 0)];
                        mColliders[((u32)v14 < 32 ? j : 0)]->mIsEnabled = true;
                        xlink::EventELink* event3 = handleELink4->mEvent;
                        if (event3 && event3->mId == handleELink4->mId) {
                            nw::eft::EmitterSet* emitterSet = event3->mEffect.mEmitterSet;
                            if (emitterSet && event3->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                            event3->mFlags &= ~4;
                            event3->mFlags |= 8;
                        }
                        sead::Vector3f* vector3f2 = &mPositions[safeIndex(j, 32)];
                        z = vector3f2->z;
                        f32 x26 = vector3f2->y;
                        vector2.x = vector3f2->x;
                        vector2.z = z;
                        s32 id = 0;
                        vector2.y = x26 + 1.0f;
                        s32* p8 = &mAngles[safeIndex(j, 32)];
                        xlink::EventELink* eventELink = (xlink::EventELink*)id;
                        xlink::UserInstanceELink* effects2 = mEventPlayer.mEffects;
                        if (effects2) {
                            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects2, "Fire");
                            id = ((xlink::HandleELink*)effect)->mId;
                            eventELink = ((xlink::HandleELink*)effect)->mEvent;
                        }
                        s32 p82 = *p8;
                        b208c[2] = 0;
                        b208c[0] = 0;
                        b208c[1] = p82;
                        makeMatrixXYZ(&matrix, (s32*)b208c, &vector2);
                        if (eventELink && eventELink->mId == id) eventELink->setMatrix(&matrix);
                        playSEAt("SE_Medium_MAGIC_FIRE", &vector2, NULL);
                        if ((u16)mArgs[0] == 2) spawnMediumGanonFireObj(&vector2, mAngles[safeIndex(j, 32)], mParentId, mArgs[2]);
                        mIsLit[safeIndex(j, 32)] = true;
                    }
                    if ((u16)mArgs[0] == 2) {
                        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                        bool v25 = sPlayerMgr2->isPlayerScaled();
                        if (v25) {
                            sead::Vector3f* vector3f3 = Actor::getPlayerPosition();
                            sead::Vector3f* vector3f4 = &mPositions[safeIndex(j, 32)];
                            f32 x47 = vector3f3->x - vector3f4->x;
                            f32 x48 = vector3f3->y - vector3f4->y;
                            f32 x49 = vector3f3->z - vector3f4->z;
                            if (x47 * x47 + x48 * x48 + x49 * x49 < 2.25f) sPlayerMgr2->forceOutOfWall(-8);
                        }
                    }
                    f32* p9 = &mLengths[safeIndex(j, 32)];
                    f32* p10 = &mLengths[safeIndex(j, 32)];
                    *p9 += mLengthStep;
                    f32 maxLength = mMaxLength;
                    if (*p10 > maxLength) *p10 = maxLength;
                }
            }
        } else {
            burntNum++;
            mColliders[safeIndex(j, 32)]->mIsEnabled = false;
            if (burntNum == mFireNum) {
                s8 state = mStateMachine.mState;
                if (state != -1) {
                    StateMachine<ObjMediumFire>::Exit* exit = mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v28 = field<s32>(exit, state * 8 + 0x4);
                        if ((v28 & 1) == 0 || v28 == 0) goto L55;
                    }
                    (mStateMachine.mOwner->*exit[state])(1);
                }
            L55:;
                EventPlayer* events = mStateMachine.mEvents;
                s32 state2 = (u8)mStateMachine.mState;
                mStateMachine.mState = 1;
                mStateMachine.mTimer = 0;
                mStateMachine.mPrevState = state2;
                if (events) {
                    s32 v31 = field<s32>(this, 0x418);
                    if ((u32)field<s32>(this, 0x414) > 1) v31 += 0x24;
                    const char* p11 = ((sead::SafeString*)v31)->cstr();
                    new (&vector2) sead::SafeString(p11);
                    mStateMachine.mEvents->start(p11);
                }
                s8 state3 = mStateMachine.mState;
                StateMachine<ObjMediumFire>::Enter* enter = mStateMachine.mEnter;
                if (field<s32>(enter, state3 * 8) == 0) {
                    s32 v34 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v34 & 1) == 0 || v34 == 0) goto L19F;
                }
                (mStateMachine.mOwner->*enter[state3])();
            }
        }
    L19F:;
    }
}

bool isAnyMediumFireActive(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 b8[1];
    field<s32>(b8, 0x0) = a3;
    field<s32>(b8, 0x0) = (s32)data_006A1F60;
    s32 v = sActorMgr->mTable.countIf(b8);
    if (v != 0) v = 1;
    return v;
}

// Puts the next pillar one step further and says how far it is past the end.
f32 ObjMediumFire::placeNext(sead::Vector3f* position, sead::Vector3f* prev, sead::Vector3f* end, sead::Vector3f* step)
{
    sead::Vector3f direction;
    sead::Vector3f ahead;
    f32 overshoot;
    f32 z4;
    f32 z5;
    f32 z;
    if (step->x == 0.0f) {
        overshoot = 0.0f;
        if (step->y == overshoot && step->z == overshoot) {
            *position = *prev;
            return overshoot;
        }
    }
    position->setAdd(*prev, *step);
    calcStep(&direction, prev, end->x, end->y, end->z, 1.0f);
    ahead.setAdd(*position, direction);
    overshoot = 0.0f;
    f32 x14 = direction.x;
    f32 x15 = x14;
    if (!(x14 > overshoot)) x15 = -x15;
    if (!(x15 > overshoot)) {
        z = direction.z;
        if (overshoot < z) {
            f32 z2 = end->z;
            f32 z3 = ahead.z;
            if (z3 > z2) {
                overshoot = z3 - z2;
                return overshoot;
            }
        }
        if (!(z < overshoot)) return overshoot;
        z4 = end->z;
        z5 = ahead.z;
        if (!(z5 < z4)) return overshoot;
    } else {
        if (x14 > overshoot) {
            f32 x16 = end->x;
            f32 x17 = ahead.x;
            if (x17 > x16) {
                overshoot = x17 - x16;
                return overshoot;
            }
        }
        if (!(x14 < overshoot)) return overshoot;
        z4 = end->x;
        z5 = ahead.x;
        if (!(z5 < z4)) return overshoot;
    }
    overshoot = z4 - z5;
    return overshoot;
}

void ObjMediumFire::enterErase()
{

}

void ObjMediumFire::enterAppear()
{

}

void ObjMediumFire::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateShapes();
}

void ObjMediumFire::updateShapes()
{
    f32 b54;
    f32 b50;
    sead::Vector3f vector;
    f32 x;
    for (s32 i = 0; mFireNum > i; i++) {
        CollisionShapeOrientedBox* shapes = mShapes[safeIndex(i, 32)];
        sinCos(&b54, &b50, mAngles[safeIndex(i, 32)] + (s32)(s32)0x80000000);
        f32 x5 = b54;
        f32 x6 = b50;
        shapes->mRotation.m[1][1] = 1.0f;
        shapes->mRotation.m[2][1] = 0.0f;
        shapes->mRotation.m[1][0] = 0.0f;
        shapes->mRotation.m[1][2] = 0.0f;
        shapes->mRotation.m[0][1] = 0.0f;
        shapes->mRotation.m[0][0] = x6;
        shapes->mRotation.m[0][2] = x5;
        shapes->mRotation.m[2][0] = -x5;
        shapes->mRotation.m[2][2] = x6;
        shapes->mSize.z = mLengths[safeIndex(i, 32)];
        makeVector(&vector, mAngles[safeIndex(i, 32)] + (s32)(s32)0x80000000, mLengths[safeIndex(i, 32)] * 0.5f);
        vector.y = 0.0f;
        vector.setSub(mPositions[safeIndex(i, 32)], vector);
        s16 args = mArgs[0];
        f32 x15 = vector.y + field<f32>(args == 0 ? (void*)&sMediumFireArcSize : args == 2 ? (void*)&sMediumFireSingleSize : (void*)&sMediumFireWallSize, 0x4) * 0.5f;
        shapes->mPosition.x = vector.x;
        shapes->mPosition.y = x15;
        shapes->mPosition.z = vector.z;
        shapes->update();
    }
}

void ObjMediumFire::placeAroundCorner(WallRing* walls, s32 fromWall, s32 toWall)
{
    sead::Vector3f sideEnd;
    sead::Vector3f from;
    sead::Vector3f firstStep;
    sead::Vector3f step;
    sead::Vector3f* start;
    s32 next;
    sead::Vector3f* end2;
    f32 firstLength;
    f32 overshoot;
    s32 next4;
    sead::Vector3f* start4;
    sead::Vector3f* end5;
    f32 z;
    s32 middleWall;
    sead::Vector3f* vector3f;
    f32 x17;
    f32 y4;
    s32 lastWall;
    s32 prev;
    s32 next2;
    s32 next3;
    if (!mIsForward) {
        next = walls->getPrev(fromWall);
    } else {
        next = walls->getNext(fromWall);
    }
    s32 wall = next;
    if (!mIsStrong) {
        if (!mIsForward) {
            prev = walls->getNext(toWall);
        } else {
            prev = walls->getPrev(toWall);
        }
        lastWall = prev;
    } else {
        s32 wallNum = walls->mWallNum;
        if (!mIsForward) {
            if ((u32)fromWall >= (u32)toWall) goto L21;
        } else if ((u32)fromWall <= (u32)toWall) {
            goto L21;
        }
        middleWall = (u32)(fromWall + toWall + wallNum) >> 1;
        goto L22;
    L21:;
        middleWall = (u32)(fromWall + toWall) >> 1;
    L22:;
        lastWall = (u32)middleWall % (u32)wallNum;
    }
    s32 v4 = wall;
    if (!mIsForward) {
        next2 = walls->getPrev(v4);
    } else {
        next2 = walls->getNext(v4);
    }
    s32 aheadWall = next2;
    s32 sideEndWall = next2;
    for (;;) {
        s32 v7 = walls->getAngle(aheadWall);
        s32 angle6 = walls->getAngle(wall);
        if ((s32)((u32)(v7 + 0x20000000) >> 0x1E) != (s32)((u32)(angle6 + 0x20000000) >> 0x1E)) break;
        sideEndWall = aheadWall;
        s32 v8 = sideEndWall;
        if (!mIsForward) {
            next3 = walls->getPrev(v8);
        } else {
            next3 = walls->getNext(v8);
        }
        aheadWall = next3;
    }
    s32 v9 = wall;
    if (!mIsForward) {
        start = walls->getEnd(v9);
    } else {
        start = walls->getStart(v9);
    }
    f32 x = start->x;
    f32 y = start->y;
    from.z = start->z;
    from.x = x;
    from.y = y;
    s32 v10 = sideEndWall;
    if (!mIsForward) {
        end2 = walls->getStart(v10);
    } else {
        end2 = walls->getEnd(v10);
    }
    f32 x2 = end2->x;
    f32 y2 = end2->y;
    sideEnd.z = end2->z;
    sideEnd.x = x2;
    sideEnd.y = y2;
    f32 x3 = sead::Vector3f::zero.x;
    f32 y3 = sead::Vector3f::zero.y;
    firstStep.z = sead::Vector3f::zero.z;
    firstStep.x = x3;
    firstStep.y = y3;
    s32 v11 = walls->getAngle(fromWall);
    s32 angle17 = walls->getAngle(wall);
    if ((s32)((u32)(v11 + 0x20000000) >> 0x1E) == (s32)((u32)(angle17 + 0x20000000) >> 0x1E)) {
        firstLength = -1.0f;
    } else {
        s32 angle23 = walls->getAngle(fromWall);
        firstLength = (s32)((u32)(angle23 + 0x20000000) >> 0x1E) != 2 ? 2.0f : 3.0f;
    }
    calcStep(&firstStep, &from, sideEnd.x, sideEnd.y, sideEnd.z, firstLength);
    calcStep(&step, &from, sideEnd.x, sideEnd.y, sideEnd.z, 2.0f);
    s32 i = 0;
    for (;;) {
        overshoot = placeNext(&mPositions[safeIndex(i, 32)], &from, &sideEnd, i == 0 ? &firstStep : &step);
        mAngles[safeIndex(i, 32)] = walls->getAngle(wall);
        if (overshoot > 0.0f) {
            if (!mIsStrong) {
                s32 v18 = walls->getAngle(wall);
                s32 angle39 = walls->getAngle(lastWall);
                if ((s32)((u32)(v18 + 0x20000000) >> 0x1E) == (s32)((u32)(angle39 + 0x20000000) >> 0x1E)) break;
                s32 v19 = sideEndWall;
                if (!mIsForward) {
                    next4 = walls->getPrev(v19);
                } else {
                    next4 = walls->getNext(v19);
                }
                wall = next4;
                s32 v20 = wall;
                if (!mIsForward) {
                    start4 = walls->getEnd(v20);
                } else {
                    start4 = walls->getStart(v20);
                }
                f32 x18 = start4->x;
                f32 y5 = start4->y;
                from.z = start4->z;
                from.x = x18;
                from.y = y5;
                s32 v21 = walls->getAngle(toWall);
                s32 angle50 = walls->getAngle(wall);
                s32 v22 = lastWall;
                bool isForward = mIsForward;
                if ((s32)((u32)(v21 + 0x20000000) >> 0x1E) == (s32)((u32)(angle50 + 0x20000000) >> 0x1E)) {
                    if (isForward) goto L10B;
                } else if (!isForward) {
                    goto L10B;
                }
                end5 = walls->getStart(v22);
                goto L10D;
            L10B:;
                end5 = walls->getEnd(v22);
            L10D:;
                f32 x19 = end5->x;
                f32 y6 = end5->y;
                z = end5->z;
                sideEnd.z = z;
                sideEnd.x = x19;
                sideEnd.y = y6;
                calcStep(&firstStep, &from, x19, y6, z, 1.0f);
                from.setAdd(from, firstStep);
                sead::Vector3f* vector3f2 = &mPositions[safeIndex(i, 32)];
                f32 y7 = from.y;
                f32 z2 = from.z;
                vector3f2->x = from.x;
                vector3f2->y = y7;
                vector3f2->z = z2;
                mAngles[safeIndex(i, 32)] = walls->getAngle(wall);
                calcStep(&step, &from, sideEnd.x, sideEnd.y, sideEnd.z, 2.0f);
                goto L149;
            }
        LD4:;
            mFireNum = i;
            return;
        }
        vector3f = &mPositions[safeIndex(i, 32)];
        x17 = vector3f->x;
        y4 = vector3f->y;
        from.z = vector3f->z;
        from.x = x17;
        from.y = y4;
    L149:;
        i++;
        if (i < 32) continue;
        return;
    }
    if (mIsStrong) goto LD4;
    i++;
    goto LD4;
}

bool ObjMediumFire::placeAtWalls(ActorParam* param)
{
    s32 v2 = (s32)sActorMgr->mTable.findById(param->mParentId);
    s32 parent = v2;
    if (parent != 0) {
        WallRing* wallRing = (WallRing*)v2;
        wallRing = (WallRing*)sead::DynamicCast<EnemyMedium>((ActorBase*)wallRing);
        EnemyMediumGanon* enemyMediumGanon = sead::DynamicCast<EnemyMediumGanon>((ActorBase*)parent);
        v2 = (s32)wallRing | (s32)enemyMediumGanon;
        if (v2 != 0) {
            WallRing* wallRing2 = wallRing;
            if (!wallRing2) wallRing = &enemyMediumGanon->mWallRing;
            s32 fromWall = param->mAngleX;
            if (wallRing2) wallRing = (WallRing*)((u8*)wallRing + 0x9B4);
            s32 toWall = param->mAngleZ;
            s32 fromAngle = wallRing->getAngle(fromWall);
            WallRing* wallRing3 = wallRing;
            if ((s32)((u32)(fromAngle + 0x20000000) >> 0x1E) != (s32)((u32)(wallRing->getAngle(toWall) + 0x20000000) >> 0x1E)) {
                placeAroundCorner(wallRing3, fromWall, toWall);
            } else {
                placeAlongWall(wallRing3, fromWall, toWall);
            }
            v2 = 1;
        }
    }
    return v2;
}

bool ObjMediumFire::placeByAngle(ActorParam* param, MediumFireKind kind)
{
    s32 step;
    f32 firstStep;
    s32* p2;
    s32 v;
    F3 q1;
    s32 v2 = (s32)sActorMgr->mTable.findById(param->mParentId);
    s32 parent = v2;
    if (parent != 0) {
        EnemyMedium* enemyMedium = sead::DynamicCast<EnemyMedium>((ActorBase*)v2);
        EnemyMediumGanon* enemyMediumGanon = sead::DynamicCast<EnemyMediumGanon>((ActorBase*)parent);
        v2 = (s32)enemyMedium | (s32)enemyMediumGanon;
        if (v2 != 0) {
            WallRing* wallRing = enemyMedium ? &enemyMedium->mWallRing : &enemyMediumGanon->mWallRing;
            u32 sMediumFireArcStep2 = kind == cMediumFireKind_Arc ? 1 : 0;
            u32 isArc = sMediumFireArcStep2;
            if ((s32)isArc != 0) sMediumFireArcStep2 = sMediumFireArcStep;
            s32 angle = mAngle;
            if ((s32)isArc == 0) sMediumFireArcStep2 = sMediumFireSingleStep;
            step = sMediumFireArcStep2;
            firstStep = flt(toInt((s32)isArc == 0 ? 0.0f : (f32)(u32)sMediumFireArcStep * 1.5f));
            s32 v5 = (s32)isArc == 0 ? (s32)((s32)(sMediumFireSingleRange / sMediumFireSingleStep) + 1) : 0xA;
            mFireNum = v5;
            s32 fireNum = 32;
            if (v5 > 32) {
                mFireNum = fireNum;
            } else {
                fireNum = mFireNum;
            }
            s32 i = 0;
            if (fireNum > 0) {
                for (;;) {
                    s32 v6 = (s32)&firstStep;
                    for (;;) {
                        s32 turn = field<s32>(v6, 0x0);
                        angle = mIsForward ? angle - turn : angle + turn;
                        q1 = wallRing->castRayFromCenter(angle, &mWalls[safeIndex(i, 32)]);
                        f32 x = q1.v[0];
                        f32 x2 = q1.v[1];
                        f32 x3 = q1.v[2];
                        sead::Vector3f* vector3f = &mPositions[safeIndex(i, 32)];
                        s32* p = &mAngles[0];
                        vector3f->x = x;
                        vector3f->y = x2;
                        vector3f->z = x3;
                        if ((u32)i < 32) {
                            p2 = &mWalls[i];
                            p = &p[i];
                        } else {
                            p2 = &mWalls[0];
                        }
                        *p = wallRing->getAngle(*p2);
                        i++;
                        if (mFireNum <= i) goto L7E;
                        if (i == 0) break;
                        v6 = (s32)&step;
                    }
                }
            }
        L7E:;
            v2 = 1;
        }
    }
    return v2;
}

void ObjMediumFire::placeAlongWall(WallRing* walls, s32 fromWall, s32 toWall)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f lineEnd;
    sead::Vector3f from;
    sead::Vector3f step;
    sead::Vector3f vector;
    sead::Vector3f* end5;
    s32 next;
    s32 middleWall;
    sead::Vector3f* start;
    sead::Vector3f* end3;
    sead::Vector3f* start3;
    f32 z;
    s32 lastWall = toWall;
    if (!mIsForward) {
        next = walls->getPrev(fromWall);
    } else {
        next = walls->getNext(fromWall);
    }
    s32 wall = next;
    if (mIsStrong) {
        s32 wallNum = walls->mWallNum;
        s32 wallSum = fromWall + lastWall;
        if (!mIsForward) {
            if ((u32)fromWall >= (u32)lastWall) goto L22;
        } else if ((u32)fromWall <= (u32)lastWall) {
            goto L22;
        }
        middleWall = (u32)(wallSum + wallNum) >> 1;
        goto L23;
    L22:;
        middleWall = (u32)wallSum >> 1;
    L23:;
        lastWall = (u32)middleWall % (u32)wallNum;
    }
    if (!mIsForward) {
        start = walls->getEnd(wall);
    } else {
        start = walls->getStart(wall);
    }
    f32 x = start->x;
    f32 y = start->y;
    from.z = start->z;
    from.x = x;
    from.y = y;
    if (!mIsStrong) {
        s32 v5 = lastWall;
        if (!mIsForward) {
            start3 = walls->getEnd(v5);
        } else {
            start3 = walls->getStart(v5);
        }
        vector.setAdd(*start3, *walls->getWallCenter(lastWall));
        vector2 = vector;
        vector3.setMul(vector2, 0.5f);
        f32 y2 = vector3.y;
        z = vector3.z;
        lineEnd.x = vector3.x;
        lineEnd.y = y2;
        lineEnd.z = z;
    } else {
        s32 v6 = lastWall;
        if (!mIsForward) {
            end3 = walls->getStart(v6);
        } else {
            end3 = walls->getEnd(v6);
        }
        f32 x9 = end3->x;
        f32 y3 = end3->y;
        lineEnd.z = end3->z;
        lineEnd.x = x9;
        lineEnd.y = y3;
    }
    s32 v7 = lastWall;
    if (!mIsForward) {
        end5 = walls->getStart(v7);
    } else {
        end5 = walls->getEnd(v7);
    }
    f32 z2 = end5->z;
    f32 x10 = from.x - end5->x;
    s32 stepNum = 0;
    f32 z3 = from.z;
    if (!(x10 > 0.0f)) x10 = -x10;
    f32 length = z3 - z2;
    if (!(length > 0.0f)) length = -length;
    if (x10 > length) length = x10;
    f32 x12 = length / 2.0f;
    while (x12 >= 1.0f) {
        x12 -= 1.0f;
        stepNum++;
    }
    calcStep(&step, &from, lineEnd.x, lineEnd.y, lineEnd.z, length / (f32)stepNum);
    s32 j = 0;
    for (;;) {
        f32 overshoot = placeNext(&mPositions[safeIndex(j, 32)], &from, &lineEnd, j == 0 ? (sead::Vector3f*)&sead::Vector3f::zero : &step);
        mAngles[safeIndex(j, 32)] = walls->getAngle(wall);
        sead::Vector3f* vector3f = &mPositions[safeIndex(j, 32)];
        f32 x21 = vector3f->x;
        f32 y4 = vector3f->y;
        from.z = vector3f->z;
        from.x = x21;
        from.y = y4;
        if (0.0f < overshoot) break;
        j++;
        if (j >= 32) return;
    }
    if (mIsStrong) j--;
    mFireNum = j;
}

void requestMediumWallFire(s32* parentId, s32 fromWall, s32 toWall, bool isForward, bool isStrong)
{
    s32 actorParam[178];
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjMediumFire);
    ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)actorParam)->mAngleX = fromWall;
    ((ActorParam*)actorParam)->mAngleZ = toWall;
    s32 parentId2 = *parentId;
    s32 v4 = 1;
    ((ActorParam*)actorParam)->mArgs[0] = v4;
    if (!isStrong) v4 = -1;
    ((ActorParam*)actorParam)->mParentId = parentId2;
    ((ActorParam*)actorParam)->mArgs[1] = v4;
    ((ActorParam*)actorParam)->mFloatArg = isForward ? 1.0f : -1.0f;
    sActorMgr->requestSpawn(((ActorParam*)actorParam));
}

void requestMediumFire(sead::Vector3f* center, s32* parentId, s32* angle, bool isForward, bool isStrong, s16 leavesNoFire)
{
    s32 actorParam[177];
    f32 x;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjMediumFire);
    ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)actorParam)->mPosition.x = center->x;
    ((ActorParam*)actorParam)->mPosition.y = center->y;
    ((ActorParam*)actorParam)->mPosition.z = center->z;
    ((ActorParam*)actorParam)->mAngleY = *angle;
    ((ActorParam*)actorParam)->mParentId = *parentId;
    ((ActorParam*)actorParam)->mArgs[0] = isStrong ? 0 : 2;
    ((ActorParam*)actorParam)->mArgs[1] = -1;
    ((ActorParam*)actorParam)->mArgs[2] = leavesNoFire;
    ((ActorParam*)actorParam)->mFloatArg = isForward ? 1.0f : -1.0f;
    sActorMgr->requestSpawn(((ActorParam*)actorParam));
}

ObjMediumFire::ObjMediumFire(ActorParam* param)
    : Actor(param)
{
    s32 b78[9];
    s32 b50;
    f32 x;
    f32 x16;
    bool isStrong;
    f32 x9;
    s32 showFrame;
    bool isStrong2;
    HitAttr* hitAttr;
    s32 totalFrames;
    s32 fireNum;
    s32 v15;
    f32 igniteRate;
    f32 burnFrames;
    s32 i;
    s32 v16;
    Collider* p4;
    s32* p5;
    s32* p6;
    s8 state;
    EventPlayer* events;
    s32 state2;
    s32 v6;
    s8 state3;
    StateMachine<ObjMediumFire>::Enter* enter;
    s32 v39;
    s32 v41;
    s32 v42;
    ObjMediumFire* objMediumFire2;
    f32 growRate;
    f32 x11;
    s32 v7;
    ObjMediumFire* objMediumFire;
    bool isPlacedByAngle;
    bool isPlacedAtWalls;
    mStateMachine.mOwner = NULL;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mAngles, (void*)&initAngle, 4, 32);
    mCenter = param->mPosition;
    s16 args = param->mArgs[0];
    mMaxLength = field<f32>(args == 0 ? (void*)&sMediumFireArcSize : args == 2 ? (void*)&sMediumFireSingleSize : (void*)&sMediumFireWallSize, 0x8);
    mLengthStep = 1.0f;
    mIsForward = param->mFloatArg > 0.0f ? 1 : 0;
    s16 v3 = param->mArgs[1];
    mIsStrong = v3 > 0 ? 1 : 0;
    mFireNum = 0;
    s16 args2 = param->mArgs[0];
    s32 kind = args2;
    s32 v5 = kind;
    if (v5 == 0) {
        v6 = 1;
        x9 = 100.0f;
        growRate = 0.1f;
        x11 = 0.2f;
        v7 = 1;
        objMediumFire = this;
        if ((0 | v6) != 0) goto L4B;
    } else {
        s32 v8 = kind;
        v6 = 0;
        if (v8 == 2) {
            x9 = 100.0f;
            growRate = 0.1f;
            x11 = 0.2f;
            v7 = 1;
            objMediumFire = this;
            if ((1 | v6) != 0) goto L4B;
        } else {
            x9 = 100.0f;
            growRate = 0.1f;
            x11 = 0.2f;
            v7 = 1;
            objMediumFire = this;
            if ((0 | v6) != 0) goto L4B;
        }
    }
    isPlacedAtWalls = objMediumFire->placeAtWalls(param);
    if (!isPlacedAtWalls) {
        mIsDead = v7;
        goto L263;
    }
    x16 = field<f32>(kind == 0 ? (void*)&sMediumFireArcSize : kind == 2 ? (void*)&sMediumFireSingleSize : (void*)&sMediumFireWallSize, 0x8);
    isStrong = mIsStrong;
    if (kind == 0) goto L7B;
    x9 = (f32)(kind != 2 && !isStrong ? 0x3C : 0x46);
    if (kind == 2) goto L5F;
    goto L7B;
L4B:;
    isPlacedByAngle = objMediumFire->placeByAngle(param, (MediumFireKind)args2);
    if (!isPlacedByAngle) {
        objMediumFire2 = this;
        mIsDead = v7;
        return;
    }
    x16 = field<f32>(kind == 0 ? (void*)&sMediumFireArcSize : kind == 2 ? (void*)&sMediumFireSingleSize : (void*)&sMediumFireWallSize, 0x8);
    if (kind == 0) goto L7B;
    x9 = (f32)(kind == 2 ? 0x46 : 0x3C);
    if (kind != 2) goto L7B;
L5F:;
    growRate = x11;
L7B:;
    mLengthStep = x16 / (x9 * growRate);
    hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    showFrame = 0;
    isStrong2 = mIsStrong;
    if (kind == 0) {
        totalFrames = 0x12C;
    } else if (kind == 2) {
        s32 v14 = sMediumFireSingleRange / sMediumFireSingleStep;
        totalFrames = v14 * 0x19 + 0x46;
    } else {
        totalFrames = !isStrong2 ? 0x96 : 0x82;
    }
    fireNum = mFireNum;
    v15 = (totalFrames - (kind == 0 ? 0x64 : (kind != 2 && !isStrong2 ? 0x3C : 0x46))) / (fireNum - 1);
    if (kind == 0) {
        igniteRate = 0.5f;
        burnFrames = (f32)0x64;
    } else {
        igniteRate = kind == 2 ? 0.3f : 0.4f;
        burnFrames = (f32)(kind != 2 && !isStrong2 ? 0x3C : 0x46);
    }
    i = 0;
    v16 = toInt(burnFrames * igniteRate);
    if (fireNum > 0) {
        do {
            mShapes[safeIndex(i, 32)] = (CollisionShapeOrientedBox*)createShape(0);
            s32 v18 = (s32)(kind == 0 ? (void*)&sMediumFireArcSize : kind == 2 ? (void*)&sMediumFireSingleSize : (void*)&sMediumFireWallSize);
            f32 x28 = field<f32>(v18, 0x4);
            f32 x27 = field<f32>(v18, 0x8);
            sead::Vector3f* vector3f = &mShapes[safeIndex(i, 32)]->mSize;
            vector3f->x = field<f32>(v18, 0x0);
            vector3f->y = x28;
            vector3f->z = x27;
            CollisionShapeOrientedBox* shapes = mShapes[safeIndex(i, 32)];
            shapes->mFlags &= ~8;
            CollisionShapeOrientedBox* shapes2 = mShapes[safeIndex(i, 32)];
            shapes2->mFlags |= 0x40000;
            CollisionShapeOrientedBox* shapes3 = mShapes[safeIndex(i, 32)];
            shapes3->mFlags |= 0x20000;
            p4 = new Collider();
            mColliders[safeIndex(i, 32)] = p4;
            mColliders[safeIndex(i, 32)]->mIsEnabled = false;
            b50 = mId;
            initCollider(mColliders[safeIndex(i, 32)], mShapes[safeIndex(i, 32)], mHitAttr, &b50, param->mRoom, NULL, 0xFFFF);
            if (v6 != 0) {
                Collider* colliders = mColliders[safeIndex(i, 32)];
                colliders->mAttr.mDamage = colliders->mAttr.mDamage >> 1;
            }
            sead::Vector3f* vector3f2 = &mColliders[safeIndex(i, 32)]->mAttr.mAttackDirection;
            makeVector(vector3f2, mAngles[safeIndex(i, 32)], 1.0f);
            vector3f2->y = 0.0f;
            s32 v24 = i;
            mShowFrames[safeIndex(i, 32)] = i != 0 ? v15 + showFrame : 0;
            showFrame = mShowFrames[((u32)v24 < 32 ? i : 0)];
            if ((u32)v24 >= 32) {
                p5 = &mIgniteFrames[0];
                p6 = &mShowFrames[0];
            } else {
                p5 = &mIgniteFrames[i];
                p6 = &mShowFrames[i];
            }
            *p5 = *p6 + v16;
            mLengths[((u32)v24 < 32 ? i : 0)] = 0.0f;
            mIsLit[((u32)v24 < 32 ? i : 0)] = false;
            bool* p7 = &mIsShown[((u32)v24 < 32 ? i : 0)];
            i++;
            *p7 = false;
        } while (mFireNum > i);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjMediumFire::enterAppear, &ObjMediumFire::executeAppear, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjMediumFire::enterErase, &ObjMediumFire::executeErase, NULL);
    new (b78) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b78, NULL);
    if ((u32)kind >= 3) kind = 1;
    mEventPlayer.setVariation(kind);
    state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjMediumFire>::Exit* exit = mStateMachine.mExit;
        s32 v28 = field<s32>(exit, state * 8);
        if (v28 == 0) {
            s32 v29 = field<s32>(exit, state * 8 + 0x4);
            if ((v29 & 1) == 0 || v29 == 0) goto L237;
        }
        s32 v30 = field<s32>(exit, state * 8 + 0x4);
        s32 v31 = (s32)((u8*)mStateMachine.mOwner + (v30 >> 1));
        if ((v30 & 1) != 0) v28 = field<s32>(v28, field<s32>(v31, 0x0));
        ((void (*)(s32, s32))v28)(v31, 0);
    }
L237:;
    events = mStateMachine.mEvents;
    state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v34 = field<s32>(this, 0x418);
        vcall<void>(v34, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v34, 0x4));
    }
    state3 = mStateMachine.mState;
    enter = mStateMachine.mEnter;
    v39 = field<s32>(enter, state3 * 8);
    if (v39 == 0) {
        s32 v40 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v40 & 1) == 0 || v40 == 0) goto L261;
    }
    v41 = field<s32>(enter, state3 * 8 + 0x4);
    v42 = (s32)((u8*)mStateMachine.mOwner + (v41 >> 1));
    if ((v41 & 1) != 0) v39 = field<s32>(v39, field<s32>(v42, 0x0));
    ((void (*)(s32))v39)(v42);
L261:;
    updateShapes();
L263:;
    objMediumFire2 = this;
}

ObjMediumFire::~ObjMediumFire()
{

}

void spawnMediumGanonFireObj(sead::Vector3f* position, s32 angle, s32 parentId, s32 leavesNoFire)
{
    s32 actorParam[177];
    f32 x;
    sActorMgr->mTable.findById(parentId);
    if ((leavesNoFire & 1) == 0) {
        ((ActorParam*)actorParam)->mAngleY = 0;
        ((ActorParam*)actorParam)->mAngleZ = 0;
        ((ActorParam*)actorParam)->mAngleX = 0;
        ((ActorParam*)actorParam)->mPlacementType = 0;
        ((ActorParam*)actorParam)->mParentId = 0;
        field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
        ((ActorParam*)actorParam)->reset();
        ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_ObjMediumGanonFireObj);
        ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
        ((ActorParam*)actorParam)->mPosition.x = position->x;
        ((ActorParam*)actorParam)->mPosition.y = position->y;
        ((ActorParam*)actorParam)->mPosition.z = position->z;
        ((ActorParam*)actorParam)->mAngleY = angle;
        sActorMgr->requestSpawn(((ActorParam*)actorParam));
    }
}

void ObjMediumFire::calcStep(sead::Vector3f* step, sead::Vector3f* from, f32 toX, f32 toY, f32 toZ, f32 length)
{
    s32 delta[5];
    s32 to[4];
    f32 x16;
    f32 x17;
    s32 angle;
    field<f32>(to, 0x0) = toX;
    field<f32>(to, 0x4) = toY;
    field<f32>(to, 0x8) = toZ;
    field<f32>(to, 0xC) = length;
    field<f32>(delta, 0xC) = x16;
    field<f32>(delta, 0x10) = x17;
    ((sead::Vector3f*)delta)->setSub(*(sead::Vector3f*)to, *from);
    f32 x5 = field<f32>(delta, 0x8);
    f32 x6 = field<f32>(delta, 0x0);
    if (x5 == 0.0f && x6 == 0.0f) {
        angle = 0;
    } else if (!(x5 >= 0.0f)) {
        if (!(x6 >= 0.0f)) {
            if (!(x5 <= x6)) {
                angle = (s32)(s32)0xC0000000 - atanTable(x5 / x6);
            } else {
                angle = atanTable(x6 / x5) + (s32)(s32)0x80000000;
            }
        } else if (!(-x5 >= x6)) {
            angle = atanTable(-x5 / x6) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(x6 / -x5);
        }
    } else if (!(x6 >= 0.0f)) {
        if (!(x5 >= -x6)) {
            angle = atanTable(x5 / -x6) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-x6 / x5);
        }
    } else if (!(x5 >= x6)) {
        angle = 0x40000000 - atanTable(x5 / x6);
    } else {
        angle = atanTable(x6 / x5);
    }
    makeVector(step, angle, length);
    step->y = 0.0f;
}
