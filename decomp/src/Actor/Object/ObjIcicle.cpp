#include "Actor/Object/ObjIcicle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjIceFloating.hpp"
#include "Actor/Object/ObjIceFloor.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

extern s32 data_006A188C;
extern s32 data_006A1890;
extern s32 data_006A1894;
extern s32 data_006A1898;
extern s32 data_006A189C;
extern s32 data_006A18A0;

// A floor that is already in this place starts anew instead.
void ObjIceFloor::create(sead::Vector3f* position, s32 isLv2, f32 size)
{
    s32 param[181];
    f32 x1;
    f32 x16;
    f32 x17;
    f32 x;
    ActorBase* floor;
    s32 z;
    field<f32>(param, 0x2CC) = size;
    field<f32>(param, 0x2D0) = x1;
    field<f32>(param, 0x2C4) = x16;
    field<f32>(param, 0x2C8) = x17;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjIceFloor, sActorMgr2->mTable.mActors);
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        for (;;) {
            floor = *p;
            floor = sead::DynamicCast<ObjIceFloor>(floor);
            if (floor) {
                s32 v2 = (s32)((u8*)floor + 0x3D0);
                if (field<f32>(floor, 0x3D0) == position->x && field<f32>(v2, 0x8) == position->z) {
                    s32 v3 = (s32)((u8*)floor + 0x400);
                    if (field<u8>(floor, 0x429) != 0 && (field<u8>(v3, 0x24) != 0 || field<u8>(v3, 0x25) == 0)) break;
                }
            }
            ActorBase** p3 = sActorMgr->findNextActor(cActorId_ObjIceFloor, &p[1]);
            p = p3;
            if (p3 == end) goto L4C;
        }
        field<s32>(floor, 0x418) = 0x168;
        return;
    }
L4C:;
    field<s32>(param, 0x20) = 0;
    field<s32>(param, 0x24) = 0;
    field<s32>(param, 0x1C) = 0;
    field<s32>(param, 0x48) = 0;
    field<s32>(param, 0x4C) = 0;
    field<s32>(param, 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    field<s32>(param, 0x0) = (s32)ActorProfile::get(cActorId_ObjIceFloor);
    s32 x9 = bits(position->x);
    s32 y = bits(position->y);
    z = bits(position->z);
    field<s32>(param, 0x20) = 0;
    f32 x10 = 1.0f;
    field<s32>(param, 0x4) = x9;
    field<s32>(param, 0x8) = y;
    field<s32>(param, 0xC) = z;
    field<f32>(param, 0x10) = size;
    field<f32>(param, 0x14) = x10;
    field<f32>(param, 0x18) = size;
    field<u16>(param, 0x50) = sMapMgr->getCurrentRoom();
    if (isLv2 == 0) x10 = 0.0f;
    field<f32>(param, 0x44) = x10;
    sActorMgr->requestSpawn((ActorParam*)param);
}

void ObjIceFloating::create(sead::Vector3f* position, s32 isLv2)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjIceFloating);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    f32 x2 = 1.0f;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mScale.x = x2;
    ((ActorParam*)param)->mScale.y = x2;
    ((ActorParam*)param)->mScale.z = x2;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    if (isLv2 == 0) x2 = 0.0f;
    ((ActorParam*)param)->mFloatArg = x2;
    sActorMgr->spawn(((ActorParam*)param), 0);
}

