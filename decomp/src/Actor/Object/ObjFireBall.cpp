#include "Actor/Object/ObjFireBall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MaterialInfo.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeFactory.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

extern s32 data_006A1334;
extern s32 data_006A1338;
extern s32 data_006A133C;
extern s32 data_006A1340;
extern s32 data_006A1344;
extern s32 data_006A1348;
extern s32 data_006A134C;
extern s32 data_006A1350;
extern u8 data_006A1354[];
extern u8 data_006F4548[];

void ObjFireBall::updateCollision()
{
    s32 move3[11];
    sead::Vector3f move2;
    sead::Vector3f lineStart;
    s32 query[15];
    sead::Vector3f corrected;
    s32 be4[11];
    sead::Vector3f move;
    s32 moveDelegate[4];
    sead::Vector3f wantedPosition;
    sead::Vector3f start;
    s32 groundDelegate[4];
    f32 y;
    f32 z;
    field<s16>(be4, 0x10) = -1;
    field<s32>(be4, 0x0) = 0;
    field<s32>(be4, 0x4) = 0;
    field<s32>(be4, 0x8) = 0;
    field<s32>(be4, 0xC) = 0;
    field<s32>(be4, 0x14) = 0xFF;
    field<s32>(be4, 0x18) = 0;
    field<s32>(be4, 0x1C) = 0;
    field<s32>(be4, 0x20) = 0;
    field<f32>(be4, 0x24) = 0.0f;
    field<u8>(be4, 0x28) = 0;
    field<u8>(be4, 0x29) = 1;
    memcpy(query, be4, 0x2A);
    field<f32>(query, 0x2C) = 0.0f;
    copy<3>((void*)((s32)query + 0x30), (void*)&sead::Vector3f::zero);
    f32 x = 0.75f;
    start = mPrevPosition;
    wantedPosition = mPosition;
    corrected = mPosition;
    s32 v2 = data_006A1344;
    s32 v3 = data_006A1348;
    field<s32>(moveDelegate, 0x0) = (s32)data_006F4548;
    field<s32>(moveDelegate, 0x4) = (s32)this;
    field<s32>(moveDelegate, 0x8) = v2;
    field<s32>(moveDelegate, 0xC) = v3;
    field<s32>(query, 0x4) = (s32)moveDelegate;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)&mPosition;
    field<s32>(query, 0x0) = (s32)&corrected;
    f32 growth = (f32)mFrames * 0.5f;
    field<f32>(query, 0x2C) = growth >= 1.0f ? 0.5f : (x + growth * 0.25f) * 0.5f;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xD9F;
    clearContacts();
    bool v5 = sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
    if (v5) {
        mPosition.x = corrected.x;
        mPosition.y = corrected.y;
        z = corrected.z;
        mPosition.z = z;
        s32 isUnchanged = wantedPosition.x == mPosition.x && wantedPosition.y == mPosition.y && wantedPosition.z == z ? 1 : 0;
        if ((isUnchanged ^ 1) != 0) {
            move.setSub(mPosition, start);
            f32 x12 = mVelocity.x;
            f32 x13 = move.x;
            if (x12 * x13 <= 0.0f) {
                mVelocity.x = 0.0f;
            } else {
                f32 x14 = x13;
                f32 x15 = x12;
                if (!(x13 > 0.0f)) x14 = -x14;
                if (!(x15 > 0.0f)) x12 = -x12;
                if (x14 < x12) mVelocity.x = x13;
            }
            f32 z2 = mVelocity.z;
            f32 z3 = move.z;
            if (z2 * z3 <= 0.0f) {
                mVelocity.z = 0.0f;
            } else {
                f32 x16 = z3;
                f32 x17 = z2;
                if (!(z3 > 0.0f)) x16 = -x16;
                if (!(x17 > 0.0f)) z2 = -z2;
                if (x16 < z2) mVelocity.z = z3;
            }
        }
    }
    if (mGrazesWall) {
        move2.setSub(mPosition, wantedPosition);
        f32 x22 = move2.x;
        y = move2.y;
        f32 z4 = move2.z;
        f32 distance = __builtin_sqrtf(x22 * x22 + y * y + z4 * z4);
        if (distance > 0.125f) {
            if (distance > 0.0f) {
                f32 x24 = 0.125f / distance;
                move2.x = x22 * x24;
                move2.y = y * x24;
                move2.z = z4 * x24;
            }
            mPosition.setAdd(wantedPosition, move2);
        }
    }
    f32 y2 = mPosition.y;
    s8 slopeFrames = mSlopeFrames;
    if (mShotHeight - y2 < 16.0f) {
        bool v8 = isOnGround();
        if (!v8 && !mHitsWall) {
            mHasLanded = false;
        } else {
            field<s32>(move3, 0x0) = 0;
            field<s32>(move3, 0x8) = 0;
            field<s16>(move3, 0x10) = -1;
            field<s32>(move3, 0xC) = 0;
            field<s32>(move3, 0x14) = 0xFF;
            field<s32>(move3, 0x18) = 0;
            field<s32>(move3, 0x1C) = 0;
            field<f32>(move3, 0x24) = 0.0f;
            field<u8>(move3, 0x28) = 0;
            field<u8>(move3, 0x29) = 1;
            s32 v9 = data_006A134C;
            s32 v10 = data_006A1350;
            field<s32>(groundDelegate, 0x0) = (s32)data_006F4548;
            field<s32>(groundDelegate, 0x8) = v9;
            field<s32>(groundDelegate, 0xC) = v10;
            field<s32>(move3, 0x4) = (s32)groundDelegate;
            field<s32>(groundDelegate, 0x4) = (s32)this;
            field<s32>(move3, 0x20) = (s32)&mPosition;
            lineStart = mPosition;
            f32 y3 = lineStart.y;
            f32 sSinCosTable2 = sSinCosTable[131];
            f32 x29 = (f32)mFrames * 0.5f;
            if (x29 < 1.0f) x = x + x29 * 0.25f;
            f32 sSinCosTable3 = sSinCosTable[130];
            if (x29 >= 1.0f) y2 = 0.5f;
            if (x29 < 1.0f) y2 = x * 0.5f;
            lineStart.y = y3 - y2 / (sSinCosTable3 + sSinCosTable2 * 0.0f);
            field<s32>(move3, 0x1C) = (s32)&lineStart;
            field<s32>(move3, 0x0) = (s32)&lineStart;
            field<s32>(move3, 0xC) = mId;
            field<s32>(move3, 0x14) = 0xD9F;
            mHasLanded = false;
            sCollisionMgr->checkLine((SweepQuery*)move3, 0xF);
            if (!mHasLanded) {
                mPosition = corrected;
                mHitsWall = false;
                bool v13 = isOnGround();
                if (v13 && !mIsFalling) {
                    s32 v14 = (s8)((u8)mSlopeFrames + 1);
                    mSlopeFrames = v14;
                    if (v14 >= 3) mHasLanded = true;
                }
            } else {
                if (mGrazesWall) mPosition = corrected;
                bool v15 = touchesValley();
                if (!v15) {
                    f32 y4 = lineStart.y;
                    if (mPosition.y - 0.5f < y4) mPosition.y = y4 + 0.5f;
                }
            }
        }
    } else {
        mFallMotion.startFall();
        mIsFalling = true;
    }
    if (mSlopeFrames == slopeFrames) mSlopeFrames = 0;
}

