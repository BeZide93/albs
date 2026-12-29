#include "Actor/Object/ObjWinder.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinderDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006A30F0[];
extern u8 data_006A30F8[];
extern s32 data_006A3100;
extern s32 data_006A3104;
extern s32 data_006A3130;
extern s32 data_006A3134;
extern s32 data_006A3140;
extern s32 data_006A3144;
extern u8 data_006F4D28[];

void ObjWinder::updateSegmentHits()
{
    f32 alpha;
    xlink::EventELink* event;
    if ((u8)mStateMachine.mState != cState_Die) {
        s32 segmentNum = mLength - 1;
        if ((u32)segmentNum > 0xA) segmentNum = 0xA;
        s32 i = 0;
        s32 index = 0;
        if (segmentNum != 0) {
            for (;;) {
                ObjWinderSegment* segment = &mSegments[i];
                mHit->clear();
                checkHitInRoom(segment->mShape, (ContactDelegate*)segment->mHitDelegate, 0x1000, NULL, NULL);
                HitInfo* hit = mHit;
                if (hit->mKindMask != 0) {
                    HitKind kind = hit->mKind;
                    if (kind == cHitKind_Tornado) {
                        alpha = segment->mAlpha - 0.02f;
                        segment->mAlpha = alpha;
                        if (alpha < 0.73f) {
                            alpha = 0.73f;
                        } else if (alpha > 1.0f) {
                            alpha = 1.0f;
                        }
                        segment->mAlpha = alpha;
                        event = segment->mEffect.mEvent;
                        if (event && event->mId == segment->mEffect.mId) goto L40;
                        goto L44;
                    }
                    if (kind == cHitKind_Ice) break;
                }
                alpha = segment->mAlpha + 0.005f;
                segment->mAlpha = alpha;
                if (alpha < 0.73f) {
                    alpha = 0.73f;
                } else if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                segment->mAlpha = alpha;
                event = segment->mEffect.mEvent;
                if (!event || event->mId != segment->mEffect.mId) goto L44;
            L40:;
                event->mColor[3] = alpha;
                event->mFlags |= 32;
            L44:;
                i++;
                index++;
                if (i == segmentNum) return;
            }
            if (mHitIndex < 0) mHitIndex = index;
            s8 state = mStateMachine.mState;
            if (state != -1) {
                StateMachine<ObjWinder>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 v5 = field<s32>(exit, state * 8 + 0x4);
                    if ((v5 & 1) == 0 || v5 == 0) goto L7D;
                }
                (mStateMachine.mOwner->*exit[state])(1);
            }
        L7D:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 state2 = (u8)mStateMachine.mState;
            mStateMachine.mState = 1;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = state2;
            if (events) {
                const char* p = ((u32)field<s32>(this, 0xCC0) > 1 ? (sead::SafeString*)(field<s32>(this, 0xCC4) + 0x24) : (sead::SafeString*)field<s32>(this, 0xCC4))->cstr();
                mStateMachine.mEvents->start(p);
            }
            s8 state3 = mStateMachine.mState;
            StateMachine<ObjWinder>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, state3 * 8) == 0) {
                s32 v10 = field<s32>(enter, state3 * 8 + 0x4);
                if ((v10 & 1) == 0 || v10 == 0) return;
            }
            (mStateMachine.mOwner->*enter[state3])();
        }
    }
}

void ObjWinder::enterDie()
{

}

void ObjWinder::createSegments()
{
    s32 b34[2];
    f32 x;
    s32 i = 0;
    s32 segmentNum = mLength - 1;
    if ((u32)segmentNum > 0xA) segmentNum = 0xA;
    if (segmentNum != 0) {
        do {
            ObjWinderSegment* segment = &mSegments[i];
            segment->mPosition = mPosition;
            segment->mCollider = new Collider();
            segment->mShape = createShape(0);
            void* p2 = operator new(16);
            if (p2) {
                field<s32>(p2, 0x4) = 0;
                s32 v5 = data_006A3140;
                s32 v6 = data_006A3144;
                field<s32>(p2, 0x0) = (s32)data_006F4D28;
                field<s32>(p2, 0x8) = v5;
                field<s32>(p2, 0xC) = v6;
            }
            segment->mHitDelegate = (ObjWinderDelegate*)p2;
            segment->mShape->mAttribute = 0x1A0;
            segment->mShape->update();
            segment->mAlpha = 1.0f;
            field<s32>(b34, 0x0) = mId;
            initCollider(segment->mCollider, segment->mShape, mHitAttr, (s32*)b34, mRoom, NULL, 0xFFFF);
            ObjWinderDelegate* hitDelegate = segment->mHitDelegate;
            s32 v11 = data_006A3130;
            s32 v12 = data_006A3134;
            i++;
            hitDelegate->mOwner = this;
            hitDelegate->mFunction[0] = v11;
            hitDelegate->mFunction[1] = v12;
        } while (i != segmentNum);
    }
    s32 j = 0;
    do {
        sead::Vector3f* trailPoint = &mTrail[j];
        j++;
        trailPoint->x = mPosition.x;
        trailPoint->y = mPosition.y;
        trailPoint->z = mPosition.z;
    } while (j != 0x96);
}

