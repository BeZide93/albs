#include "Actor/Object/ObjSwordBeam.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MaterialInfo.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/ReactionNames.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 func_003521F0(void*, s32);
extern f32 data_006A2C64;
extern f32 data_006A2C68;
extern s32 data_006A2C6C;
extern s32 data_006A2C70;
extern f32 data_006A2C74;
extern f32 data_006A2C78;
extern s32 data_006A2C7C;
extern s32 data_006A2C80;
extern u8 data_006A2C84[];

void ObjSwordBeam::updateMatrix()
{
    sead::Matrix34f translation;
    sead::Matrix34f scaling;
    sead::Matrix34f placement;
    sead::Matrix34f rotation;
    f32 x;
    scaling.m[0][0] = mScale.x;
    scaling.m[0][1] = 0.0f;
    scaling.m[0][2] = 0.0f;
    scaling.m[1][0] = 0.0f;
    scaling.m[1][1] = mScale.y;
    scaling.m[1][2] = 0.0f;
    scaling.m[2][0] = 0.0f;
    scaling.m[2][1] = 0.0f;
    scaling.m[2][2] = mScale.z;
    scaling.m[0][3] = 0.0f;
    scaling.m[1][3] = 0.0f;
    scaling.m[2][3] = 0.0f;
    makeRotation(&rotation, 0, mAngle, 0);
    translation.m[0][0] = 1.0f;
    translation.m[0][1] = 0.0f;
    translation.m[0][2] = 0.0f;
    translation.m[1][0] = 0.0f;
    translation.m[1][1] = 1.0f;
    translation.m[1][2] = 0.0f;
    translation.m[2][0] = 0.0f;
    translation.m[2][1] = 0.0f;
    translation.m[2][2] = 1.0f;
    translation.m[0][3] = mCenter.x;
    translation.m[1][3] = mCenter.y;
    translation.m[2][3] = mCenter.z;
    multiplyMatrix(&placement, &translation, &rotation);
    multiplyMatrix(&mMatrix, &placement, &scaling);
}

void ObjSwordBeam::getTipPosition(sead::Vector3f* out, sead::Vector3f* position, bool isReversed)
{
    sead::Vector3f signedOffset;
    f32 sinAngle;
    s32 cosAngle[2];
    sead::Vector3f offset;
    sead::Vector3f vector;
    f32 x;
    *out = *position;
    sinCos(&sinAngle, (f32*)cosAngle, mAngle);
    f32 x5 = sinAngle * 0.65f;
    f32 height = mHeight;
    offset.z = field<f32>(cosAngle, 0x0) * 0.65f;
    offset.x = x5;
    offset.y = height;
    vector.setMul(offset, (f32)(isReversed ? -1 : 1));
    signedOffset = vector;
    out->setAdd(*out, signedOffset);
}

bool ObjSwordBeam::filterHit(ContactInfo* contact)
{
    s32 isBeam;
    if (!mIsDead) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_ObjSwordBeam) {
                isBeam = 1;
                return isBeam;
            }
        }
    }
    isBeam = 0;
    return isBeam;
}