void ObjIcicle::updateCollision()
{
    sead::Vector3f offset2;
    s32 query[15];
    s32 b84[11];
    sead::Vector3f offset;
    sead::Vector3f start;
    sead::Vector3f end;
    if (mIsDropping) {
        field<s16>(b84, 0x10) = -1;
        field<s32>(b84, 0x0) = 0;
        field<s32>(b84, 0x4) = 0;
        field<s32>(b84, 0x8) = 0;
        field<s32>(b84, 0xC) = 0;
        field<s32>(b84, 0x14) = 0xFF;
        field<s32>(b84, 0x18) = 0;
        field<s32>(b84, 0x1C) = 0;
        field<s32>(b84, 0x20) = 0;
        field<f32>(b84, 0x24) = 0.0f;
        field<u8>(b84, 0x28) = 0;
        field<u8>(b84, 0x29) = 1;
        memcpy(query, b84, 0x2A);
        field<f32>(query, 0x2C) = 0.0f;
        copy<3>((void*)((s32)query + 0x30), (void*)&sead::Vector3f::zero);
        field<s32>(query, 0x4) = (s32)&mMoveDelegate;
        field<s32>(query, 0x20) = (s32)&mPrevPosition;
        field<s32>(query, 0x1C) = (s32)&mPosition;
        field<s32>(query, 0x0) = 0;
        f32 x = mSize.x;
        f32 y = mSize.y;
        f32 z = mSize.z;
        field<f32>(query, 0x2C) = __builtin_sqrtf(x * x + y * y + z * z) * 0.5f;
        field<s32>(query, 0xC) = mId;
        field<s32>(query, 0x14) = 0xC9F;
        clearContacts();
        sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
        if (mHasHit) {
            mHasHit = false;
            mHitsLava = false;
            mHitsWater = false;
            f32 halfWidth = mSize.x * 0.5f;
            f32 halfHeight = (mSize.y - halfWidth * 2.0f) * 0.5f;
            offset.x = 0.0f;
            offset.y = halfHeight;
            offset.z = 0.0f;
            start.setSub(mPrevPosition, offset);
            field<s32>(query, 0x20) = (s32)&start;
            end.setSub(mPosition, offset);
            field<s32>(query, 0x1C) = (s32)&end;
            field<f32>(query, 0x2C) = halfWidth;
            clearContacts();
            sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
            bool hasHit = mHasHit;
            if (!hasHit || !mHitsLava) {
                mHasHit = false;
                checkCorners((SphereSweepQuery*)query, &mPrevPosition, &mPosition);
                s32 v10 = mHasHit | hasHit;
                if (v10 != 0) v10 = 1;
                mHasHit = v10;
                if (v10 == 0) {
                    offset2.x = 0.0f;
                    offset2.y = halfHeight;
                    offset2.z = 0.0f;
                    start.setAdd(mPrevPosition, offset2);
                    field<s32>(query, 0x20) = (s32)&start;
                    end.setAdd(mPosition, offset2);
                    field<s32>(query, 0x1C) = (s32)&end;
                    field<f32>(query, 0x2C) = halfWidth;
                    clearContacts();
                    sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
                }
            }
        }
    }
}

void ObjIcicle::updatePosition()
{
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f vector;
    f32 scaleRate;
    f32 y;
    f32 z;
    if (mIsDropping && !mIsFalling) {
        f32 velocityY = mVelocity.y - 0.025f;
        mVelocity.y = velocityY;
        if (velocityY < -0.6f) velocityY = -0.6f;
        mVelocity.y = velocityY;
    }
    mPosition.setAdd(mPosition, mVelocity);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    s32 frames = mFrames;
    if (!mIsDropping) {
        f32 growth = (f32)frames * 0.05f;
        if (growth > 1.0f) growth = 1.0f;
        scaleRate = growth * 1.3f;
    } else {
        f32 fallRate = (f32)frames * 0.033333335f;
        if (fallRate > 1.0f) fallRate = 1.0f;
        scaleRate = 1.3f + fallRate * -0.29999995f;
    }
    ActorModel* model2 = mModel;
    if (scaleRate < 0.01f) scaleRate = 0.01f;
    vector.setMul(mScale, scaleRate);
    f32 x12 = vector.x;
    y = vector.y;
    z = vector.z;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = x12;
    model2->mScale.y = y;
    model2->mScale.z = z;
    mModel->updateMatrix();
    if (!mIsFalling && mDropStartY - mPosition.y >= 22.0f) {
        mFallMotion.startFall();
        mIsFalling = true;
    }
    CollisionShape* shape = mShape;
    offset.x = 0.0f;
    offset.y = 0.3f;
    offset.z = 0.0f;
    vector2.setSub(mPosition, offset);
    shape->mPosition = vector2;
    mShape->update();
    if (mIsDropping) mShadow->followActor();
}

