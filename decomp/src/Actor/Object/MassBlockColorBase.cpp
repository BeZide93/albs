#include "Actor/Object/MassBlockColorBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MassBlockColorState.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void func_0035A070();

void MassBlockColorBase::postCalc(s32 result)
{
    updateBlocks();
    Actor::postCalc(result);
}

void MassBlockColorBase::updateBlocks()
{
    sead::Vector3f move2;
    s32 move[1];
    s32 ownerId;
    f32 x;
    f32 z;
    f32 y;
    f32 x2;
    MassBlockColorState state = mState;
    if (state == cMassBlockColorState_Up) {
        mOffsetY = 0.0f;
        mMoveFrames = 0;
        if (!mIsInverted) {
            bool v = isFlagOn(0);
            MassBlockColorState state2 = mState;
            if (!v) {
                if (state2 != cMassBlockColorState_Up) goto L81;
                goto L5D;
            }
            if (state2 != cMassBlockColorState_Down) goto L81;
        } else {
            bool v3 = isFlagOn(0);
            MassBlockColorState state3 = mState;
            if (v3) {
                if (state3 != cMassBlockColorState_Up) goto L81;
                goto L5D;
            }
            if (state3 != cMassBlockColorState_Down) goto L81;
        }
    } else {
        x = 1.0f;
        if (state == cMassBlockColorState_Sink) {
            mOffsetY = -((f32)mMoveFrames * mMoveSpeed);
            s32 v5 = mMoveFrames + 1;
            mMoveFrames = v5;
            if (v5 < 0xF) {
                x2 = x - (f32)v5 * mRatePerFrame;
            } else {
                x2 = 0.0f;
                mState = cMassBlockColorState_Down;
            }
            setColorRate(x2);
            goto L81;
        }
        if (state != cMassBlockColorState_Down) {
            if (state != cMassBlockColorState_Rise) goto L81;
            mOffsetY = -((f32)mMoveFrames * mMoveSpeed);
            s32 v12 = mMoveFrames - 1;
            mMoveFrames = v12;
            if (v12 < 0) {
                mState = cMassBlockColorState_Up;
            } else {
                x = x - (f32)v12 * mRatePerFrame;
            }
            setColorRate(x);
            goto L81;
        }
        mOffsetY = -2.45f;
        mMoveFrames = 0xF;
        if (!mIsInverted) {
            bool v8 = isFlagOn(0);
            MassBlockColorState state4 = mState;
            if (!v8) {
                if (state4 != cMassBlockColorState_Up) goto L81;
                goto L5D;
            }
            if (state4 != cMassBlockColorState_Down) goto L81;
        } else {
            bool v10 = isFlagOn(0);
            MassBlockColorState state5 = mState;
            if (v10) {
                if (state5 != cMassBlockColorState_Up) goto L81;
                goto L5D;
            }
            if (state5 != cMassBlockColorState_Down) goto L81;
        }
    }
    mState = cMassBlockColorState_Rise;
    goto L81;
L5D:;
    mState = cMassBlockColorState_Sink;
L81:;
    if (mPrevOffsetY != mOffsetY) {
        s32 size = mUnits.mSize;
        MassBlockColorUnit* buffer = mUnits.mBuffer;
        for (s32 v15 = 0; v15 != size; v15++) {
            f32 shapeY = mOffsetY + mHalfHeight;
            MassBlockColorUnit* massBlockColorUnit = &buffer[v15];
            CollisionShape* shape = massBlockColorUnit->mShape;
            z = massBlockColorUnit->mPosition.z;
            y = massBlockColorUnit->mPosition.y;
            shape->mPosition.x = massBlockColorUnit->mPosition.x;
            shape->mPosition.y = shapeY + y;
            shape->mPosition.z = z;
            shape->update();
            if (mState == cMassBlockColorState_Up) {
                field<u16>(move, 0x0) = 3;
                field<s32>(move, 0x0) = 3;
                shape->mAttribute = field<u16>(move, 0x0);
            } else {
                field<u16>(move, 0x0) = 4;
                field<s32>(move, 0x0) = 4;
                shape->mAttribute = field<u16>(move, 0x0);
            }
            CollisionBody* collisionBody = massBlockColorUnit->mCollisionBody;
            ActorModel* model = massBlockColorUnit->mModel;
            if (mState != cMassBlockColorState_Down) {
                collisionBody->mIsEnabled = true;
            } else {
                collisionBody->mIsEnabled = false;
            }
            f32 z2 = massBlockColorUnit->mPosition.z;
            f32 blockX = massBlockColorUnit->mPosition.x;
            f32 blockY = massBlockColorUnit->mPosition.y + mOffsetY;
            model->mFlags |= 0x40000000;
            model->mMatrix.m[0][3] = blockX;
            model->mMatrix.m[1][3] = blockY;
            model->mMatrix.m[2][3] = z2;
            model->updateMatrix();
            massBlockColorUnit->mCollisionBody->update();
            MassBlockColorState state6 = mState;
            if (state6 == cMassBlockColorState_Sink) {
                field<s32>(move, 0x0) = 0;
                if (checkHitInRoom(shape, NULL, 0x100, (ContactDelegate*)field<s32>(move, 0x0), NULL) && Actor::isPlayerScaled()) sPlayerMgr->requestWallOut(true);
            } else if (state6 == cMassBlockColorState_Rise) {
                field<s32>(move, 0x0) = 0;
                if (checkHitInRoom(shape, NULL, 0x100, (ContactDelegate*)field<s32>(move, 0x0), NULL) && !Actor::isPlayerScaled()) mIsLiftingPlayer = true;
            }
        }
        mPrevOffsetY = mOffsetY;
    }
    if (mIsLiftingPlayer) {
        move2.z = 0.0f;
        move2.x = 0.0f;
        f32 moveSpeed = mMoveSpeed;
        ownerId = 0;
        move2.y = moveSpeed;
        sPlayerMgr->addCarryMove(&move2, &ownerId);
        mIsLiftingPlayer = false;
    }
}

