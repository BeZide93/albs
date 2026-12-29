#include "Actor/Object/WallBreakBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WallBreakBaseTypes.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

extern u8 data_0069DD00[];
extern s32 data_0069DD08;
extern s32 data_0069DD0C;

// Is there something solid between a bomb and the wall?
bool WallBreakBase::isBlocked(sead::Vector3f* position)
{
    s32 b48[11];
    s32 b1c[3];
    s32 b10[3];
    f32 x;
    f32 y = position->y;
    f32 z = position->z;
    field<f32>(b1c, 0x0) = position->x;
    field<f32>(b1c, 0x4) = y;
    field<f32>(b1c, 0x8) = z;
    field<f32>(b1c, 0x4) = y + 0.2f;
    s32 y2 = bits(mPosition.y);
    s32 z2 = bits(mPosition.z);
    field<s32>(b10, 0x0) = bits(mPosition.x);
    field<s32>(b10, 0x4) = y2;
    field<s32>(b10, 0x8) = z2;
    field<f32>(b10, 0x4) = flt(y2) + 0.2f;
    field<s32>(b48, 0x0) = 0;
    field<s32>(b48, 0x4) = 0;
    field<s32>(b48, 0x8) = 0;
    field<s32>(b48, 0x14) = 0xFF;
    field<s32>(b48, 0xC) = 0;
    field<s16>(b48, 0x10) = -1;
    field<s32>(b48, 0x18) = 0;
    field<f32>(b48, 0x24) = 0.0f;
    field<u8>(b48, 0x28) = 0;
    field<s32>(b48, 0x20) = (s32)b1c;
    field<u8>(b48, 0x29) = 1;
    field<s32>(b48, 0x1C) = (s32)b10;
    field<s32>(b48, 0xC) = mId;
    field<u16>(b48, 0x10) = (u16)mRoom;
    field<s32>(b48, 0x14) = 0x1F;
    return sCollisionMgr->checkLine((SweepQuery*)b48, 0xF);
}