void ObjFireBall::updatePosition()
{
    s32 b20[2];
    s32 effect[2];
    f32 y;
    f32 z;
    if (!mIsFalling) {
        if (!mIsBlocked) {
            if (!(mPosition.y < mShotHeight)) {
                f32 velocityY = mVelocity.y - 0.047f;
                mVelocity.y = velocityY;
                if (-1.0f > velocityY) velocityY = -1.0f;
                mVelocity.y = velocityY;
            }
        } else {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
            xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
            if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Break");
            mIsDead = true;
        }
    }
    mPosition.setAdd(mPosition, mVelocity);
    mSpinAngle += 0x19999999;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    mShape->update();
    y = mShotPosition.y;
    if (!(mPosition.y > y)) {
        if (mHasLowCollider) {
            sCollisionMgr->removeCollider(&mLowCollider);
            mHasLowCollider = false;
        }
    } else {
        CollisionShape* lowShape = mLowShape;
        z = mPosition.z;
        lowShape->mPosition.x = mPosition.x;
        lowShape->mPosition.y = y;
        lowShape->mPosition.z = z;
        mLowShape->update();
    }
    EffectLight* effectLight = sLightMgr->mEffectLight;
    field<s32>(b20, 0x0) = mId;
    effectLight->setPosition((EffectLightKind)(s8)mLight, (s32*)b20, &mPosition);
}