bool ObjWinder::onHit(ContactInfo* contact)
{
    mHit->add(mHitAttr, contact);
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_Tornado) {
            f32 alpha = mAlpha - 0.02f;
            mAlpha = alpha;
            if (alpha < 0.73f) {
                alpha = 0.73f;
            } else if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            mAlpha = alpha;
            xlink::EventELink* event = mEffect.mEvent;
            if (event && event->mId == mEffect.mId) {
                event->mColor[3] = alpha;
                event->mFlags |= 32;
            }
        } else if (hitKind == cHitKind_Ice) {
            mHitIndex = 0;
            mStateMachine.change(cState_Die);
            return true;
        }
    }
    return false;
}

void ObjWinder::enterMove()
{

}

void ObjWinder::updateMove()
{
    s32 newEffect[9];
    s32 i = 0;
    f32 spacing = 10.0f;
    field<s32>(newEffect, 0x18) = (s32)mSegments;
    field<s32>(newEffect, 0x20) = (s32)&mTrail[139].z;
    s32 segmentNum = mLength - 1;
    bool isFast = mIsFast;
    if ((u32)segmentNum > 0xA) segmentNum = 0xA;
    s32 trailIndex = mTrailIndex;
    if (isFast == 1) spacing = 6.0f;
    s32 v2 = (u32)(s32)(((s64)((u64)(u32)0x1B4E81B5 * (u32)trailIndex)) >> 32) >> 4;
    s32 v3 = v2 - (v2 << 4);
    s32 pointIndex = trailIndex + v3 * 0xA;
    sead::Vector3f* headPoint = &mTrail[0];
    field<s32>(newEffect, 0x10) = (s32)headPoint;
    if ((u32)trailIndex < 0x96) headPoint = &headPoint[trailIndex];
    headPoint->x = mPosition.x;
    headPoint->y = mPosition.y;
    headPoint->z = mPosition.z;
    if (i != segmentNum) {
        s32 spacingFrames = toInt(spacing);
        do {
            for (s32 j = 0; j < spacingFrames; j++) {
                pointIndex--;
                if (pointIndex < 0) pointIndex = 0x95;
            }
            s32 point = field<s32>(newEffect, 0x10);
            sead::Vector3f* segment = (sead::Vector3f*)(field<s32>(newEffect, 0x18) + i * 0x24);
            if ((u32)pointIndex < 0x96) point = point + pointIndex * 0xC;
            if (field<u8>(field<s32>(newEffect, 0x20), 0xF6) == 0) {
                xlink::UserInstanceELink* userInstanceELink = mEventPlayer.mEffects;
                field<s32>(newEffect, 0xC) = (s32)"ObjFire";
                if (!userInstanceELink) {
                    field<s32>(segment, 0x14) = 0;
                    field<s32>(segment, 0x18) = 0;
                } else {
                    xlink::EventELink* eventELink = (xlink::EventELink*)field<s32>(segment, 0x14);
                    if (eventELink && eventELink->mId == field<s32>(segment, 0x18)) eventELink->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)newEffect, mEventPlayer.mEffects, (const char*)field<s32>(newEffect, 0xC));
                    copy<2>((u8*)segment + 0x14, newEffect);
                }
            }
            segment->x = field<f32>(point, 0x0);
            segment->y = field<f32>(point, 0x4);
            segment->z = field<f32>(point, 0x8);
            s32 v10 = field<s32>(segment, 0xC);
            field<s32>(v10, 0x4) = field<s32>(point, 0x0);
            field<s32>(v10, 0x8) = field<s32>(point, 0x4);
            field<s32>(v10, 0xC) = field<s32>(point, 0x8);
            ((CollisionShape*)field<s32>(segment, 0xC))->update();
            xlink::EventELink* eventELink2 = (xlink::EventELink*)field<s32>(segment, 0x14);
            if (eventELink2 && eventELink2->mId == field<s32>(segment, 0x18)) eventELink2->setPosition(segment);
            i++;
        } while (i != segmentNum);
    }
    mHasEffects = true;
    mShape->mPosition = mPosition;
    mShape->update();
}