bool ObjSwordBeam::onWallContact(ContactInfo* contact, s32 a2, s32 a3)
{
    s32 b120[61];
    CollisionBody* checkedBody;
    f32 x;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x1F) == 6) {
        if ((attribute & 0x7E0) == 0x300 && (s32)(mTimer.mDuration - mTimer.mTime) > 2) {
            mTimer.mDuration = 2;
            mTimer.mRate = 0.5f;
            mTimer.mTime = 0;
        }
    } else {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y <= 0.99f) {
            MaterialInfo* materialInfo = getMaterialInfo((u32)(attribute & 0x7E0) >> 5);
            if ((materialInfo->mPassFlags & 2) == 0 && (lsl(1, contact->mAttribute & 0x1F) & 128) == 0) {
                field<s32>(b120, 0x0) = 0;
                field<s32>(b120, 0x4) = 0;
                field<s32>(b120, 0x8) = 0;
                field<f32>(b120, 0x18) = 1.0f;
                field<u16>(b120, 0x68) = 0x1F;
                field<s32>(b120, 0x68) = 0x1F;
                field<u16>(b120, 0x64) = field<u16>(b120, 0x68);
                if (!sCollisionMgr->getCheckedTriangle((CollisionTriangle*)b120, 0x3F7D70A4, a3)) {
                    checkedBody = getCheckedBody();
                    if (!checkedBody) return (s32)checkedBody;
                    CollisionShape* shape = checkedBody->mShape;
                    if (!shape) goto L10F;
                    field<f32>(b120, 0x70) = 3.40282347e38f;
                    field<f32>(b120, 0x74) = 3.40282347e38f;
                    field<f32>(b120, 0x78) = 3.40282347e38f;
                    field<f32>(b120, 0x7C) = -3.40282347e38f;
                    field<f32>(b120, 0x80) = -3.40282347e38f;
                    field<f32>(b120, 0x84) = -3.40282347e38f;
                    field<f32>(b120, 0x8C) = 0.2f;
                    field<f32>(b120, 0x90) = 0.15f;
                    field<f32>(b120, 0x94) = 0.2f;
                    ((sead::Vector3f*)((s32)b120 + 0x98))->setAdd(mTipPosition, *(sead::Vector3f*)((s32)b120 + 0x8C));
                    ((sead::BoundBox3f*)((s32)b120 + 0x70))->merge((sead::Vector3f*)((s32)b120 + 0x98));
                    ((sead::Vector3f*)((s32)b120 + 0x98))->setSub(mTipPosition, *(sead::Vector3f*)((s32)b120 + 0x8C));
                    ((sead::BoundBox3f*)((s32)b120 + 0x70))->merge((sead::Vector3f*)((s32)b120 + 0x98));
                    f32 x13 = field<f32>(b120, 0x70);
                    f32 x14 = shape->mMax.x;
                    if (!(shape->mMin.x <= field<f32>(b120, 0x7C)) || !(x13 <= x14)) goto L10F;
                    f32 x15 = field<f32>(b120, 0x74);
                    f32 y2 = shape->mMax.y;
                    if (!(shape->mMin.y <= field<f32>(b120, 0x80)) || !(x15 <= y2)) goto L10F;
                    f32 x16 = field<f32>(b120, 0x78);
                    f32 z = shape->mMax.z;
                    if (!(shape->mMin.z <= field<f32>(b120, 0x84)) || !(x16 <= z)) goto L10F;
                } else {
                    field<f32>(b120, 0xB8) = 3.40282347e38f;
                    field<f32>(b120, 0xBC) = 3.40282347e38f;
                    field<f32>(b120, 0xC0) = 3.40282347e38f;
                    field<f32>(b120, 0xC4) = -3.40282347e38f;
                    field<f32>(b120, 0xC8) = -3.40282347e38f;
                    field<f32>(b120, 0xCC) = -3.40282347e38f;
                    field<f32>(b120, 0x70) = 0.2f;
                    field<f32>(b120, 0x74) = 0.15f;
                    field<f32>(b120, 0x78) = 0.2f;
                    ((sead::Vector3f*)((s32)b120 + 0x7C))->setAdd(mTipPosition, *(sead::Vector3f*)((s32)b120 + 0x70));
                    ((sead::BoundBox3f*)((s32)b120 + 0xB8))->merge((sead::Vector3f*)((s32)b120 + 0x7C));
                    ((sead::Vector3f*)((s32)b120 + 0x7C))->setSub(mTipPosition, *(sead::Vector3f*)((s32)b120 + 0x70));
                    ((sead::BoundBox3f*)((s32)b120 + 0xB8))->merge((sead::Vector3f*)((s32)b120 + 0x7C));
                    field<f32>(b120, 0x90) = 3.40282347e38f;
                    field<f32>(b120, 0x94) = 3.40282347e38f;
                    field<f32>(b120, 0x98) = 3.40282347e38f;
                    field<f32>(b120, 0x9C) = -3.40282347e38f;
                    field<f32>(b120, 0xA0) = -3.40282347e38f;
                    field<f32>(b120, 0xA4) = -3.40282347e38f;
                    f32 x29 = field<f32>(b120, 0x1C);
                    field<f32>(b120, 0x6C) = x29;
                    f32 x30 = field<f32>(b120, 0x20);
                    field<f32>(b120, 0x70) = x30;
                    f32 x31 = field<f32>(b120, 0x24);
                    field<f32>(b120, 0x74) = x31;
                    f32 x32 = field<f32>(b120, 0x30);
                    f32 x33 = field<f32>(b120, 0x38);
                    f32 x34 = field<f32>(b120, 0x3C);
                    f32 x35 = field<f32>(b120, 0x34);
                    f32 x36 = field<f32>(b120, 0x28);
                    f32 x37 = field<f32>(b120, 0x2C);
                    f32 x38 = field<f32>(b120, 0x4C);
                    f32 x39 = field<f32>(b120, 0x50);
                    f32 x40 = field<f32>(b120, 0x54);
                    f32 x41 = x32 * x33 - x37 * x34;
                    f32 x42 = x37 * x35 - x36 * x33;
                    f32 x43 = x36 * x34 - x32 * x35;
                    f32 x44 = x41 * x38 + x43 * x39 + x42 * x40;
                    if (!(x44 > 0.0f)) {
                        field<f32>(b120, 0x78) = x29;
                        field<f32>(b120, 0x7C) = x30;
                        field<f32>(b120, 0x80) = x31;
                    } else {
                        f32 x45 = field<f32>(b120, 0x60) / x44;
                        field<f32>(b120, 0x78) = x29 + x41 * x45;
                        field<f32>(b120, 0x7C) = x30 + x43 * x45;
                        field<f32>(b120, 0x80) = x31 + x42 * x45;
                    }
                    f32 x46 = field<f32>(b120, 0x48);
                    f32 x47 = field<f32>(b120, 0x44);
                    f32 x48 = field<f32>(b120, 0x40);
                    f32 x49 = x46 * x37 - x47 * x32;
                    f32 x50 = x47 * x36 - x48 * x37;
                    f32 x51 = x48 * x32 - x46 * x36;
                    f32 x52 = x49 * x38 + x51 * x39 + x50 * x40;
                    if (!(x52 > 0.0f)) {
                        field<f32>(b120, 0x84) = x29;
                        field<f32>(b120, 0x88) = x30;
                        field<f32>(b120, 0x8C) = x31;
                    } else {
                        f32 x53 = field<f32>(b120, 0x60) / x52;
                        field<f32>(b120, 0x84) = x29 + x49 * x53;
                        field<f32>(b120, 0x88) = x30 + x51 * x53;
                        field<f32>(b120, 0x8C) = x31 + x50 * x53;
                    }
                    ((sead::BoundBox3f*)((s32)b120 + 0x90))->merge((sead::Vector3f*)((s32)b120 + 0x6C));
                    ((sead::BoundBox3f*)((s32)b120 + 0x90))->merge((sead::Vector3f*)((s32)b120 + 0x78));
                    ((sead::BoundBox3f*)((s32)b120 + 0x90))->merge((sead::Vector3f*)((s32)b120 + 0x84));
                    f32 x60 = field<f32>(b120, 0xC4);
                    f32 x61 = field<f32>(b120, 0x90);
                    if (!(field<f32>(b120, 0xB8) <= field<f32>(b120, 0x9C)) || !(x61 <= x60)) goto L10F;
                    f32 x62 = field<f32>(b120, 0xC8);
                    f32 x63 = field<f32>(b120, 0x94);
                    if (!(field<f32>(b120, 0xBC) <= field<f32>(b120, 0xA0)) || !(x63 <= x62)) goto L10F;
                    f32 x64 = field<f32>(b120, 0xCC);
                    f32 x65 = field<f32>(b120, 0x98);
                    if (!(field<f32>(b120, 0xC0) <= field<f32>(b120, 0xA4)) || !(x65 <= x64)) goto L10F;
                }
                mHasHitWall = true;
                return false;
            }
        }
    }