void ObjFireBall::breakApart()
{
    s32 query[11];
    s32 below[3];
    s32 delegate[4];
    s32 effect[3];
    f32 x;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    copy<2>((void*)((s32)delegate + 8), (void*)data_006A1354);
    field<s32>(delegate, 0x0) = (s32)data_006F4548;
    field<s32>(delegate, 0x4) = (s32)this;
    field<s32>(query, 0x4) = (s32)delegate;
    field<s32>(query, 0x20) = (s32)&mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(below, 0x0) = bits(mPosition.x);
    field<s32>(below, 0x4) = y;
    field<s32>(below, 0x8) = z;
    field<f32>(below, 0x4) = flt(y) - 3.0f;
    field<s32>(query, 0x1C) = (s32)below;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xD9F;
    sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    if (mIsAboveWater) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Break");
        mIsDead = true;
        return;
    }
    f32 deltaX = mPosition.x - mShotPosition.x;
    f32 deltaZ = mPosition.z - mShotPosition.z;
    if (deltaX * deltaX + deltaZ * deltaZ >= 4.0f) {
        burst();
    } else {
        mBurstsLater = true;
    }
}

// velocity is that of the one who shoots; the part of it along the angle and the part to the side are added to the speed of the ball.
ObjFireBall* ObjFireBall::create(sead::Vector3f* position, sead::Vector3f* velocity, s32 angle, s16 isLv2, s32 ownerId)
{
    s32 param[177];
    f32 sin;
    f32 cos;
    f32 x;
    f32 z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFireBall);
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mParentId = ownerId;
    ((ActorParam*)param)->mPosition = *position;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mArgs[0] = isLv2;
    sinCos(&sin, &cos, angle);
    f32 sinAngle = sin;
    f32 cos2 = cos;
    ((ActorParam*)param)->mArgs[1] = toInt((velocity->x * sinAngle + velocity->y * 0.0f + velocity->z * cos2) * 100000.0f);
    ((ActorParam*)param)->mArgs[2] = toInt((velocity->x * -cos2 + velocity->y * 0.0f + velocity->z * sinAngle) * 100000.0f);
    f32 x5 = velocity->x;
    z = velocity->z;
    ((ActorParam*)param)->mFloatArg = __builtin_sqrtf(x5 * x5 + z * z);
    return (ObjFireBall*)sActorMgr->spawn(((ActorParam*)param), 0);
}

bool ObjFireBall::onMoveContact(ContactInfo* contact)
{
    sead::Vector3f direction;
    f32 x;
    MaterialInfo* materialInfo = getMaterialInfo((u32)(contact->mAttribute & 0x7E0) >> 5);
    if ((materialInfo->mPassFlags & 8) == 0) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 0x18) != 0) {
            s32 y = bits(contact->mNormal.y);
            if (0x3F733333 > y) {
                if (0x3D4CCCCD > y) {
                    direction.setSub(mPosition, mPrevPosition);
                    direction.y = 0.0f;
                    direction.normalize();
                    if (direction.x * contact->mNormal.x + direction.y * contact->mNormal.y + direction.z * contact->mNormal.z >= -0.01f) mGrazesWall = true;
                }
            } else {
                mHitsWall = true;
            }
        }
        s32 material = contact->mAttribute & 0x7E0;
        if (material == 0x180) {
            mHitsWater = true;
        } else if (material == 0x160) {
            mHitsLava = true;
            if ((lsl(1, contact->mAttribute & 0x1F) & 16) != 0) {
                mLavaNormal = contact->mNormal;
                mLavaPosition = contact->mPosition;
            }
        }
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MassGrass || actorId == cActorId_MassGrassDark || actorId == cActorId_MassIceBlock || actorId == cActorId_MojIcePillar || actorId == cActorId_MojIceCube || actorId == cActorId_MojSwitchCandle) return false;
            if (actorId == cActorId_MassTileIce) {
                burst();
                return false;
            }
            if (actorId == cActorId_MojLavaUp && (contact->mAttribute & 0x7E0) == 0x1A0) {
                mLavaNormal = contact->mNormal;
                mLavaPosition = contact->mPosition;
            }
        }
        return onContact(contact);
    }
    return false;
}