void ObjWinder::onMoveContact(ContactInfo* contact)
{
    s32 wallAngle;
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.4f && contact->mDepth >= 0.1f) {
        f32 z = contact->mNormal.z;
        f32 x = contact->mNormal.x;
        if (z == 0.0f && x == 0.0f) {
            wallAngle = 0;
        } else if (!(z >= 0.0f)) {
            if (!(x >= 0.0f)) {
                if (!(z <= x)) {
                    wallAngle = (s32)(s32)0xC0000000 - atanTable(z / x);
                } else {
                    wallAngle = atanTable(x / z) + (s32)(s32)0x80000000;
                }
            } else if (!(-z >= x)) {
                wallAngle = atanTable(-z / x) + 0x40000000;
            } else {
                wallAngle = (s32)(s32)0x80000000 - atanTable(x / -z);
            }
        } else if (!(x >= 0.0f)) {
            if (!(z >= -x)) {
                wallAngle = atanTable(z / -x) + (s32)(s32)0xC0000000;
            } else {
                wallAngle = -atanTable(-x / z);
            }
        } else if (!(z >= x)) {
            wallAngle = 0x40000000 - atanTable(z / x);
        } else {
            wallAngle = atanTable(x / z);
        }
        s32 angle = mAngle;
        if ((s32)((u32)(angle + (s32)(s32)0xA0000000) >> 0x1E) == (s32)((u32)(wallAngle + 0x20000000) >> 0x1E)) {
            u16 attribute = contact->mAttribute;
            mFollowsWall = true;
            s32 isReverseWall = (attribute & 0x1F) == 6 ? 1 : 0;
            mTurnCount = 0;
            if (isReverseWall == 0 || !mCanReverse) {
                mAngle = !mTurnsLeft ? angle + (s32)(s32)0xC0000000 : angle + 0x40000000;
            } else {
                mAngle = angle + (s32)(s32)0x80000000;
                mTurnsLeft ^= 1;
                mFollowsWall = false;
            }
        }
        mTurnTimer.mTime = 0;
    }
    onContact(contact);
}

ObjWinderSegment::ObjWinderSegment()
{
    mEffect.mEvent = NULL;
}

void ObjWinder::calc()
{
    sead::Vector3f shapeOffset;
    sead::Vector3f vector;
    f32 x;
    s32 trailIndex = mTrailIndex + 1;
    mTrailIndex = trailIndex;
    if ((u32)trailIndex >= 0x96) mTrailIndex = 0;
    mStateMachine.execute();
    if ((u8)mStateMachine.mState != cState_Die) {
        f32 speed = 0.09f;
        s32 angle = mAngle;
        if (mIsFast == 1) speed = 0.15f;
        setVelocity(angle, speed);
        mPosition.setAdd(mPosition, mVelocity);
    }
    vector = *&sead::Vector3f::zero;
    if ((u8)mStateMachine.mState != cState_Die) {
        shapeOffset.x = 0.0f;
        shapeOffset.y = 0.6f;
        shapeOffset.z = 0.0f;
        s32 isTouching = moveAndCollide(&vector, &shapeOffset, 0x78, 0.5f);
        if (isTouching == 0 && mFollowsWall) {
            mPosition = mPrevPosition;
            if ((s32)mTurnTimer.mTime == 0) {
                mTurnTimer.mDuration = 0xA;
                mTurnTimer.mRate = 0.1f;
                s32 wallEndAngle = mAngle;
                mAngle = !mTurnsLeft ? wallEndAngle + 0x40000000 : wallEndAngle + (s32)(s32)0xC0000000;
                mTurnCount = mTurnCount + 1 & 3;
            }
            u32 time = mTurnTimer.mTime;
            if (time < mTurnTimer.mDuration) {
                mTurnTimer.mTime = (s32)time + 1;
            } else {
                mTurnTimer.mTime = 0;
            }
        }
    }
    if (!mHasEffects) {
        if (!mEventPlayer.mEffects) {
            mEffect.mEvent = NULL;
            mEffect.mId = 0;
        } else {
            xlink::EventELink* event = mEffect.mEvent;
            if (event && event->mId == mEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)&shapeOffset, mEventPlayer.mEffects, "ObjFire");
            copy<2>(&mEffect, &shapeOffset);
        }
    }
    if ((u8)mStateMachine.mState != cState_Die) {
        mHit->clear();
        checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
        if (mHit->mKindMask == 0) {
            f32 alpha = mAlpha + 0.005f;
            mAlpha = alpha;
            if (alpha < 0.73f) {
                alpha = 0.73f;
            } else if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            mAlpha = alpha;
            xlink::EventELink* event2 = mEffect.mEvent;
            if (event2 && event2->mId == mEffect.mId) {
                event2->mColor[3] = alpha;
                event2->mFlags |= 32;
            }
        }
    }
    updateMove();
    updateSegmentHits();
    xlink::EventELink* event3 = mEffect.mEvent;
    if (!event3 || event3->mId != mEffect.mId) return;
    event3->setPosition(&mPosition);
}