L10F:;
    checkedBody = NULL;
    return (s32)checkedBody;
}

bool ObjSwordBeam::checkWall(bool isFirst)
{
    sead::Vector3f end2;
    sead::Vector3f move2;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Vector3f move;
    s32 query[15];
    s32 b74[11];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 z;
    f32 y;
    s32 hasHit;
    f32 x26;
    f32 x;
    field<s32>(b74, 0x0) = 0;
    field<s32>(b74, 0x4) = 0;
    field<s32>(b74, 0x8) = 0;
    field<s32>(b74, 0xC) = 0;
    field<s16>(b74, 0x10) = -1;
    field<s32>(b74, 0x14) = 0xFF;
    field<s32>(b74, 0x18) = 0;
    field<s32>(b74, 0x1C) = 0;
    field<s32>(b74, 0x20) = 0;
    field<f32>(b74, 0x24) = 0.0f;
    field<u8>(b74, 0x28) = 0;
    field<u8>(b74, 0x29) = 1;
    memcpy(query, b74, 0x2A);
    field<f32>(query, 0x2C) = 0.2f;
    s32 extraSteps = 2;
    copy<3>((void*)((s32)query + 0x30), (void*)&sead::Vector3f::zero);
    if (!isFirst) {
        vector.setSub(mPosition, mPrevPosition);
        vector2 = vector;
        vector3.setDiv(vector2, 3.0f);
        move = vector3;
        getTipPosition(&start, &mPrevPosition, false);
    } else {
        getTipPosition(&end, &mPosition, false);
        Actor* actor = sActorMgr->mTable.findById(mParentId);
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (!actor2) {
            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
            start.x = playerPosition->x;
            start.y = playerPosition->y;
            z = playerPosition->z;
        } else {
            start.x = actor2->mPosition.x;
            start.y = actor2->mPosition.y;
            z = actor2->mPosition.z;
        }
        start.z = z;
        start.y = end.y;
        move2.setSub(end, start);
        f32 moveX = move2.x;
        f32 moveZ = move2.z;
        y = move2.y;
        f32 stepRate = __builtin_sqrtf(moveX * moveX + y * y + moveZ * moveZ) * 6.666667f;
        s32 stepNum = toInt(stepRate);
        if ((f32)stepNum != stepRate && 0.0f <= stepRate) stepNum++;
        extraSteps = stepNum - 1;
        if (extraSteps < 0) {
            hasHit = 0;
            return hasHit;
        }
        vector4.setDiv(move2, (f32)(extraSteps + 1));
        move = vector4;
    }
    end2.setAdd(start, move);
    mHasHitWall = false;
    field<s32>(query, 0x4) = (s32)&mWallDelegate;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xDDF;
    f32 prevTipX = mTipPosition.x;
    f32 prevTipY = mTipPosition.y;
    f32 prevTipZ = mTipPosition.z;
    s32 checkNum = extraSteps + 1;
    field<s32>(query, 0x1C) = (s32)&end2;
    field<s32>(query, 0x20) = (s32)&start;
    s32 i = 0;
    field<s32>(query, 0x0) = (s32)&end2;
    if (checkNum > 0) {
        for (;;) {
            mTipPosition = end2;
            sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0x2F, 2.0f, 4.0f);
            x26 = end2.x;
            if (mHasHitWall) break;
            start.x = x26;
            start.y = end2.y;
            start.z = end2.z;
            end2.setAdd(end2, move);
            i++;
            if (i >= checkNum) goto LEE;
        }
        mTipPosition.x = x26;
        mTipPosition.y = end2.y;
        mTipPosition.z = end2.z;
        getTipPosition(&mPosition, &mTipPosition, true);
        hasHit = 1;
        return hasHit;
    }