void WallBreakBase::initShapes(sead::Vector3f* position, bool isTilted)
{
    s32 ba8[33];
    sead::Vector3f* vector3f;
    sead::Matrix33f* matrix33f;
    sead::Vector3f* vector3f2;
    CollisionShape* brokenShape2;
    s32 x = bits(sead::Vector3f::zero.x);
    s32 y = bits(sead::Vector3f::zero.y);
    CollisionShapeType type = mBombShape->mType;
    field<s32>(ba8, 0x2C) = bits(sead::Vector3f::zero.z);
    field<s32>(ba8, 0x24) = x;
    field<s32>(ba8, 0x28) = y;
    if (type == cCollisionShapeType_Box) {
        s32 v = (s32)(s32)0xE93E93EA;
        CollisionShape* bombShape = mBombShape;
        if (!isTilted) {
            field<s32>(ba8, 0x0) = (s32)ba8 + 0x24;
            field<s32>(ba8, 0x30) = (s32)&sead::Vector3f::ey;
            f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
            ((sead::Vector3f*)((s32)ba8 + 8))->setMul(*(sead::Vector3f*)field<s32>(ba8, 0x30), shapeHalfSize3);
            vector3f = (sead::Vector3f*)((s32)ba8 + 0x18);
            copy<3>((void*)((s32)ba8 + 0x18), (void*)((s32)ba8 + 8));
            matrix33f = (sead::Matrix33f*)((u8*)bombShape + 0x64);
            vector3f2 = (sead::Vector3f*)field<s32>(ba8, 0x0);
        } else {
            makeRotationXY((sead::Matrix33f*)((u8*)bombShape + 0x64), v, mAngle);
            field<s32>(ba8, 0x0) = (s32)ba8 + 0x24;
            ((sead::Vector3f*)((s32)ba8 + 0x30))->setMul(sead::Vector3f::ey, getShapeHalfSize(0, 1));
            s32 v4 = field<s32>(ba8, 0x30);
            s32 v5 = field<s32>(ba8, 0x34);
            s32 v6 = field<s32>(ba8, 0x38);
            field<s32>(ba8, 0x20) = (s32)ba8 + 0x14;
            field<s32>(ba8, 0x14) = v4;
            field<s32>(ba8, 0x18) = v5;
            field<s32>(ba8, 0x1C) = v6;
            ((sead::Vector3f*)((s32)ba8 + 0x34))->setMul(sead::Vector3f::ez, -getShapeHalfSize(0, 2));
            copy<3>((void*)((s32)ba8 + 8), (void*)((s32)ba8 + 0x34));
            ((sead::Vector3f*)field<s32>(ba8, 0x0))->setAdd(*(sead::Vector3f*)field<s32>(ba8, 0x20), *(sead::Vector3f*)((s32)ba8 + 8));
            vector3f2 = (sead::Vector3f*)((s32)ba8 + 0x24);
            vector3f = vector3f2;
            matrix33f = (sead::Matrix33f*)((u8*)bombShape + 0x64);
        }
        transformVector(vector3f2, matrix33f, vector3f);
        ((sead::Vector3f*)((s32)ba8 + 0x24))->setAdd(*(sead::Vector3f*)((s32)ba8 + 0x24), *position);
        field<u16>(ba8, 0x0) = 0xA4;
        field<s32>(ba8, 0x0) = 0xA4;
        bombShape->mAttribute = field<u16>(ba8, 0x0);
        bombShape->mPosition.x = field<f32>(ba8, 0x24);
        bombShape->mPosition.y = field<f32>(ba8, 0x28);
        bombShape->mPosition.z = field<f32>(ba8, 0x2C);
        bombShape->update();
        CollisionShape* brokenShape = mBrokenShape;
        if (!isTilted) v = 0;
        makeRotationXY((sead::Matrix33f*)((u8*)brokenShape + 0x64), v, mAngle);
        brokenShape->mPosition.x = field<f32>(ba8, 0x24);
        brokenShape->mPosition.y = field<f32>(ba8, 0x28);
        brokenShape->mPosition.z = field<f32>(ba8, 0x2C);
        field<s32>(ba8, 0xC) = 0x226;
        u16 v11 = field<u16>(ba8, 0xC);
        field<u16>(ba8, 0x0) = 0x226;
        brokenShape->mAttribute = v11;
        brokenShape2 = brokenShape;
    } else {
        if (type != cCollisionShapeType_Cylinder) {
            if (type == cCollisionShapeType_Capsule) {
                CollisionShape* bombShape3 = mBombShape;
                makeRotationXY((sead::Matrix33f*)((s32)ba8 + 0x30), (s32)(s32)0xE38E38E4, mAngle);
                makeVector((sead::Vector3f*)((s32)ba8 + 0x74), mAngle, 0.6f);
                field<f32>(ba8, 0x78) = 0.0f;
                f32 x76 = -field<f32>(ba8, 0x7C);
                field<f32>(ba8, 0xC) = -field<f32>(ba8, 0x74);
                field<f32>(ba8, 0x10) = -0.0f;
                field<f32>(ba8, 0x14) = x76;
                ((sead::Vector3f*)((s32)ba8 + 0x60))->setMul(*(sead::Vector3f*)((s32)ba8 + 0xC), field<f32>(bombShape3, 0x70));
                copy<3>((void*)((s32)ba8 + 0x54), (void*)((s32)ba8 + 0x60));
                ((sead::Vector3f*)((s32)ba8 + 0x68))->setSub(*(sead::Vector3f*)((u8*)bombShape3 + 0x64), *(sead::Vector3f*)((u8*)bombShape3 + 0x58));
                copy<3>(ba8, (void*)((s32)ba8 + 0x68));
                transformVector((sead::Vector3f*)((u8*)bombShape3 + 0x64), (sead::Matrix33f*)((s32)ba8 + 0x30), (sead::Vector3f*)ba8);
                ((sead::Vector3f*)((u8*)bombShape3 + 0x58))->setAdd(*(sead::Vector3f*)((u8*)bombShape3 + 0x58), *(sead::Vector3f*)((s32)ba8 + 0x54));
                ((sead::Vector3f*)((u8*)bombShape3 + 0x64))->setAdd(*(sead::Vector3f*)((u8*)bombShape3 + 0x64), *(sead::Vector3f*)((u8*)bombShape3 + 0x58));
                field<u16>(ba8, 0x18) = 0xA4;
                field<s32>(ba8, 0x18) = 0xA4;
                bombShape3->mAttribute = field<u16>(ba8, 0x18);
                bombShape3->update();
                CollisionShape* brokenShape3 = mBrokenShape;
                field<u16>(ba8, 0x18) = 0x226;
                field<s32>(ba8, 0x18) = 0x226;
                brokenShape3->mAttribute = field<u16>(ba8, 0x18);
                brokenShape3->update();
            }
            return;
        }
        CollisionShape* bombShape2 = mBombShape;
        makeRotationXY((sead::Matrix33f*)((s32)ba8 + 0x58), (s32)(s32)0xE8888889, mAngle);
        ((sead::Vector3f*)((s32)ba8 + 0x4C))->setMul(sead::Vector3f::ey, getShapeHalfSize(0, 1));
        copy<3>((void*)((s32)ba8 + 64), (void*)((s32)ba8 + 0x4C));
        ((sead::Vector3f*)((s32)ba8 + 0x4C))->setMul(sead::Vector3f::ez, -getShapeHalfSize(0, 2));
        copy<3>((void*)((s32)ba8 + 0x30), (void*)((s32)ba8 + 0x4C));
        ((sead::Vector3f*)((s32)ba8 + 0x4C))->setMul(*(sead::Vector3f*)((s32)ba8 + 0x30), 0.3f);
        copy<3>((void*)((s32)ba8 + 16), (void*)((s32)ba8 + 0x4C));
        ((sead::Vector3f*)((s32)ba8 + 0x24))->setAdd(*(sead::Vector3f*)((s32)ba8 + 64), *(sead::Vector3f*)((s32)ba8 + 16));
        transformVector((sead::Vector3f*)((s32)ba8 + 0x24), (sead::Matrix33f*)((s32)ba8 + 0x58), (sead::Vector3f*)((s32)ba8 + 0x24));
        ((sead::Vector3f*)((s32)ba8 + 0x24))->setAdd(*(sead::Vector3f*)((s32)ba8 + 0x24), *position);
        field<u16>(ba8, 0x0) = 0xA4;
        field<s32>(ba8, 0x20) = 0xA4;
        bombShape2->mAttribute = field<u16>(ba8, 0x20);
        bombShape2->mPosition.x = field<f32>(ba8, 0x24);
        bombShape2->mPosition.y = field<f32>(ba8, 0x28);
        bombShape2->mPosition.z = field<f32>(ba8, 0x2C);
        bombShape2->update();
        brokenShape2 = mBrokenShape;
        brokenShape2->mPosition.x = field<f32>(ba8, 0x24);
        brokenShape2->mPosition.y = field<f32>(ba8, 0x28);
        brokenShape2->mPosition.z = field<f32>(ba8, 0x2C);
        field<u16>(ba8, 0x0) = 0x226;
        field<s32>(ba8, 0x0) = 0x226;
        brokenShape2->mAttribute = field<u16>(ba8, 0x0);
    }
    brokenShape2->update();
}