// The ball becomes a pillar of fire.
void ObjFireBall::burst()
{
    s32 param[177];
    f32 x;
    if (!mIsBlocked) {
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjFirePillar);
        ((ActorParam*)param)->mPosition.x = mPosition.x;
        f32 y = mPosition.y;
        ((ActorParam*)param)->mPosition.y = y;
        ((ActorParam*)param)->mPosition.z = mPosition.z;
        ((ActorParam*)param)->mPosition.y = y + -0.49f;
        ((ActorParam*)param)->mAngleY = mAngle;
        ((ActorParam*)param)->mParentId = mOwnerId;
        ((ActorParam*)param)->mArgs[0] = mIsLv2 ? 2 : 1;
        ((ActorParam*)param)->mFloatArg = mFloatArg;
        field<s32>(((ActorParam*)param), 0x2C0) |= 1;
        ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
        if (actorBase && (s32)(mFlags & 2) != 0) actorBase->mFlags |= 2;
        mIsDead = true;
    }
}

void ObjFireBall::calc()
{
    sead::Matrix34f matrix;
    sead::Vector3f cross2;
    sead::Vector3f vector;
    sead::Vector3f direction;
    sead::Vector3f up;
    s32 effect[2];
    sead::Vector3f upward;
    sead::Vector3f side;
    sead::Vector3f cross;
    f32 x;
    xlink::EventELink* id;
    f32 y;
    f32 z;
    s32 v28;
    updatePosition();
    if (mIsFalling) {
        if (mFallMotion.updateFall()) mIsDead = true;
        return;
    }
    mHitsWall = false;
    mGrazesWall = false;
    updateCollision();
    if (!mHitsWater || !isOnGround()) {
        if (!mHitsLava || !isOnGround()) {
            if (mLavaNormal.x != 0.0f || mLavaNormal.y != 0.0f || mLavaNormal.z != 0.0f) {
                if (0x3F733333 > bits(mLavaNormal.y)) {
                    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
                    xlink::EventELink* event = NULL;
                    if (!effects) {
                        id = event;
                    } else {
                        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "IntoLavaUpSide");
                        event = ((xlink::HandleELink*)effect)->mEvent;
                        id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
                    }
                    vector.setMul(mLavaNormal, -1.0f);
                    f32 x20 = vector.x;
                    y = vector.y;
                    z = vector.z;
                    direction.x = x20;
                    direction.y = y;
                    direction.z = z;
                    if (event && (u32)event->mId == (u32)(s32)id) {
                        up.x = 0.0f;
                        up.y = 1.0f;
                        up.z = 0.0f;
                        f32 cosine = x20 * 0.0f + y * 1.0f + z * 0.0f;
                        if (!(cosine > 0.0f)) cosine = -cosine;
                        if (cosine > 0.999f) {
                            up.x = 1.0f;
                            up.y = 0.0f;
                        }
                        crossProduct(&cross, &up, &direction);
                        side = cross;
                        side.normalize();
                        crossProduct(&cross2, &direction, &side);
                        upward = cross2;
                        upward.normalize();
                        matrix.m[0][0] = side.x;
                        matrix.m[1][0] = side.y;
                        matrix.m[2][0] = side.z;
                        matrix.m[0][1] = upward.x;
                        matrix.m[1][1] = upward.y;
                        matrix.m[2][1] = upward.z;
                        matrix.m[0][2] = direction.x;
                        matrix.m[1][2] = direction.y;
                        matrix.m[2][2] = direction.z;
                        matrix.m[0][3] = mLavaPosition.x;
                        matrix.m[1][3] = mLavaPosition.y;
                        matrix.m[2][3] = mLavaPosition.z;
                        event->setMatrix(&matrix, 1.0f);
                    }
                } else {
                    ((EventPlayerHost&)*this).playLavaFall();
                }
                playSE(sead::SafeString("SE_FireBall_FALL_WATER"), NULL);
                mIsDead = true;
            } else if (!mIsFalling && !mIsDead && ((mHitsWall && isOnWall()) || (mHasLanded && !touchesValley()))) {
                burst();
            }
        } else {
            ((EventPlayerHost&)*this).playLavaFall();
            playSE(sead::SafeString("SE_FireBall_FALL_WATER"), NULL);
            mIsDead = true;
        }
    } else {
        ((EventPlayerHost&)*this).playWaterFall();
        playSE(sead::SafeString("SE_FireBall_FALL_WATER"), NULL);
        mIsDead = true;
    }
    if (mBurstsLater && !mIsDead) {
        f32 deltaX = mPosition.x - mShotPosition.x;
        f32 deltaZ = mPosition.z - mShotPosition.z;
        if (deltaX * deltaX + deltaZ * deltaZ >= 4.0f) burst();
    }
    if (mIsBlocked || mIsFalling) {
        v28 = 0;
        mStillFrames = v28;
    } else {
        if (mPrevPosition.x != mPosition.x || mPrevPosition.y != mPosition.y || mPrevPosition.z != mPosition.z) {
            mStillFrames = 0;
        } else {
            s32 stillFrames = (s8)((u8)mStillFrames + 1);
            mStillFrames = stillFrames;
            if (stillFrames >= 3) burst();
        }
        f32 moveX = mPosition.x - mPrevPosition.x;
        f32 moveZ = mPosition.z - mPrevPosition.z;
        if (moveX * moveX + moveZ * moveZ < 9.999999e-9f) {
            if (!(mPrevPosition.y <= mPosition.y)) goto L105;
            s32 verticalFrames = (s16)((u16)mVerticalFrames + 1);
            mVerticalFrames = verticalFrames;
            if (verticalFrames < 0x5A) goto L105;
            burst();
            goto L105;
        }
        v28 = 0;
    }
    mVerticalFrames = v28;