void ObjIcicle::checkCorners(SphereSweepQuery* query, sead::Vector3f* start, sead::Vector3f* end)
{
    s32 cornerQuery[15];
    sead::Vector3f corner;
    sead::Vector3f cornerStart;
    sead::Vector3f cornerEnd;
    s32 y;
    f32 height = mSize.y - 0.26f;
    f32 x2 = mSize.x;
    copy<8>(cornerQuery, query);
    sead::Vector3f* start2 = query->mStart;
    s32 length = bits(query->mLength);
    s32 v = field<s32>(query, 0x28);
    s32 radius = bits(query->mRadius);
    s32 x3 = bits(query->mOrigin.x);
    y = bits(query->mOrigin.y);
    field<s32>(cornerQuery, 0x38) = bits(query->mOrigin.z);
    f32 halfWidth = (x2 - 0.26f) * 0.5f;
    field<s32>(cornerQuery, 0x30) = x3;
    field<s32>(cornerQuery, 0x34) = y;
    field<s32>(cornerQuery, 0x20) = (s32)start2;
    field<s32>(cornerQuery, 0x24) = length;
    field<s32>(cornerQuery, 0x28) = v;
    field<s32>(cornerQuery, 0x2C) = radius;
    s32 i = 0;
    while (!mHitsLava) {
        s32 j = 0;
        while (!mHitsLava) {
            corner.x = (f32)(i == 0 ? -1 : 1) * halfWidth;
            corner.y = -(height * 0.5f);
            corner.z = (f32)(j == 0 ? -1 : 1) * halfWidth;
            cornerStart.setAdd(*start, corner);
            field<s32>(cornerQuery, 0x20) = (s32)&cornerStart;
            cornerEnd.setAdd(*end, corner);
            field<s32>(cornerQuery, 0x1C) = (s32)&cornerEnd;
            field<f32>(cornerQuery, 0x2C) = 0.13f;
            clearContacts();
            sCollisionMgr->checkSphere((SphereSweepQuery*)cornerQuery, 0xF, 2.0f, 4.0f);
            j++;
            if (j >= 2) break;
        }
        i++;
        if (i >= 2) break;
    }
}

// Returns the id of the new block, or 0.
s32 ObjIcicle::create(s32 ownerId, sead::Vector3f* position, s32 isLv2, f32 scaleX, f32 scaleZ, f32 scaleY)
{
    s32 param[177];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjIcicle);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mScale.x = scaleX;
    ((ActorParam*)param)->mScale.y = scaleY;
    ((ActorParam*)param)->mScale.z = scaleZ;
    ((ActorParam*)param)->mRoom = -1;
    ((ActorParam*)param)->mParentId = ownerId;
    ((ActorParam*)param)->mFloatArg = isLv2 != 0 ? 1.0f : 0.0f;
    field<s32>(((ActorParam*)param), 0x2C0) |= 1;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    return actorBase->mId;
}

bool ObjIcicle::onMoveContact(ContactInfo* contact)
{
    f32 y;
    u16 attribute = contact->mAttribute;
    s32 code = lsl(1, attribute & 0x1F);
    if ((code & 128) == 0) {
        if ((code & 2) != 0) {
            if ((s32)((u32)(attribute & 0x7E0) >> 5) == 0x16) return false;
            mHasHit = true;
            return true;
        }
        if ((code & 16) == 0) {
            if ((code & 0x18) != 0) goto L15;
        } else {
            if ((s32)((u32)(attribute & 0x7E0) >> 5) == 0xB) return false;
            if ((code & 0x18) != 0) goto L15;
        }
        if ((code & 0xD80) != 0) return false;
    } else {
        s32 material = (u32)(attribute & 0x7E0) >> 5;
        if (material != 6) {
            if (material != 0xB) {
                if (material == 0xC) {
                    mHasHit = true;
                    if (!mHitsWater) {
                        mHitPosition = mPosition;
                        mHitPosition.y = contact->mPosition.y;
                    } else {
                        y = mHitPosition.y;
                        f32 y2 = contact->mPosition.y;
                        if (y > y2) y = y2;
                        mHitPosition.y = y;
                    }
                    mHitsWater = true;
                    return false;
                }
                if (material != 0xD) return false;
            }
            mHasHit = true;
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_MojLavaUp) return true;
            }
            if (!mHasHit || !mHitsLava || contact->mPosition.y > mHitPosition.y) mHitPosition = contact->mPosition;
            mHitsLava = true;
            return true;
        }
    }
L15:;
    mHasHit = true;
    return false;
}

void ObjIcicle::shatter(bool hasEffect)
{
    if (hasEffect) ((EventPlayerHost&)*this).playBreak();
    mIsDead = true;
    playSE(sead::SafeString("SE_Icicle_BREAK"), NULL);
}