void ObjWinder::executeDie()
{
    s32 i = 0;
    s32 v = mLength - 1;
    if ((u32)v > 0xA) v = 0xA;
    if (v != 0) {
        do {
            ObjWinderSegment* objWinderSegment = &mSegments[i];
            xlink::EventELink* event = objWinderSegment->mEffect.mEvent;
            if (event && event->mId == objWinderSegment->mEffect.mId) {
                s32 v2 = event->mFlags & ~4;
                event->mFlags = v2;
                event->mFlags = v2 & ~64;
                event->mFlags |= 8;
                event->killEmitterSet();
            }
            i++;
        } while (i != v);
    }
    xlink::EventELink* event2 = mEffect.mEvent;
    if (event2 && event2->mId == mEffect.mId) {
        event2->mFlags = event2->mFlags & ~0x44 | 8;
        event2->killEmitterSet();
    }
    mIsDead = true;
}

void ObjWinder::executeMove()
{

}

ObjWinder::ObjWinder(ActorParam* param)
    : Actor(param)
{
    s32 b44;
    mHit = new HitInfo();
    mEffect.mEvent = NULL;
    copy<2>((void*)mMoveDelegate.mFunction, (void*)data_006A30F0);
    mMoveDelegate.mOwner = this;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A30F8);
    mHitDelegate.mOwner = this;
    mShape = createShape(0);
    mCollider = new Collider();
    mStateMachine.mOwner = NULL;
    mAlpha = 1.0f;
    mLength = 0;
    mTurnCount = 0;
    mHitIndex = -1;
    mTurnTimer.mDuration = (u32)-1 >> 16;
    mTurnTimer.mRate = 0.000015259022f;
    mTurnTimer.mTime = 0;
    mFollowsWall = false;
    mCanReverse = false;
    mHasEffects = false;
    s32 v6 = data_006A3100;
    s32 v7 = data_006A3104;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v6;
    mMoveDelegate.mFunction[1] = v7;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mShape->mPosition = mPosition;
    mShape->update();
    mShape->mAttribute = 0x1A0;
    b44 = mId;
    initCollider(mCollider, mShape, mHitAttr, &b44, mRoom, NULL, (u32)-1 >> 16);
    f32 length = (f32)param->mArgs[1];
    if (length < 1.0f) {
        length = 1.0f;
    } else if (length > 10.0f) {
        length = 10.0f;
    }
    mLength = toInt(length);
    f32 x27 = (f32)(u32)(u8)(u16)param->mArgs[2];
    if (x27 < 0.0f) {
        x27 = 0.0f;
    } else if (x27 > 1.0f) {
        x27 = 1.0f;
    }
    mIsFast = toUInt(x27);
    s32 turnKind = (u8)(u16)param->mArgs[3];
    f32 x28 = (f32)(u32)turnKind;
    if (x28 < 0.0f) {
        x28 = 0.0f;
    } else if (x28 > 3.0f) {
        x28 = 3.0f;
    }
    s32 v13 = (u8)toUInt(x28);
    s32 v14 = v13;
    s32 v15 = 2;
    if (v14 != v15) {
        v14 = v13;
        v15 = 3;
    }
    mTurnsLeft = v13;
    if (v14 == v15) mCanReverse = true;
    mTurnsLeft = turnKind & 1;
    mAngle = (u32)(mAngle + 0x20000000) >> 0x1E;
    mTurnTimer.mTime = 0;
    createSegments();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Move, "cState_Move", &ObjWinder::enterMove, &ObjWinder::executeMove, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &ObjWinder::enterDie, &ObjWinder::executeDie, NULL);
    mStateMachine.change(cState_Move);
}

ObjWinder::~ObjWinder()
{
    xlink::EventELink* event = mEffect.mEvent;
    if (event && event->mId == mEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
}