L105:;
    mFrames++;
}

bool ObjFireBall::onAttackContact(ContactInfo* contact)
{
    if (!mIsBlocked) {
        HitAttr* queryAttr = contact->mQueryAttr;
        if (queryAttr && (u8)(u16)queryAttr->mDamages[3] == 1) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_MojSwitchCandle || actorId == cActorId_EnemyBigIceGimos) return true;
            }
            mIsBlocked = true;
        }
        if (mFrames < 5) {
            Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor2) {
                s32 actorId2 = actor2->getActorId();
                if (actorId2 == cActorId_MojIceCube) return false;
            }
        }
        return true;
    }
    return false;
}

bool ObjFireBall::onGroundContact(ContactInfo* contact)
{
    mHasLanded = true;
    if ((lsl(1, contact->mAttribute & 0x1F) & 0x18) != 0) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 0.95f) mHasLanded = false;
    }
    if ((contact->mAttribute & 0x7E0) == 0x180) mHasLanded = false;
    return false;
}

bool ObjFireBall::onBelowContact(ContactInfo* contact)
{
    mIsAboveWater = (s32)((u32)(contact->mAttribute & 0x7E0) >> 5) == 0xC ? 1 : 0;
    return true;
}

bool ObjFireBall::onHit(ContactInfo* contact)
{
    mHitInfo.add(getHitAttr(mIsLv2 ? 1 : 0), contact);
    return false;
}