bool WallBreakBase::onBombHit(ContactInfo* info)
{
    ColliderAttr* otherAttr = info->mOtherAttr;
    if (otherAttr && !mIsBroken && otherAttr->mHitKind == cHitKind_Bomb) {
        Actor* actor = sActorMgr->mTable.findById(info->mOtherId);
        if (!mNeedsBigBomb) {
            if (!actor) return false;
        } else {
            if (!actor) return false;
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjBombL) return false;
        }
        if (!isBlocked(&actor->mPosition)) {
            breakWall();
            return true;
        }
    }
    return false;
}

// The sword bounces off with a light and a sound that tells the player that a bomb would work here.
bool WallBreakBase::onSwordHit(ContactInfo* info)
{
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 effect[2];
    sead::Vector3f vector;
    s32 b60[13];
    f32 x;
    xlink::EventELink* id;
    ColliderAttr* otherAttr = info->mOtherAttr;
    if (!otherAttr || mIsBroken || otherAttr->mHitKind != cHitKind_Sword) return true;
    xlink::EventELink* event = NULL;
    if (sPlayerMgr->startSwordRecoil(&mPosition, false, 0.125f)) {
        playSEAt("SE_WallBreak_REFLECT_SWORD", &info->mPosition, NULL);
        createSwordReboundLight(&info->mPosition, (u32)(info->mOtherUserData & 0xC000000) >> 0x1A);
    }
    if (mReactCooldown <= 0) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (!effects) {
            id = event;
        } else {
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "ReactInvalid");
            event = ((xlink::HandleELink*)effect)->mEvent;
            id = (xlink::EventELink*)((xlink::HandleELink*)effect)->mId;
        }
        copy<3>(b60, (void*)&sWallBreakReactOffset0);
        copy<3>((void*)((s32)b60 + 0xC), (void*)&sWallBreakReactOffset1);
        copy<3>((void*)((s32)b60 + 0x18), (void*)&sWallBreakReactOffset2);
        s32 x17 = bits(sWallBreakReactOffset3.x);
        s32 y = bits(sWallBreakReactOffset3.y);
        field<s32>(b60, 0x2C) = bits(sWallBreakReactOffset3.z);
        field<s32>(b60, 0x24) = x17;
        field<s32>(b60, 0x28) = y;
        u8 sizeType = mSizeType;
        copy<3>(&vector, (void*)((s32)b60 + sizeType * 0xC));
        vector4.setSub(info->mPosition, mCenter);
        f32 x25 = 1.0f;
        makeVector(&vector6, angleOf(vector4), x25);
        vector6.y = 0.0f;
        makeVector(&vector2, mAngle, x25);
        vector2.y = 0.0f;
        if (mSizeType == 3) {
            f32 x34 = vector6.x * vector2.x + vector6.z * vector2.z;
            if (!(x34 < 0.0f)) {
                vector3.setSub(info->mPosition, mPosition);
                makeVector(&vector5, angleOf(vector3), x25);
                vector5.y = 0.0f;
                if (vector5.x * vector2.x + vector5.z * vector2.z > 0.95f) vector.x = 0.0f;
            } else if (x34 >= -0.8f) {
                f32 shapeHalfSize3 = getShapeHalfSize(0, 0);
                f32 y2 = sWallBreakReactOffset3.y;
                f32 x46 = shapeHalfSize3 + 0.2f;
                vector.z = -getShapeHalfSize(0, 2);
                vector.x = x46;
                vector.y = y2;
            } else {
                f32 y3 = sWallBreakReactOffset3.y;
                f32 shapeHalfSize12 = getShapeHalfSize(0, 2);
                vector.x = 0.0f;
                vector.y = y3;
                vector.z = shapeHalfSize12 * -2.5f;
            }
        }
        crossProduct(&vector7, &vector2, &vector6);
        f32 x51 = vector.x;
        if (vector7.y < 0.0f) x25 = -1.0f;
        vector.x = x25 * x51;
        rotateY(&vector, mAngle);
        vector.setAdd(vector, mCenter);
        if (event && (u32)event->mId == (u32)(s32)id) event->setPosition(&vector);
        mReactCooldown = 0x1E;
    }
    return false;
}