void ObjIcicle::calc()
{
    s32 b20bc[15];
    s32 b80[11];
    sead::Vector3f vector;
    sead::Vector3f offset;
    sead::Vector3f below;
    f32 x;
    bool hitsWater;
    f32 y;
    f32 z;
    mFrames++;
    updatePosition();
    if (!mIsFalling) {
        if (mIsWaitingToDrop) {
            s32 dropDelay = mDropDelay - 1;
            mDropDelay = dropDelay;
            if (dropDelay <= 0) {
                mIsWaitingToDrop = false;
                mIsDropping = true;
                mFrames = 0;
                mDropStartY = mPosition.y;
                mVelocity.y = 0.0f;
                mShadow->followActor();
                sCollisionMgr->addCollider(&mCollider, mLayer);
                playSE(sead::SafeString("SE_Icicle_FALL"), NULL);
                if (mIsFalling) return;
            }
        }
        if (!mIsDead) {
            mHasHit = false;
            mHitsLava = false;
            mHitsWater = false;
            updateCollision();
            if (mHasHit) {
                if (!mHitsLava) {
                    hitsWater = mHitsWater;
                    if (hitsWater) {
                        if (mLeavesFloatingIce) goto L7E;
                        mLeavesFloatingIce = true;
                        goto L7E;
                    }
                } else {
                    Course course = sStageMgr->mLocation.mCourse;
                    if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) ObjIceFloor::create(&mHitPosition, mIsLv2, mFloorSize);
                    ((EventPlayerHost&)*this).playBreak();
                    mIsDead = true;
                    playSE(sead::SafeString("SE_Icicle_BREAK"), NULL);
                    if (mHitsWater) goto L7B;
                    hitsWater = mHitsLava;
                    if (hitsWater) {
                        ((EventPlayerHost&)*this).playBreak();
                        mIsDead = true;
                        playSE(sead::SafeString("SE_Icicle_BREAK"), NULL);
                        goto L7B;
                    }
                }
                field<s16>(b80, 0x10) = -1;
                field<s32>(b80, 0x0) = 0;
                field<s32>(b80, 0x4) = 0;
                field<s32>(b80, 0x8) = 0;
                field<s32>(b80, 0xC) = 0;
                field<s32>(b80, 0x14) = 0xFF;
                field<s32>(b80, 0x18) = 0;
                field<s32>(b80, 0x1C) = 0;
                field<s32>(b80, 0x20) = 0;
                field<f32>(b80, 0x24) = 0.0f;
                field<u8>(b80, 0x28) = 0;
                field<u8>(b80, 0x29) = 1;
                memcpy(b20bc, b80, 0x2A);
                field<f32>(b20bc, 0x2C) = 0.0f;
                f32 depth = 0.26f;
                copy<3>((void*)((s32)b20bc + 0x30), (void*)&sead::Vector3f::zero);
                field<s32>(b20bc, 0x4) = (s32)&mMoveDelegate;
                field<s32>(b20bc, 0x0) = 0;
                field<s32>(b20bc, 0xC) = mId;
                field<s32>(b20bc, 0x14) = 0xC9F;
                while (!mHitsLava) {
                    mHasHit = false;
                    offset.x = 0.0f;
                    offset.y = depth;
                    offset.z = 0.0f;
                    vector.setSub(mPosition, offset);
                    y = vector.y;
                    z = vector.z;
                    below.x = vector.x;
                    below.y = y;
                    below.z = z;
                    checkCorners((SphereSweepQuery*)b20bc, &mPosition, &below);
                    if (depth > 0.5f) break;
                    depth += 0.26f;
                }
                mHasHit = true;
                if (!mHitsLava) {
                    ((EventPlayerHost&)*this).playBreak();
                    mIsDead = true;
                    playSE(sead::SafeString("SE_Icicle_BREAK"), NULL);
                }
            }
        L7B:;
            if (!mLeavesFloatingIce) return;
        L7E:;
            if (mPosition.y <= mHitPosition.y) {
                ObjIceFloating::create(&mHitPosition, mIsLv2);
                mPosition = mHitPosition;
                mIsDead = true;
                playSE(sead::SafeString("SE_Icicle_BREAK"), NULL);
            }
        }
    } else if (mFallMotion.updateFall()) {
        ((EventPlayerHost&)*this).playValley();
        mIsDead = true;
    }
}