ObjFireBall::ObjFireBall(ActorParam* param)
    : Actor(param), mShape(createCollisionShape(handedUp(6))), mLowShape(createCollisionShape(handedUp(6)))
{
    sead::Vector3f offset;
    s32 ownerId;
    f32 sine;
    sead::Matrix33f matrix;
    f32 cosine;
    sead::Vector3f sideVelocity;
    sead::Vector3f direction;
    mSpinAngle = 0;
    mIsFalling = false;
    mHitsWall = false;
    mHitsWater = false;
    mHitsLava = false;
    mHasLanded = false;
    mIsAboveWater = false;
    mLavaNormal.x = 0.0f;
    mLavaNormal.y = 0.0f;
    mLavaNormal.z = 0.0f;
    mOwnerId = 0;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mScale;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = false;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    mFrames = 0;
    mBurstsLater = false;
    mIsBlocked = false;
    mSlopeFrames = 0;
    mStillFrames = 0;
    mVerticalFrames = 0;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = data_006A1334;
    mHitDelegate.mFunction[1] = data_006A1338;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = data_006A133C;
    mAttackDelegate.mFunction[1] = data_006A1340;
    mLight = 0xD;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_FieldDark) {
        s32 stage = sStageMgr2->mLocation.mStage;
        if (stage == 2 || stage == 3 || stage == 4) mLight = 0xE;
    }
    mShotPosition = mPosition;
    mHasLowCollider = true;
    makeVector(&direction, mAngle, 1.0f);
    direction.y = 0.0f;
    sWorldRenderer->makeTiltMatrix(&matrix, &direction, 1.0f, 0.5f);
    offset.x = 0.0f;
    offset.y = 0.5f;
    offset.z = 0.0f;
    transformVector(&offset, &matrix, &offset);
    mPosition.setAdd(mPosition, offset);
    s32 args = (u16)param->mArgs[0];
    if (args != 0) args = 1;
    mIsLv2 = args;
    mOwnerId = param->mParentId;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    field<f32>(mShape, 0x58) = 0.5f;
    mShape->update();
    CollisionShape* lowShape = mLowShape;
    lowShape->mPosition = mPosition;
    field<f32>(mLowShape, 0x58) = 0.5f;
    mLowShape->update();
    mScale.x = 0.75f;
    mScale.y = 0.75f;
    mScale.z = 0.75f;
    mCollider.mShape = mShape;
    ownerId = mId;
    mCollider.setOwner(&ownerId);
    mLowCollider.mShape = mLowShape;
    ownerId = mId;
    mLowCollider.setOwner(&ownerId);
    HitAttr* hitAttr = getHitAttr(mIsLv2 ? 1 : 0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    HitAttr* attackAttr = getHitAttr(mIsLv2 ? 1 : 0);
    ownerId = mId;
    initCollider(&mCollider, mShape, attackAttr, &ownerId, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
    HitAttr* lowAttackAttr = getHitAttr(mIsLv2 ? 1 : 0);
    ownerId = mId;
    initCollider(&mLowCollider, mLowShape, lowAttackAttr, &ownerId, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        s32 damage = mIsLv2 ? 8 : 4;
        mCollider.mAttr.mDamage = damage;
        mLowCollider.mAttr.mDamage = damage;
    }
    mShotHeight = mPosition.y;
    sinCos(&sine, &cosine, mAngle);
    f32 speed = 0.17f + (f32)param->mArgs[1] * 0.00001f;
    mVelocity.z = cosine * speed;
    mVelocity.x = sine * speed;
    mVelocity.y = 0.38f;
    f32 sideSpeed = (f32)param->mArgs[2] * 0.00001f;
    sideVelocity.x = -(cosine * sideSpeed);
    sideVelocity.y = 0.0f;
    sideVelocity.z = sine * sideSpeed;
    mVelocity.setAdd(mVelocity, sideVelocity);
    playSE("SE_FireBall_SHOT", NULL);
    EffectLight* effectLight = sLightMgr->mEffectLight;
    ownerId = mId;
    effectLight->start((EffectLightKind)(s8)mLight, &ownerId, &mPosition);
}

ObjFireBall::~ObjFireBall()
{

}