void WallBreakBase::initState()
{
    if (!isFlagOn(0)) {
        mBrokenBody->mIsEnabled = false;
        showBroken(false);
    } else {
        mWallBody->mIsEnabled = false;
        s32 actorId = getActorId();
        if (actorId == cActorId_MojWallBreakBigM || actorId == cActorId_MojWallBreakBigL || actorId == cActorId_MojWallBreakBigGanon) mBrokenBody->mIsEnabled = false;
        showBroken(true);
        mIsBroken = true;
    }
    mModel->updateMatrix();
}

void WallBreakBase::showBroken(bool isBroken)
{
    if (!mHasBrokenMesh) {
        mModel->setVisible(isBroken ^ 1);
        return;
    }
    s32 v3 = mModel->findMesh("after");
    mModel->setMeshVisible(isBroken, v3);
    s32 v7 = mModel->findMesh("before");
    mModel->setMeshVisible(isBroken ^ 1, v7);
}

void WallBreakBase::initSwordShape(sead::Vector3f* position, bool isInFront)
{
    s32 b30[5];
    f32 x;
    CollisionShape* swordShape = mSwordShape;
    field<u16>(b30, 0xC) = 7;
    field<s32>(b30, 0xC) = 7;
    swordShape->mAttribute = field<u16>(b30, 0xC);
    makeRotationY((sead::Matrix33f*)((u8*)swordShape + 0x64), mAngle);
    copy<3>(b30, (void*)&sead::Vector3f::zero);
    if (!isInFront) {
        field<f32>(b30, 0x0) = 0.0f;
        field<f32>(b30, 0x4) = 0.0f;
        field<f32>(b30, 0x8) = 0.0f;
    } else {
        s32 angle = mAngle;
        makeVector((sead::Vector3f*)b30, angle, getShapeHalfSize(1, 2));
        field<f32>(b30, 0x4) = 0.0f;
    }
    f32 shapeHalfSize7 = getShapeHalfSize(1, 1);
    field<f32>(b30, 0x4) = shapeHalfSize7 + field<f32>(b30, 0x4);
    ((sead::Vector3f*)b30)->setAdd(*(sead::Vector3f*)b30, *position);
    swordShape->mPosition.x = field<f32>(b30, 0x0);
    swordShape->mPosition.y = field<f32>(b30, 0x4);
    swordShape->mPosition.z = field<f32>(b30, 0x8);
    swordShape->update();
}