LEE:;
    mTipPosition.x = prevTipX;
    mTipPosition.y = prevTipY;
    mTipPosition.z = prevTipZ;
    return false;
}

void ObjSwordBeam::calc()
{
    sead::Vector3f query2;
    HitQuery query;
    playSE2(sead::SafeString("SE_SwordBeam_MOVE"), NULL);
    s32 hasHitWall = 0;
    if ((s32)mTimer.mTime == 0) {
        clearContacts();
        hasHitWall = checkWall(true);
    }
    u32 time = mTimer.mTime;
    if (mTimer.mDuration <= time) {
        if (mIsDead) return;
    } else {
        mTimer.mTime = (s32)time + 1;
        bool hasVariation = mHasVariation;
        if (!hasVariation) {
            s16 args = mArgs[0];
            hasVariation = func_003521F0(&mEventPlayer, (u8)(args > 0 ? args - 1 : 0));
            mHasVariation = true;
        }
        if (hasHitWall == 0) {
            query.mCorrection = NULL;
            query.mContactDelegate = NULL;
            query.mFilterDelegate = NULL;
            query.mRoom = -1;
            query.mOwnerId = 0;
            query.mCodeMask = 0xFF;
            query.mHitAttr = NULL;
            query.mShape = NULL;
            query.unk20 = 0;
            query.mOwnerId = mId;
            query.mShape = mShape;
            query.mContactDelegate = (ContactDelegate*)&mHitDelegate;
            query.mFilterDelegate = (ContactDelegate*)&mHitFilterDelegate;
            sCollisionMgr->checkHitInRoom(&query, mLayerMask);
            makeVector(&query2, mAngle, 0.45f);
            query2.y = 0.0f;
            mPosition.setAdd(mPosition, query2);
            mCenter = mPosition;
            mCenter.y += mHeight;
            getTipPosition(&mTipPosition, &mPosition, false);
            field<f32>(mShape, 0x58) = 1.0f;
            CollisionShape* shape = mShape;
            shape->mPosition = mCenter;
            mShape->update();
            clearContacts();
            bool hitsWall = checkWall(false);
            if (!hitsWall) {
                updateMatrix();
                return;
            }
            if (mIsDead) return;
        } else if (mIsDead) {
            return;
        }
    }
    mIsDead = true;
    playSE(sead::SafeString("SE_SwordBeam_DISAPPEAR"), NULL);
}