void MassBlockColorBase::createUnits()
{
    s32 ownerId[5];
    CollisionBody* body;
    f32 x;
    s32 ptrNum = mBlocks.mPtrNum;
    if (ptrNum > 0) {
        void* p = operator new[](ptrNum * 0x18, NULL, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_0035A070, 0x18, ptrNum);
        if (p) {
            mUnits.mBuffer = (MassBlockColorUnit*)p;
            mUnits.mSize = ptrNum;
        }
    }
    MassBlock** p3 = mBlocks.ptrs();
    s32 i = 0;
    MassBlock** end = &p3[mBlocks.mPtrNum];
    while (p3 != end) {
        CollisionShape* collisionShape = createShape(0);
        sead::Vector3f* blockPosition = &(*p3)->mPosition;
        f32 halfHeight = mHalfHeight;
        f32 offsetY = mOffsetY;
        f32 blockY = blockPosition->y;
        f32 blockZ = blockPosition->z;
        collisionShape->mPosition.x = blockPosition->x;
        collisionShape->mPosition.y = blockY + halfHeight - offsetY;
        collisionShape->mPosition.z = blockZ;
        collisionShape->update();
        collisionShape->mAttribute = 3;
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mShape = collisionShape;
        body = new CollisionBody();
        field<s32>(body, 0x18) = (s32)collisionShape;
        (body)->update();
        field<s32>(ownerId, 0x0) = mId;
        (body)->setOwner((s32*)ownerId);
        field<u16>(body, 0x2C) = (u16)mRoom;
        sCollisionMgr->addStaticBody(body, 2);
        ((u32)mUnits.mSize > (u32)i ? &mUnits.mBuffer[i] : mUnits.mBuffer)->mCollisionBody = body;
        MassBlockColorUnit* size = (MassBlockColorUnit*)mUnits.mSize;
        MassBlockColorUnit* massBlockColorUnit = size;
        s32 v13 = i;
        if ((u32)(s32)massBlockColorUnit > (u32)v13) size = &mUnits.mBuffer[i];
        if ((u32)(s32)massBlockColorUnit <= (u32)v13) size = mUnits.mBuffer;
        ActorModel* buffer = mModels.at(i);
        size->mModel = buffer;
        MassBlockColorUnit* size2 = (MassBlockColorUnit*)mUnits.mSize;
        MassBlockColorUnit* massBlockColorUnit2 = size2;
        s32 v14 = i;
        if ((u32)(s32)massBlockColorUnit2 > (u32)v14) {
            buffer = (ActorModel*)mUnits.mBuffer;
            size2 = (MassBlockColorUnit*)(i * 3);
        }
        i++;
        if ((u32)(s32)massBlockColorUnit2 > (u32)v14) size2 = (MassBlockColorUnit*)((u8*)buffer + (s32)size2 * 8);
        MassBlock* block = *p3;
        p3 = &p3[1];
        if ((u32)(s32)massBlockColorUnit2 <= (u32)v14) size2 = mUnits.mBuffer;
        size2->mPosition = block->mPosition;
    }
}

void MassBlockColorBase::setColorRate(f32 rate)
{
    s32 color[1];
    ActorModel** r1;
    s32 i = 0;
    s32 ptrNum = mModels.mPtrNum;
    if (ptrNum > 0) {
        do {
            s32 v = ptrNum;
            s32 v2 = i;
            if ((u32)v > (u32)v2) r1 = mModels.ptrs();
            u32* constantColor = ((u32)v > (u32)v2 ? r1[i] : NULL)->getConstantColor(mColorMaterial, 3);
            field<s32>(color, 0x0) = *constantColor;
            field<u8>(color, 0x3) = toUInt(rate * 255.0f);
            (mModels.at(i))->setConstantColor(mColorMaterial, 3, (u32*)color);
            ActorModel* actorModel = mModels.at(i);
            i++;
            s32 colorMaterial = mColorMaterial;
            r1 = (ActorModel**)actorModel->mMaterialStates->mStates;
            s32 v4 = colorMaterial * 0x11;
            (f32&)r1[v4 * 5 + 69] = (1.0f - rate) * 0.5f;
            ptrNum = mModels.mPtrNum;
        } while (ptrNum > i);
    }
}

MassBlockColorUnit::MassBlockColorUnit()
{
    mModel = NULL;
    mShape = NULL;
    mCollisionBody = NULL;
}