void WallBreakBase::breakWall()
{
    s32 actorId = getActorId();
    if (actorId != cActorId_MojWallBreakBigM && actorId != cActorId_MojWallBreakBigL && actorId != cActorId_MojWallBreakBigGanon) mBrokenBody->mIsEnabled = true;
    mWallBody->mIsEnabled = false;
    showBroken(true);
    setFlag(0, true);
    ((EventPlayerHost&)*this).playBreak();
    playSE(sead::SafeString("SE_WallBreak_BREAK"), NULL);
    mIsBroken = true;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2->mWallInfo->mActorId == mId) sPlayerMgr2->requestWallOut(true);
}

void WallBreakBase::calc()
{
    if (mIsBroken) return;
    s32 v = mReactCooldown - 1;
    if (v < 0) v = 0;
    mReactCooldown = v;
    checkHitInRoom(mSwordShape, (ContactDelegate*)&mSwordDelegate, 0x1008, NULL, NULL);
    checkHitInRoom(mBombShape, (ContactDelegate*)&mSwordDelegate, 0x200, (ContactDelegate*)&mBombDelegate, NULL);
    mModel->updateMatrix();
}

WallBreakBase::WallBreakBase(ActorParam* param, u8 sizeType, bool isSwordShapeInFront, const sead::Vector3f& offset, bool hasCollisionModel, bool isTilted)
    : Actor(param)
{
    s32 string[19];
    s32 b90[11];
    s32 b64[3];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    s32 v29;
    s32 v31;
    s32 v32;
    s32 v33;
    mModel = NULL;
    mWallBody = new CollisionBody();
    mBrokenBody = new CollisionBody();
    mBombShape = createShape(0);
    mSwordShape = createShape(1);
    mBrokenShape = createShape(0);
    mCenter = mPosition;
    mReactCooldown = 0;
    mSizeType = sizeType;
    mIsBroken = false;
    mHasBrokenMesh = true;
    mNeedsBigBomb = false;
    copy<2>(&mSwordDelegate.mFunction, (void*)data_0069DD00);
    mSwordDelegate.mOwner = this;
    s32 v6 = data_0069DD08;
    mBombDelegate.mAdjust = data_0069DD0C;
    mBombDelegate.mOwner = this;
    mBombDelegate.mFunction = v6;
    field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0) = 1;
    ((sead::FormatFixedSafeString<64>*)string)->mStringTop = NULL;
    ((sead::FormatFixedSafeString<64>*)string)->mBufferSize = 0;
    ActorModel* actorModel = createModel(0, 0, 0, field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0), (s32)((sead::FormatFixedSafeString<64>*)string)->mStringTop, ((sead::FormatFixedSafeString<64>*)string)->mBufferSize);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeRotationZXY(&actorModel->mMatrix, 0, mAngle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    ActorModel* model2 = mModel;
    model2->setPriority(0x24);
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x10000;
    vector2 = mPosition;
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    rotateVector(&vector, &model4->mMatrix, (sead::Vector3f*)&offset);
    vector2.setAdd(vector2, vector);
    if (!hasCollisionModel) {
        initShapes(&vector2, isTilted);
        initSwordShape(&vector2, isSwordShapeInFront);
        mWallBody->mShape = mBombShape;
    } else {
        CollisionShape* brokenShape = mBrokenShape;
        field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x24) = (s32)&sead::Vector3f::ey;
        f32 shapeHalfSize3 = getShapeHalfSize(0, 1);
        ((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[28])->setMul(*(sead::Vector3f*)field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x24), shapeHalfSize3);
        copy<3>(&((sead::FormatFixedSafeString<64>*)string)->mBufferSize, (void*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[28]);
        transformVector((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[8], (sead::Matrix33f*)((u8*)brokenShape + 0x64), (sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string)->mBufferSize);
        ((sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[8])->setAdd(*(sead::Vector3f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[8], vector2);
        brokenShape->mPosition.x = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x14);
        brokenShape->mPosition.y = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x18);
        brokenShape->mPosition.z = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x1C);
        field<u16>(((sead::FormatFixedSafeString<64>*)string), 0x4) = 0x226;
        ((sead::FormatFixedSafeString<64>*)string)->mStringTop = (const char*)0x226;
        brokenShape->mAttribute = field<u16>(((sead::FormatFixedSafeString<64>*)string), 0x4);
        brokenShape->update();
        initShapes(&vector2, isTilted);
        initSwordShape(&vector2, isSwordShapeInFront);
        s32 v22 = -1;
        s32 actorId = getActorId();
        if (actorId == cActorId_MojWallBreakBigM) {
            v22 = 0;
        } else if (actorId == cActorId_MojWallBreakBigL) {
            v22 = 1;
        } else if (actorId != cActorId_MojWallBreakO37) {
            if (actorId != cActorId_MojWallBreakO33A) {
                if (actorId == cActorId_MojWallBreakO33B) {
                    v22 = 4;
                    mModel->mBoundRadius = 2.5f;
                }
            } else {
                v22 = 3;
                mModel->mBoundRadius = 2.5f;
            }
        } else {
            v22 = 2;
            mModel->mBoundRadius = 2.5f;
        }
        field<s32>(b90, 0x28) = (s32)sWallBreakBaseCollisionPaths[v22].cstr();
        new (((sead::FormatFixedSafeString<64>*)string)) sead::FormatFixedSafeString<64>();
        ((sead::FormatFixedSafeString<64>*)string)->formatV((const char*)field<s32>(b90, 0x28), args_at(b64));
        mWallBody->loadModel((*(sead::FormatFixedSafeString<64>*)string));
        makeRotationXYZ((sead::Matrix33f*)b90, 0, mAngle, 0);
        CollisionModel* model5 = mWallBody->mModel;
        f32 x84 = field<f32>(b90, 0x0) - model5->mRotation.m[0][0];
        if (-1.1920929e-7f <= x84 && x84 <= 1.1920929e-7f) {
            f32 x85 = field<f32>(b90, 0x4) - model5->mRotation.m[0][1];
            if (-1.1920929e-7f <= x85 && x85 <= 1.1920929e-7f) {
                f32 x86 = field<f32>(b90, 0x8) - model5->mRotation.m[0][2];
                if (-1.1920929e-7f <= x86 && x86 <= 1.1920929e-7f) {
                    f32 x87 = field<f32>(b90, 0xC) - model5->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x87 && x87 <= 1.1920929e-7f) {
                        f32 x88 = field<f32>(b90, 0x10) - model5->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x88 && x88 <= 1.1920929e-7f) {
                            f32 x89 = field<f32>(b90, 0x14) - model5->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x89 && x89 <= 1.1920929e-7f) {
                                f32 x90 = field<f32>(b90, 0x18) - model5->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x90 && x90 <= 1.1920929e-7f) {
                                    f32 x91 = field<f32>(b90, 0x1C) - model5->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x91 && x91 <= 1.1920929e-7f) {
                                        f32 x92 = field<f32>(b90, 0x20) - model5->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x92 && x92 <= 1.1920929e-7f) {
                                            v29 = 1;
                                            goto L14C;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        v29 = 0;
    L14C:;
        if ((v29 ^ 1) != 0) {
            s32 v30 = model5->mFlags | 8;
            model5->mFlags = v30;
            if (field<s32>(b90, 0x0) == 0x3F800000 && field<f32>(b90, 0x4) == 0.0f && field<f32>(b90, 0x8) == 0.0f && field<f32>(b90, 0xC) == 0.0f && field<s32>(b90, 0x10) == 0x3F800000 && field<f32>(b90, 0x14) == 0.0f && field<f32>(b90, 0x18) == 0.0f && field<f32>(b90, 0x1C) == 0.0f && field<s32>(b90, 0x20) == 0x3F800000) {
                model5->mRotation.m[0][0] = 1.0f;
                model5->mRotation.m[0][1] = 0.0f;
                model5->mRotation.m[0][2] = 0.0f;
                model5->mRotation.m[1][0] = 0.0f;
                model5->mRotation.m[1][1] = 1.0f;
                v31 = v30 & ~4;
                model5->mRotation.m[1][2] = 0.0f;
                model5->mRotation.m[2][0] = 0.0f;
                model5->mRotation.m[2][1] = 0.0f;
                model5->mRotation.m[2][2] = 1.0f;
            } else {
                copyMatrix(&model5->mRotation, (sead::Matrix33f*)b90);
                v31 = model5->mFlags | 4;
            }
            model5->mFlags = v31;
        }
        CollisionModel* model6 = mWallBody->mModel;
        f32 x97 = param->mScale.x - model6->mScale.x;
        if (-1.1920929e-7f <= x97 && x97 <= 1.1920929e-7f) {
            f32 x98 = param->mScale.y - model6->mScale.y;
            if (-1.1920929e-7f <= x98 && x98 <= 1.1920929e-7f) {
                f32 x99 = param->mScale.z - model6->mScale.z;
                if (-1.1920929e-7f <= x99 && x99 <= 1.1920929e-7f) {
                    v32 = 1;
                    goto L193;
                }
            }
        }
        v32 = 0;
    L193:;
        if ((v32 ^ 1) != 0) {
            model6->mFlags |= 8;
            f32 x100 = param->mScale.x;
            f32 x101 = x100 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x101 && x101 <= 1.1920929e-7f) {
                f32 x102 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x102 && x102 <= 1.1920929e-7f) {
                    f32 x103 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x103 && x103 <= 1.1920929e-7f) {
                        model6->mScale.x = sead::Vector3f::ones.x;
                        model6->mScale.y = flt((s32)data_007A9258);
                        model6->mScale.z = flt((s32)data_007A925C);
                        v33 = model6->mFlags & ~2;
                        goto L1E1;
                    }
                }
            }
            model6->mScale.x = x100;
            model6->mScale.y = param->mScale.y;
            model6->mScale.z = param->mScale.z;
            v33 = model6->mFlags | 2;
        L1E1:;
            model6->mFlags = v33;
        }
        mWallBody->mModel->setPosition(&mPosition);
    }
    mWallBody->update();
    field<s32>(b64, 0x0) = mId;
    mWallBody->setOwner((s32*)b64);
    mWallBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mWallBody, 2);
    mBrokenBody->mShape = mBrokenShape;
    mBrokenBody->update();
    field<s32>(b64, 0x0) = mId;
    mBrokenBody->setOwner((s32*)b64);
    mBrokenBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mBrokenBody, 2);
}