bool ObjIcicle::onAttackContact(ContactInfo* contact)
{
    return true;
}

bool ObjIcicle::onHit(ContactInfo* contact)
{
    mHitInfo.add(getHitAttr(mIsLv2 ? 1 : 0), contact);
    return false;
}

void ObjIcicle::drop(s32 delay)
{
    mShadow->setVisible(true);
    if (delay != 0) {
        mDropDelay = delay;
        mIsWaitingToDrop = true;
        mShadow->followActor();
        return;
    }
    mIsDropping = true;
    mFrames = 0;
    mDropStartY = mPosition.y;
    mVelocity.y = 0.0f;
    mShadow->followActor();
    sCollisionMgr->addCollider(&mCollider, mLayer);
    playSE(sead::SafeString("SE_Icicle_FALL"), NULL);
}

ObjIcicle::ObjIcicle(ActorParam* param)
    : Actor(param), mShape(createShape(0))
{
    s32 b1058[9];
    s32 b44;
    s32 b28;
    f32 x;
    mIsFalling = false;
    mFallMotion.mActor = this;
    mFallMotion.mScale = &mScale;
    mFallMotion.mVelocity = &mVelocity;
    mFallMotion.mFramesLeft = 0;
    mFallMotion.mHasSound = false;
    mFallMotion.mHasFallSound = false;
    mFallMotion.mIsLarge = false;
    mFallMotion.mPlaysValley = true;
    mFrames = 0;
    mLeavesFloatingIce = false;
    mShadow = NULL;
    mIsDropping = false;
    mIsWaitingToDrop = false;
    f32 x5 = sead::Vector3f::ones.x;
    f32 vector3f = flt((s32)data_007A9258);
    mScale.z = flt((s32)data_007A925C);
    mScale.x = x5;
    mScale.y = vector3f;
    s32 v3 = data_006A188C;
    s32 v2 = data_006A1890;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v3;
    mHitDelegate.mFunction[1] = v2;
    s32 v5 = data_006A1894;
    s32 v4 = data_006A1898;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v5;
    mAttackDelegate.mFunction[1] = v4;
    s32 v6 = data_006A189C;
    mMoveDelegate.mFunction[1] = data_006A18A0;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v6;
    mIsLv2 = param->mFloatArg != 0.0f ? 1 : 0;
    CollisionShape* shape = mShape;
    shape->mPosition = mPosition;
    CollisionShape* shape2 = mShape;
    field<s32>(shape2, 0x58) = bits(param->mScale.x);
    field<s32>(shape2, 0x5C) = bits(param->mScale.y);
    field<s32>(shape2, 0x60) = bits(param->mScale.z);
    CollisionShape* shape3 = mShape;
    field<s32>(shape3, 0x58) = field<s32>(shape3, 0x60);
    CollisionShape* shape4 = mShape;
    field<f32>(shape4, 0x5C) += 0.6f;
    mSize = param->mScale;
    mFloorSize = mSize.x;
    f32 x6 = mSize.x * 0.995f;
    mSize.x = x6;
    mSize.z = x6;
    mModel = createModel(0, 0, 0, true, 0, 0);
    mCollider.mShape = mShape;
    b28 = mId;
    mCollider.setOwner(&b28);
    HitAttr* hitAttr2 = getHitAttr(mIsLv2 ? 1 : 0);
    b44 = mId;
    initCollider(&mCollider, mShape, hitAttr2, &b44, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) mCollider.mAttr.mDamage = 4;
    sCollisionMgr->removeCollider(&mCollider);
    mLayer = hitAttr2->mLayer;
    HitAttr* hitAttr3 = getHitAttr(mIsLv2 ? 1 : 0);
    mHitAttr = hitAttr3;
    mDefaultHitAttr = hitAttr3;
    mDropStartY = mPosition.y;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Shadow* shadow = createShadow(0);
    mShadow = shadow;
    shadow->setVisible(false);
    new (b1058) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    bool isLv2 = mIsLv2;
    if (isLv2) isLv2 = true;
    field<s32>(b1058, 0x18) = isLv2;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b1058, NULL);
    updatePosition();
    playSE(sead::SafeString("SE_Icicle_APPEAR"), NULL);
}

ObjIcicle::~ObjIcicle()
{

}