static inline void disappear(ObjSwordBeam* beam)
{
    if (beam->mIsDead) return;
    beam->mIsDead = true;
    beam->playSE("SE_SwordBeam_DISAPPEAR", NULL);
}

bool ObjSwordBeam::onHit(ContactInfo* contact)
{
    if ((1 << (contact->mAttribute & 0x1F) & 0xD80) != 0) return true;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor == NULL) return false;
    if (!sCameraMgr->isInScreen(&mCenter, 1.02f)) return false;
    sead::IsDerivedFrom<Actor>(actor);  // nothing depends on the answer

    s32 actorId = actor->getActorId();
    if (actorId == cActorId_MassGrass || actorId == cActorId_MassGrassDark || actorId == cActorId_MassGrassHole) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_ObjPotLight || actorId == cActorId_ObjPotSkull || actorId == cActorId_MassPotLight ||
               actorId == cActorId_MassPotSkull) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_ObjRockSDark || actorId == cActorId_MassRockSDark) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else if (actorId == cActorId_MassLawnLight || actorId == cActorId_MassLawnDark) {
        if (!isInFront(&contact->mOtherPosition)) return false;
    } else if (actorId == cActorId_MojSwitchColor || actorId == cActorId_MojSwitchHit) {
        if (!isInFront(&contact->mOtherPosition)) return false;
        disappear(this);
    } else {
        if (mTimer.mTime < 6) return false;
        const HitAttr* attr = contact->mQueryAttr;
        if (attr != NULL && (attr->mDamages[6] & 0xFF) != 0) {
            disappear(this);
        } else if (!isInFront(&contact->mOtherPosition)) {
            return false;
        }
    }
    return true;
}

bool ObjSwordBeam::onDisappear()
{
    if (!mIsDead) {
        mIsDead = true;
        playSE(sead::SafeString("SE_SwordBeam_DISAPPEAR"), NULL);
    }
    return true;
}

ObjSwordBeam::ObjSwordBeam(ActorParam* param)
    : Actor(param), mShape(createShape(0))
{
    s32 ownerId;
    f32 x;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mCenter = mPosition;
    mHeight = 0.5f;
    mColliderDelegate.mOwner = NULL;
    copy<2>((void*)mColliderDelegate.mFunction, (void*)data_006A2C84);
    f32 x5 = data_006A2C64;
    f32 x6 = data_006A2C68;
    mWallDelegate.mOwner = this;
    (f32&)mWallDelegate.mFunction[0] = x5;
    (f32&)mWallDelegate.mFunction[1] = x6;
    s32 v3 = data_006A2C6C;
    s32 v2 = data_006A2C70;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v3;
    mHitDelegate.mFunction[1] = v2;
    f32 x7 = data_006A2C74;
    f32 x8 = data_006A2C78;
    mHitFilterDelegate.mOwner = this;
    (f32&)mHitFilterDelegate.mFunction[0] = x7;
    (f32&)mHitFilterDelegate.mFunction[1] = x8;
    mLayerMask = 8;
    mHasVariation = false;
    mCenter.y += mHeight;
    CollisionShape* shape = mShape;
    shape->mPosition = mCenter;
    mShape->update();
    CollisionShape* shape2 = mShape;
    shape2->mFlags |= 0x20000;
    updateMatrix();
    s32 v8 = data_006A2C7C;
    s32 v9 = data_006A2C80;
    mColliderDelegate.mOwner = this;
    mColliderDelegate.mFunction[0] = v8;
    mColliderDelegate.mFunction[1] = v9;
    mTimer.mDuration = 32;
    mTimer.mRate = 0.03125f;
    mTimer.mTime = 0;
    mCollider.mAttr.unk12 &= 4;
    s16 args = mArgs[0];
    HitAttr* hitAttr2 = getHitAttr(args > 0 ? args - 1 : 0);
    ownerId = mId;
    initCollider(&mCollider, mShape, hitAttr2, &ownerId, mRoom, (ContactDelegate*)&mColliderDelegate, 0xFFFF);
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) mCollider.mAttr.mDamage = 1;
    getTipPosition(&mTipPosition, &mPosition, false);
    mShotPosition = mPosition;
}

ObjSwordBeam::~ObjSwordBeam()
{

}

// The triangle of the body that is being checked, for use inside a contact callback.
bool CollisionMgr::getCheckedTriangle(CollisionTriangle* out, s32 a2, s32 a3)
{
    CollisionBody* sCheckedBody2 = sCheckedBody;
    if (sCheckedBody2) {
        KclShape* kclShape = sCheckedBody2->mKclShape;
        if (kclShape) {
            KclPrism* prism = kclShape->mPrism;
            if (prism) {
                out->set(kclShape->mData, prism, sCheckedBody2->mModel, &kclShape->mPosition);
                return true;
            }
        }
    }
    return false;
}

bool ObjSwordBeam::isInFront(sead::Vector3f* position)
{
    sead::Vector3f direction;
    s32 bc;
    f32 x;
    s32 directionAngle;
    s32 isAhead;
    direction.setSub(*position, mShotPosition);
    f32 z = direction.z;
    f32 x5 = direction.x;
    if (z == 0.0f && x5 == 0.0f) {
        directionAngle = 0;
    } else if (!(z >= 0.0f)) {
        if (!(x5 >= 0.0f)) {
            if (!(z <= x5)) {
                directionAngle = (s32)(s32)0xC0000000 - atanTable(z / x5);
            } else {
                directionAngle = atanTable(x5 / z) + (s32)(s32)0x80000000;
            }
        } else if (!(-z >= x5)) {
            directionAngle = atanTable(-z / x5) + 0x40000000;
        } else {
            directionAngle = (s32)(s32)0x80000000 - atanTable(x5 / -z);
        }
    } else if (!(x5 >= 0.0f)) {
        if (!(z >= -x5)) {
            directionAngle = atanTable(z / -x5) + (s32)(s32)0xC0000000;
        } else {
            directionAngle = -atanTable(-x5 / z);
        }
    } else if (!(z >= x5)) {
        directionAngle = 0x40000000 - atanTable(z / x5);
    } else {
        directionAngle = atanTable(x5 / z);
    }
    bc = directionAngle - mAngle;
    if ((u32)absAngle(&bc) >= 0x40000000) {
        isAhead = 0;
    } else {
        isAhead = 1;
    }
    return isAhead;
}
